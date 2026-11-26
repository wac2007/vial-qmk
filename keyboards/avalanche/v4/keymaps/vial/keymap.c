// Copyright 2022 Viatly Volkov (@vlkv)
// SPDX-License-Identifier: GPL-2.0-or-later

/*
qmk compile -kb avalanche/v4 -km default
qmk flash -kb avalanche/v4 -km default
*/

#include QMK_KEYBOARD_H
#include "os_detection.h"
#include "transactions.h"
#include "bongo.h"
#include "usb_util.h"

// shortcut: master pinned to the left half (USB cable always on the left). Plugging
// the right half would make neither side master — move the cable → change this.
bool is_keyboard_left_impl(void);
bool is_keyboard_master_impl(void) {
    bool left = is_keyboard_left_impl();
    if (!left) usb_disconnect(); // same as the stock impl for the slave
    return left;
}

enum layer {
    LAYER_0,
    LAYER_1,
    LAYER_2,
};

enum profile_layers { _MAC_BASE = 0, _MAC_FN, _MAC_SYM, _MAC_ADJ, _GAME_BASE, _GAME_FN };
enum custom_keycodes { PROF_TOGGLE = QK_USER_0 };  // Vial USER00

static uint32_t last_key_timer = 0;
static uint8_t  split_tap      = 0;
static void activity_rpc_slave(uint8_t in_len, const void *in, uint8_t out_len, void *out) {
    if (in_len >= 1) {
        split_tap = ((const uint8_t *)in)[0];
        if (split_tap) oled_on();
    }
}

#define FN_1 MO(LAYER_1)
#define LFN_2 LT(LAYER_2, KC_GRV)
#define RFN_2 MO(LAYER_2)
#define LFN_3 LSFT_T(KC_EQL)
#define RFN_3 RSFT_T(KC_MINS)
#define EN_LALT LALT_T(KC_ENT)
#define EN_RALT RALT_T(KC_ENT)

#define DESKTOP_1 LCTL(KC_F1)
#define DESKTOP_2 LCTL(KC_F2)
#define DESKTOP_3 LCTL(KC_F3)

#define MUTE_MIC LSFT(LCTL(LALT(KC_ESCAPE)))

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [LAYER_0] = LAYOUT(
                 KC_ESC,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,                                        KC_6,    KC_7,    KC_8,    KC_9,    KC_0,  KC_BSLS,
                 KC_TAB,  KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,                                        KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_LBRC,
        KC_CAPS, KC_LSFT, KC_A,    KC_S,    KC_D,    KC_F,    KC_G,                                        KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_QUOT, KC_RBRC,
                 KC_LCTL, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,    KC_DEL,  KC_LGUI, KC_INS,  KC_BSPC, KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH, KC_RCTL,
                                            KC_MUTE, LFN_2,   LFN_3,   KC_SPC,  EN_LALT, EN_RALT, FN_1,    RFN_3,   RFN_2,   KC_PSCR
    ),
    [LAYER_1] = LAYOUT(
                 _______,  KC_F1,    KC_F2,    KC_F3,   KC_F4,   KC_F5,                                       KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10, KC_F11,
                 _______, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, KC_BSPC,                                     KC_DEL,  KC_HOME, KC_UP,   KC_END,  KC_PGUP, XXXXXXX,
        _______, _______, MUTE_MIC,  DESKTOP_1, DESKTOP_2, DESKTOP_3, KC_DEL,                                      KC_BSPC, KC_LEFT, KC_DOWN, KC_RGHT, KC_PGDN, XXXXXXX, KC_F12,
                 _______, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, _______, _______, _______, _______, XXXXXXX, KC_PGUP, KC_PGDN, XXXXXXX, XXXXXXX, _______,
                                            _______, _______, _______, _______, _______, _______, _______, _______, _______, _______
    ),
    [LAYER_2] = LAYOUT(
                 _______, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                                     XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
                 _______, KC_0,    KC_1,    KC_2,    KC_3,    KC_BSPC,                                     KC_DEL,  KC_EXLM, KC_AT,   KC_HASH, XXXXXXX, KC_LPRN,
        _______, _______, KC_0,    KC_4,    KC_5,    KC_6,    KC_DEL,                                      KC_BSPC, KC_DLR,  KC_PERC, KC_CIRC, XXXXXXX, XXXXXXX, KC_RPRN,
                 _______, KC_0,    KC_7,    KC_8,    KC_9,    KC_DOT,  _______, _______, _______, _______, XXXXXXX, KC_AMPR, KC_ASTR, XXXXXXX, XXXXXXX, _______,
                                            _______, _______, _______, _______, _______, _______, _______, _______, _______, _______
    ),
};

#if defined(ENCODER_MAP_ENABLE)
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][2] = {
    [0] =   { ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_PGUP, KC_PGDN)  },
    [1] =   { ENCODER_CCW_CW(RGB_HUD, RGB_HUI),           ENCODER_CCW_CW(RGB_SAD, RGB_SAI)  },
    [2] =   { ENCODER_CCW_CW(RGB_VAD, RGB_VAI),           ENCODER_CCW_CW(RGB_SPD, RGB_SPI)  },
    //                  Encoder 1                                     Encoder 2
};
#endif

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (record->event.pressed) last_key_timer = timer_read32();
    // Vial's GUI "USER00" maps to QK_KB_0 (0x7E00); PROF_TOGGLE is QK_USER_0
    // (0x7E40). Match both so the toggle fires regardless of Vial's range.
    if (keycode == PROF_TOGGLE || keycode == QK_KB_0) {
        if (record->event.pressed) {
            uint8_t cur  = get_highest_layer(default_layer_state);
            uint8_t next = (cur == _GAME_BASE) ? _MAC_BASE : _GAME_BASE;
            set_single_persistent_default_layer(next);
        }
        return false;
    }
    return true;
}

bool process_detected_host_os_user(os_variant_t os) {
    if (os == OS_UNSURE) return true;
    uint8_t last = (uint8_t)(eeconfig_read_user() & 0xFFu);
    uint8_t cur  = (uint8_t)os;
    if (cur != last) {
        eeconfig_update_user((eeconfig_read_user() & ~0xFFul) | cur);
        set_single_persistent_default_layer((os == OS_WINDOWS) ? _GAME_BASE : _MAC_BASE);
    }
    return true;
}

void eeconfig_init_user(void) {
    eeconfig_update_user(0);
}

const rgblight_segment_t PROGMEM gaming_tint[] = RGBLIGHT_LAYER_SEGMENTS(
    {0, 4, HSV_RED}, {32, 4, HSV_RED}    // 4 LEDs on each half
);
const rgblight_segment_t* const PROGMEM my_rgb_layers[] = RGBLIGHT_LAYERS_LIST(
    gaming_tint    // index 0
);

void keyboard_post_init_user(void) {
    rgblight_layers = my_rgb_layers;
    transaction_register_rpc(RPC_ID_KB_ACTIVITY, activity_rpc_slave);
    rgblight_set_layer_state(0, get_highest_layer(default_layer_state) == _GAME_BASE);
}

void housekeeping_task_user(void) {
    if (!is_keyboard_master()) return;
    uint8_t v = (timer_elapsed32(last_key_timer) < 140) ? 1 : 0;
    split_tap = v;
    static uint8_t  last_sent = 0xFF;
    static uint32_t throttle  = 0;
    if (v != last_sent && timer_elapsed32(throttle) > 16) {
        if (transaction_rpc_send(RPC_ID_KB_ACTIVITY, 1, &v)) { last_sent = v; throttle = timer_read32(); }
    }
}

layer_state_t default_layer_state_set_user(layer_state_t state) {
    rgblight_set_layer_state(0, get_highest_layer(state) == _GAME_BASE);
    return state;
}

#ifdef OLED_ENABLE
static void render_status(void) {
    oled_set_cursor(0, 0);
    oled_write_P(PSTR("AVALANCHE v4\n\n"), false);
    oled_write_P(PSTR("PROFILE: "), false);
    oled_write_P(get_highest_layer(default_layer_state) == _GAME_BASE ? PSTR("GAMING \n") : PSTR("MAC    \n"), false);
    oled_write_P(PSTR("OS:      "), false);
    switch (detected_host_os()) {
        case OS_MACOS: case OS_IOS: oled_write_P(PSTR("macOS  \n"), false); break;
        case OS_WINDOWS:            oled_write_P(PSTR("Windows\n"), false); break;
        case OS_LINUX:              oled_write_P(PSTR("Linux  \n"), false); break;
        default:                    oled_write_P(PSTR("?      \n"), false); break;
    }
    oled_write_P(PSTR("LAYER:   "), false);
    oled_write_char('0' + get_highest_layer(layer_state), false);
    oled_write_P(PSTR("\n\n"), false);
    uint8_t m = get_mods() | get_oneshot_mods();
    oled_write_P((m & MOD_MASK_CTRL)  ? PSTR("[C]") : PSTR("[ ]"), false);
    oled_write_P((m & MOD_MASK_ALT)   ? PSTR("[A]") : PSTR("[ ]"), false);
    oled_write_P((m & MOD_MASK_GUI)   ? PSTR("[G]") : PSTR("[ ]"), false);
    oled_write_P((m & MOD_MASK_SHIFT) ? PSTR("[S]") : PSTR("[ ]"), false);
    oled_write_P(host_keyboard_led_state().caps_lock ? PSTR(" CAPS") : PSTR("     "), false);
}
static void render_bongocat(void) {
    static uint8_t  idx = 0;
    static uint32_t anim = 0;
    if (timer_elapsed32(anim) > 180) { anim = timer_read32(); idx ^= 1; }
    if (split_tap) oled_write_raw_P(bongo_tap[idx], BONGO_FRAME_SIZE);
    else           oled_write_raw_P(bongo_idle[0], BONGO_FRAME_SIZE);
}
bool oled_task_user(void) {
    if (is_keyboard_master()) render_status();
    else                      render_bongocat();
    return false;   // suppress kb default "Avalanche/Version 4"
}
#endif
