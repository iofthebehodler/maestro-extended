# Maestro Extended — selected modification source

This directory is a conservative source supplement for the modified Maestro pack for open-field on the OP-1 Field. It is **not** the complete Maestro source tree and cannot build the pack on its own. The intended installation artifact is the separately distributed compiled `maestro.pack`, subject to confirmed redistribution permission.

The historical integration excerpts document the v116 baseline; [v121 additions](v121-changes.md) document menu, control and rate changes. [v124 additions](v124-changes.md) document the notation and layout changes. [v126 additions](v126-changes.md) document the last-played state and dominant seventh sizing. [v130 additions](v130-changes.md) document the latest header, controls and browser changes. The standalone graphics renderer and tests in `graphics/` include the v127 sus2 refinement; the rest of the v130 changes are described in selected excerpts. They are not a complete or independently buildable source tree.

## Current release versus historical excerpts

The compiled v165 build adds unshifted hold-key + Blue deletion and removes Shift + Ochre whole-set restoration. It retains explicit Ochre-armed copying, silent destination commits, overlapping chord playback and silent empty-slot initialization. The historical control, harmony and display excerpts below do not implement all current behavior. Consult the [current manual](../MANUAL.md) and [changelog](../CHANGELOG.md) for authoritative user-facing controls. Private upstream source remains excluded.

## Contents

- `graphics/`: new 51-pixel circular renderer, geometric glyph generator and generated coverage masks; host renderer test with synthetic data; selected display and artwork integration excerpts.
- `harmony/`: new voicing-family transformation, melody-method selection, voice-leading helper, and the additional 11th/13th pitch-class masks.
- `controls/`: new assignment, confirmation, clearing, restoration and chromatic root gestures.
- `playback/`: individual octave shifting, bass-plus-chord integration, release spacing and persistence notes.

`.inc` and `.py.txt` files are selected source excerpts, not complete translation units or drop-in patches. They reference types and services provided by the privately held base source. Some code is intentionally incomplete at its integration boundary. No original library, ranking tables, original Field selection implementation, complete upstream modules, original manual, firmware assets or complete build files are supplied.

## Host renderer test

From this directory:

```sh
cd graphics
c++ -std=c++11 -O2 tests/circle_renderer_test.cpp -o /tmp/maestro-circle-test
/tmp/maestro-circle-test
```

The test writes a synthetic `circle126-preview.ppm` in the working directory. To regenerate the masks, run `python3 maestro/circle_glyphs.py` from `graphics/`. Neither procedure requires the original Maestro code.

For the display-history test (from `graphics/`):

```sh
c++ -std=c++11 -O2 -I tests/host_stub tests/last_played_test.cpp -o /tmp/maestro-last-played-test
/tmp/maestro-last-played-test
```

The test-only stub contains synthetic minimal display types, not the private Maestro header.

## Attribution and distribution

Based on Maestro v10 by the original open-field-packs developer (https://github.com/LaP0573/open-field-packs). The custom branch adds the modifications described here. The original Maestro source archive was privately supplied and is not part of this distribution. The maintainer reports that Faust granted permission to distribute the compiled derivative and selected modifications; see the repository license and audit.
