# Source separation audit — v10 to v116

The supplied baseline README identifies v10 as matching the original distributed pack. The v116 recipe identifies version 116; its README and manual contain stale historical notes. This review does not establish the provenance of every changed line or permission to redistribute the derivative.

The chord-library header is byte-identical in the two archives. All full files common to both archives, including changed files, are excluded. Only three entirely new graphics files are copied verbatim; a fourth new test is adapted to replace screenshot-derived examples with synthetic ones. Other files in this bundle are manually selected integration excerpts and new documentation. The original suggestion/rank implementation, full harmony module and generated general tables are withheld. The new voice-leading helper alone is retained, without the original ranking or selection integration. A few excerpts refer to upstream interfaces and preexisting helpers; those implementations are not present. The supplement is deliberately non-buildable except for the graphics host test.

## Archive inventory

| Archive path | Comparison |
| --- | --- |
| `README.md` | Changed |
| `circle84-preview.ppm` | New |
| `maestro/MANUAL.md` | Changed |
| `maestro/build_maestro.h` | Changed |
| `maestro/build_maestro_arp.cpp` | Changed |
| `maestro/build_maestro_arp.h` | Identical |
| `maestro/build_maestro_bass.cpp` | Changed |
| `maestro/build_maestro_bass.h` | Identical |
| `maestro/build_maestro_browse.cpp` | Identical |
| `maestro/build_maestro_browse_tables.h` | Identical |
| `maestro/build_maestro_cairn.h` | Identical |
| `maestro/build_maestro_card.s` | Changed |
| `maestro/build_maestro_circle.h` | New |
| `maestro/build_maestro_circle_masks.h` | New |
| `maestro/build_maestro_feel.cpp` | Identical |
| `maestro/build_maestro_feel.h` | Identical |
| `maestro/build_maestro_harmony.cpp` | Changed |
| `maestro/build_maestro_library.h` | Identical |
| `maestro/build_maestro_page.cpp` | Changed |
| `maestro/build_maestro_pictures.s` | Changed |
| `maestro/build_maestro_play.cpp` | Changed |
| `maestro/build_maestro_shelf.cpp` | Identical |
| `maestro/build_maestro_shelf.h` | Identical |
| `maestro/build_maestro_tables.h` | Changed |
| `maestro/circle_glyphs.py` | New |
| `maestro/maestro_art.py` | Changed |
| `maestro/picture.png` | Identical |
| `maestro/pictures/maestro-browse.svg.make` | Identical |
| `maestro/pictures/maestro.svg.make` | Changed |
| `maestro/recipe.json` | Changed |
| `tests/circle_renderer_test.cpp` | New |

## Outstanding review at time of source separation

- Confirm the original developer permits compiled derivative redistribution and publication of selected excerpts; no license file was supplied in either archive.
- Review excerpts with the original developer if required. The archive comparison cannot prove legal ownership of every line.
- Verify the actual compiled `.pack` is v116 and test it on hardware; no binary was supplied here.
- Decide whether to retain the `maestro` internal identifier (replacement install), or rename and rebuild for side-by-side use. This bundle does not change the binary.
- Complete accurate installation and controls documentation; the supplied v116 manual is outdated and is not copied.

## Validation

- Original and sanitized host renderer tests passed: 945 chord labels fit; 24 circular tiles painted without overlap.
- Compared all candidate file hashes against all files in the v10 archive: no complete baseline file was copied.
- Inspected the archive member list: no original source archive, original chord library, original rank tables, full upstream source module, or compiled pack.
- The full firmware pack was not built or tested in this environment.

## Publication preparation update

- The maintainer of Maestro Extended reports that Faust has approved redistribution of the compiled derivative and publication of the selected modifications.
- Fresh v116 documentation was prepared and the four screenshot references were added.
- The pack retains the original `maestro` identifier and is documented as a replacement install.
- The local pack has not been independently inspected or hardware-tested as part of this audit. The compiled derivative contains original implementation code; excluding the source files does not prevent binary analysis.

## v121 publication update

Compared the private v116 and v121 source archives. The original library header and harmony implementation are byte-identical. The public update contains documentation, two supplied device screenshots and selected new header/rate/control excerpts only; it does not contain the private archives, original selection implementation, full modules or generated tables. Older excerpts are retained as the v116 baseline. The tested compiled v121 pack is to be supplied from the maintainer’s local build.

## v124 publication update

The v121 and v124 private chord library, harmony, playback and general tables are byte-identical. This update includes only the new graphics files (renderer, generated masks, generator, display-only suffix table and synthetic host test), documentation and selected display integration excerpts. Full upstream modules, private chord data, rank/selection code, build recipes and source archives are excluded. The compiled release must be supplied from the maintainer’s local build.

## v126 publication update

Compared v126 against v124 and v121. The private library, harmony implementation and general tables are byte-identical. The player and page modules changed in v125 for display history; neither complete module nor the private header is distributed. Only the new last-played UI helper, synthetic test, minimal test-only types, new sizing rule and explanatory documentation are included. No private archives, complete player, chord library or harmonic selection algorithm are present. The compiled pack must be supplied from the local build.
