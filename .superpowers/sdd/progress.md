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
