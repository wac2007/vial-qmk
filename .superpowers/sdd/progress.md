# Progress Ledger — Windows Gaming Profile (avalanche-gaming-profile branch)

Plan: dotfiles/qmk/docs/superpowers/plans/2026-07-11-windows-gaming-profile.md
Repo: ~/vial-qmk   Branch: avalanche-gaming-profile
Build: qmk compile -kb avalanche/v4 -km vial   (CONVERT_TO=rp2040_ce is in rules.mk)
KM: keyboards/avalanche/v4/keymaps/vial
Mode: AFK code-only. Verification = clean compile. Flashing/Vial/hardware deferred to user.

## Status
- Task 1 (dump factory fw): DEFERRED — needs hardware (BOOTSEL). User does when back.
- Task 2 (baseline build): complete — stock vial builds for rp2040_ce (trial .uf2 produced).
- Task 3 (flash parity): DEFERRED — needs hardware.
- Task 4 (layer count 8): pending
- Task 5 (Vial gaming bank): DEFERRED — Vial GUI, user does when back.
- Task 6 (PROF_TOGGLE keycode + persist): pending
- Task 7 (place USER00 in Vial): DEFERRED — Vial GUI.
- Task 8 (os_detection): pending
- Task 9 (RGBLIGHT tint): pending
- Task 10 (OLED dashboard): pending
- Task 11 (activity sync): pending
- Task 12 (Bongo Cat): pending

## Dispatch grouping (code track)
- Impl 1: Tasks 4 + 6 + 8  (layer count + switching)
- Impl 2: Task 9           (RGB tint)
- Impl 3: Tasks 10 + 11 + 12 (OLED dashboard + activity + bongo)

## Notes
- CONVERT_TO=rp2040_ce confirmed in upstream vial keymap rules.mk (high confidence for this board).
- keyboard_post_init_user is touched by Impl 2 (rgb) AND Impl 3 (oled activity RPC) -> Impl 3 must MERGE.
- process_record_user touched by Impl 1 (toggle + activity timer stub) -> keep activity line for Impl 3? No: activity timer added in Impl 3 (Task 11). Impl 1 adds only PROF_TOGGLE handling.

## Log
- Task 4: complete (commit a6fb059, review clean, re-compiled [OK])
- Task 6: complete (commit 4355452, review clean) — VERIFY ON HW: Vial USER00 == QK_USER_0 (else use QK_KB_0)
- Task 8: complete (commit 25f2995, review clean)
- Task 9:  complete (commit a828da9, review clean)
- Task 10: complete (commit c055bd7, review clean)
- Task 11: complete (commit ae2e295, review clean; keyboard_post_init_user + process_record_user merged, verified single defs)
- Task 12: complete (commit 171d5ad, REAL bongo frames from nwii, re-compiled [OK])
- CODE TRACK COMPLETE. Branch builds clean. Hardware track (Tasks 1,3,5,7 + all flash/observe) DEFERRED to user.
- Note: Impl3 added #include "transactions.h" (needed for split RPC).

## Final review + fixes
- Final whole-branch review (opus): 2 real bugs found (cursor reset, boot tint) + gaming OLED-timeout.
- Fixes commit f09fe67: oled_set_cursor(0,0); tint applied in post_init; oled_on() on tap.
- Re-review not needed (fixes mechanical + compile-verified). Open MINOR notes for user:
  - #3 SPLIT_MODS/LED_STATE enabled but unused by slave (harmless; left as future-proof).
  - #5 bongo art fills top half only (nwii frames are 512B); reposition/replace art if desired.
- STATUS: CODE TRACK COMPLETE, branch builds clean. Awaiting user hardware loop.
