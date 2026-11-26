// Copyright 2022 Will Winder (@winder)
// SPDX-License-Identifier: GPL-2.0-or-later

// Handedness lives in each half's EEPROM (flash with -bl uf2-split-left/right);
// keymap.c pins master to the left half. SPLIT_USB_DETECT was dropped: Windows
// pre-login doesn't enumerate USB in time, so both halves booted as slave.
#define EE_HANDS

#pragma once

#    define RGBLIGHT_DEFAULT_MODE RGBLIGHT_MODE_RAINBOW_SWIRL+2
#define RGBLIGHT_LAYERS
#define RGBLIGHT_LAYERS_RETAIN_VAL
#define SPLIT_LAYER_STATE_ENABLE

#ifdef OLED_ENABLE
#    define OLED_DISPLAY_128X64
#    define OLED_TIMEOUT 30000
#endif

#define SPLIT_MODS_ENABLE
#define SPLIT_LED_STATE_ENABLE
#define SPLIT_TRANSACTION_IDS_USER RPC_ID_KB_ACTIVITY

#define VIAL_KEYBOARD_UID {0x58, 0x8C, 0xA2, 0x28, 0x65, 0xFA, 0xE1, 0x58}
#define VIAL_UNLOCK_COMBO_ROWS { 2, 2 }
#define VIAL_UNLOCK_COMBO_COLS { 1, 4 }

#define DYNAMIC_KEYMAP_LAYER_COUNT 8
