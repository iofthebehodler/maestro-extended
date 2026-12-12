# v125–v126 display modifications

## Last-played chord (v125)

`graphics/maestro/build_maestro_last_played.h` is the new display-only helper. It stores a chord snapshot, global tile index, original key and press revision. It is separate from the harmonic reference and saved state. Integration in the private player calls `maestro_remember_chord` on fresh accepted audible left/right chord presses, not releases or automatic bass/arp restarts. The frame fills the existing board first and calls `maestro_board_history`; the center uses `board_key` when formatting and counting notes. Ordinary CHORDS mode uses `maestro_chord_outline` as its only selection source. Copy pulses temporarily take precedence; if the tile was replaced, the history persists but no unrelated tile is outlined. New loaded sessions clear the slot. Melody and Shift keep their existing cues. The complete private integration modules are not distributed.

## Optical balance (v126)

The standalone circular renderer now limits plain dominant seventh labels (suffix exactly `7`) to 17 pixels rather than 19. The short-label cap and conditional stacking for other labels are unchanged. No glyph masks or pitch definitions changed.

## Tests

The synthetic host tests exercise label fit and single-outline history including left/right press and release sequences, overlapping chords, copy feedback, key changes and mode changes. The minimal host stub is test-only; it does not include or replace the original Maestro header.
