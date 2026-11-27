# CLAUDE.md — Avalanche v4 Vial keymap (gaming-profile firmware)

Custom firmware for a **Tupinikeebs Avalanche v4** (RP2040 split, Vial). Adds a
**Windows/gaming profile** alongside the Mac layout, an **OLED dashboard + Bongo
Cat**, and an **RGB profile indicator**.

**Key principle: the layout lives in EEPROM (the `.vil`); this C is _behavior_
only.** Don't define/regenerate the layout here — build layers in the Vial GUI.

## Build & flash

- **Build:** `qmk compile -kb avalanche/v4 -km vial` (`CONVERT_TO=rp2040_ce` is in
  `rules.mk`) → `.build/avalanche_v4_vial.uf2`.
- **Flash (per half, TRRS unplugged, USB on that half, in BOOTSEL):**
  `qmk flash -kb avalanche/v4 -km vial -bl uf2-split-left` for the left,
  `... -bl uf2-split-right` for the right. The `-bl` target bakes the handedness
  (`EE_HANDS`) into each build — a plain `.uf2` copy no longer sets it.
- **After every flash, re-import the `.vil`** — Vial's EEPROM magic is a random
  `BUILD_ID` per compile, so every new build resets the layout.
- **Rollback:** factory full-flash dump at `~/dotfiles/qmk/firmware/KNOWN-GOOD.uf2`
  (git-ignored; drag onto `RPI-RP2` to restore).

## What's in `keymap.c` (behavior only)

- `enum profile_layers` — **0–3 Mac bank**, **4 Gaming base** (plain thumbs +
  `MO(5)`), **5 Gaming fn**; 6–7 spare.
- `PROF_TOGGLE` — profile toggle keycode; flips default layer 0↔4 and persists
  (`set_single_persistent_default_layer`). Matches **both** `QK_USER_0` and
  `QK_KB_0` (Vial's `USER00`).
- `process_detected_host_os_user` — `os_detection` auto-switch on OS *change*
  (Windows→Gaming, macOS→Mac); manual override on a machine persists.
- `default_layer_state_set_user` + `keyboard_post_init_user` — `RGBLIGHT_LAYERS`
  gaming tint over `rainbow_swirl`.
- `oled_task_user` / `render_status` / `render_bongocat` — master status dashboard
  (`[C][A][G][S]` mods order) + slave Bongo Cat.
- `housekeeping_task_user` + `activity_rpc_slave` — keypress activity synced across
  the split (`RPC_ID_KB_ACTIVITY`) so the cat reacts while gaming; wakes the slave
  OLED on tap.
- `bongo.h` — PROGMEM frames (from `nwii/oledbongocat`).
- `is_keyboard_master_impl` — **master pinned to the left half** (handedness from
  `EE_HANDS`). **USB cable always on the left**; plugged into the right, neither
  half is master.

## Gotchas

- **Two MCUs — always flash BOTH halves.**
- **Vial `USER00` = `QK_KB_0`**, not `QK_USER_0`; the firmware matches both.
- `keyboard_post_init_user` and `process_record_user` each **merge several
  features** — keep them single-definition when editing.
- **Any** new build resets Vial EEPROM (random `BUILD_ID`) → re-import the `.vil`.
- **Don't bring back `SPLIT_USB_DETECT`.** Windows before first login (and fast
  boot) doesn't configure USB within the timeout → both halves boot as slave (Bongo
  Cat on both screens, no keys, can't type the PIN). `SPLIT_WATCHDOG_ENABLE` made it
  worse (reboot loop, Windows dropped the port). Fixed 2026-11-26 with the pinned
  left master.
- Board is **RGBLIGHT underglow only** (no `rgb_matrix`) — no per-key effects.

## Design & history (our previous work — in the dotfiles repo)

The full brainstorm → spec → plan → build story lives in `~/dotfiles/qmk/`:

- **Spec:** `docs/superpowers/specs/2026-07-11-windows-gaming-profile-design.md`
- **Plan:** `docs/superpowers/plans/2026-07-11-windows-gaming-profile.md`
- **Resume/handoff map:** `docs/superpowers/RESUME-gaming-profile.md`
- **Config, backups (`.vil`), terminal viewer (`vil-show.py`):** `~/dotfiles/qmk/`
  (see its own `CLAUDE.md`).
