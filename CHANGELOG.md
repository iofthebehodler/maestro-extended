# Changelog

## v165 — simplified chord deletion

- Hold a left-hand chord key and click Blue to clear the slot directly; Shift is no longer required. If several left-hand keys are held, the most recently pressed one is selected.
- Retain the three-flash deletion feedback and priority of COPY? cancellation over deletion.
- With no chord held, Blue restores the most recently cleared slot, or the selected chord if no cleared slot is awaiting restoration.
- Remove Shift + Ochre whole-progression restoration. Select another chord set and return to reload the original progression instead.
- Retain v164 copy, overlapping playback, silent initialization, graphics and saved-state formats. Compiled pack supplied by the maintainer, who reports successful hardware operation.

## v164 — explicit copy arming and overlapping chord playback

- Ordinary overlapping chord presses play normally; neither left-to-left nor right-to-left overlap initiates copying. Left-hand chords and right-hand suggestions can sound together in chord playback.
- In CHORDS mode, hold a populated chord key and click Ochre to arm blinking COPY?. The most recently pressed, still-held eligible chord is the source, regardless of side.
- Tap a different left-hand destination to commit silently. Its outline flashes three times. No second encoder confirmation is needed. Blue cancels; an unused request expires after four seconds.
- The central last-played readout and white outline follow the newest played chord. Releasing suggestions does not restart another held chord.
- Retain silent empty-slot initialization, octave offsets, saved-state formats and the existing single-line arpeggiator. v161 double-tap and v162 sustained-hold experiments were superseded by v163/v164.
- Compiled pack supplied by the maintainer, who reports successful hardware operation.

## v160 — silent empty-slot initialization

- Holding an empty left-hand tile and entering Shift chord editing initializes C major (0 ROOT / MAJ / TRIAD / FREE) without generating notes or starting bass/arpeggiator playback.
- Subsequent chord edits use normal audition/retrigger behavior; releasing without editing remains silent, and the next key press plays normally.
- Applies to CHORD, BASS, B+CH and ARP. All other v159 functionality and saved-state formats are retained. Successful hardware operation reported by the maintainer.

## v159 — chord copying and empty-slot editing (v157–v159)

- In CHORDS mode, hold a populated left or right chord key and tap a different left-hand destination to stage a copy. The destination remains unchanged until confirmation.
- The blinking COPY? prompt replaces the Ochre chord-set value. Click Ochre to confirm; Blue cancels. Grey no longer confirms assignments. Copy confirmation takes precedence over browser and save gestures.
- Hold an empty left-hand key and enter the Shift chord-editing menu to initialize C major, 0 ROOT, MAJ, TRIAD, FREE, independently of the selected musical key.
- Retain hold-left-key + Blue click to clear an individual slot, and existing restoration controls. Pending copy cancellation takes priority over clearing.
- v158 was rejected by the device loader; v159 implements Ochre confirmation using the working v157 baseline. Maintainer reports successful hardware operation of v157 and v159. Supplied compiled pack header identifies version 159.

## v156 — note-release fix and root-note brightness

- Remove the automatic restart of the held or latched left-hand chord when the final right-hand chord suggestion is released in CHORDS mode. Preserve the harmonic reference and normal intentional note presses.
- Reduce the MELODY anchor-note fill from `#AEAEAE` to `#AAAAAA`; all other colors remain unchanged.
- Preserve v155 encoder-turn retrigger rules, adaptive melody allocation and controls. Existing screenshots are retained. Maintainer-supplied compiled pack, internal version 156 verified.

## v155 — adaptive melody, display and retrigger refinement (v140–v155)

- Replace five selectable black-key melody methods with one deterministic context-aware allocator; preserve white-key chord tones and favor useful complementary notes near adjacent white-key pitches.
- Main menu has four values. Grey turn selects CHORDS / MELODY, Grey click confirms PUSH only; Red selects CHORD / BASS / B+CH / ARP. Align the Grey value with the chord-editing column.
- Final melody palette: light-grey anchor, neutral-grey other white keys, dark-grey black keys with light-grey text. Left-hand chord colors and selection outlines remain unchanged.
- Only Blue, Ochre and Grey turns in chord editing re-articulate the sounding edited chord on value changes; Red and other menu turns do not request a strike. Scheduled playback continues.
- Maintainer-supplied compiled pack: internal version 155 verified; successful device testing reported. Three new screenshots show the v154 interface retained by v155. Private source is not included.

## v139 — gesture synchronization and secondary menu alignment (v138–v139)

- Red single-click toggles playback settings; double-click toggles harmonic mute.
- Ochre single-click opens the browser; double-click arms SAVE ?, followed by a confirmation click within three seconds.
- Shift displays chord editing on the main menu or additional parameters in playback settings.
- Remove manual encoder retrigger and superseded hold gestures; preserve automatic chord updates and octave controls.
- Align Ochre and Grey values on the secondary playback settings page with the other menus.
- Maintainer-supplied compiled v139 pack; existing screenshots and source excerpts remain historical.

## v137 — voicing labels and MINE deletion (v131–v137)

- Refine MINE deletion confirmation, remove redundant deletion status text and allow deletion of the loaded MINE progression.
- Render all 19 Shift-menu voicing values as single strings with explicit spaces (for example, `0 ROOT`, `DROP 3 INV 1`, `SPREAD ROOT`).
- Retain the existing voicing algorithms, saved IDs and main-menu layout. No WIDE category was added.
- Compiled pack supplied by the maintainer; internal version 137 verified. Historical screenshots and selected modification-source excerpts remain unchanged.

## v130 — interface and control refinements (v127–v130)

- Main header: omit MAJ for major keys; retain the minor suffix and octave offsets. Hide the Melody method outside MELODY unless PUSH is pending.
- Grey mode value is CHORD / MELODY, in grey, before the red playback value CHORDS / BASS / B+CH / ARP. Red playback is always visible; existing playback IDs and turn order are unchanged. Widths are reserved using native text metrics.
- Grey click switches modes, with pending PUSH confirmation taking priority. Quick Red click retriggers held chords. Red-held settings and Shift + Red mute remain unchanged.
- Always stack sus2 tile labels at the suffix boundary; retain other typography, colors and the last-played ring.
- MINE deletion: Red arms DELETE ?, then a second press after the prompt appears confirms within three seconds. Protect factory entries, invalid files and the active progression. Movement, filter changes, closing the browser and disk mode cancel the request. File removal is performed from the frame callback, not the input thread.
- Retain 64 saved slots, existing preset order, hold-Ochre save, harmony and saved-state formats.
- Host checks: 1,008 chord-label combinations, last-played state, deletion confirmation, mocked file/input integration, host syntax checks and 40 main-header combinations. The maintainer supplied the compiled v130 pack; its header confirms the version. Full hardware regression remains unverified.

## v126 — last-played chord tracking and optical refinement (v125–v126)

- v125: in CHORDS, retain the most recently played chord and its note count across key releases, including right-hand suggestions. One white outline follows that chord across both halves, independently of the harmonic reference; assignment pulses temporarily take precedence. Melody and editing cues retain their existing behavior.
- v126: reduce plain dominant seventh tile labels from a 19-pixel to a 17-pixel maximum; other chord and melody labels remain unchanged.
- No changes to the private chord library, harmony selection, note generation or saved progression format.
- Standalone synthetic host tests cover all 1,008 chord-label combinations and last-played state transitions.

## v124 — chord notation and tile legibility (v122–v124)

- v122: adopted conventional case-sensitive chord notation (`m`, `M7`, `mM7`, `°`, `ø`, `add9`, `sus`, `sus2`), removed tile note-count dots and retained the central count. Added adaptive single- and two-line suspended labels and a matching central bitmap readout.
- v123: capped one- to three-character chord tile labels at 19 pixels for more consistent visual proportions.
- v124: extended conditional two-line fitting to added-ninth chords, including `Abmadd9`.
- No changes to the chord library, harmony engine, playback or saved progression formats.
- Standalone host renderer tests cover 1,008 chord labels and all 24 tile positions.

## v121 — menu and performance refinements (v117–v121)

- Removed red capsules and the HOLD indicator dot; all three menus use a uniform 12-pixel header font and baseline, with greater separation between the red playback and mode labels.
- Renamed FIELD to CHORDS and APPROACH to APPR.
- Moved black-key allocation to the main Grey encoder and Humanize (now FEEL) to Red-held Grey; relocated swing and span to the secondary settings layer.
- Red playback order: CHORD, BASS, B+CH, ARP; persisted playback-mode IDs are unchanged.
- Added 1/2, 1/4T, 1/16T, 1/32 and 1/32T to bass/arp rates. Rate IDs now follow musical order (0–8); saved rate IDs from v117 and earlier are not migrated.
- Updated the manual and supplied device screenshots. Maintainer reports successful hardware testing on OS 1.7.3.
- Original chord library and harmonic selection implementation remain private.


## v116 — initial public release candidate

A cumulative summary of the changes relative to Maestro v10, rather than a reconstruction of every intermediate development build.

### Interface

- Replaced the original illustrated performance page with a compact two-group, circular tile display corresponding to the physical keys.
- Added chord-quality and melody-note color coding, chord-note counts and a central chord readout.
- Introduced a cached circular renderer with custom scalable glyph masks and adaptive label fitting.
- Refined selection outlines, muted-state styling, chord abbreviations, preset and Humanize header spacing, and Red-held settings labels.
- Right-hand Melody selection reflects held physical keys; the pending chord-assignment state uses a pulsing outline and PUSH prompt.

### Harmony and melody

- Added 11th and 13th chord extensions, supporting up to seven notes in a voicing.
- Expanded register options from seven conventional states to 19 states, adding open, drop-2, drop-3 and spread families.
- Added a voice-leading proximity preference to harmonic suggestions while retaining the original chord library.
- Added five Melody allocation methods: Scale, Extend, Blues, Approach and Hybrid. White keys remain chord-tone keys.
- Added chromatic root editing using Shift and the right-hand physical keys.

### Performance and editing

- Added Bass + Chord playback alongside the original Chord, Bass and Arp modes.
- Added independent per-slot octave offsets, preserving them when the shared octave changes.
- Added staged Field suggestion assignment, Grey confirmation and Blue cancellation; the staged copy expires after four seconds.
- Added left-slot clearing and restoration through the Blue encoder.
- Refined note-release handling and current-state persistence for the extended feature set.

### Compatibility and distribution

- Retains Maestro's existing internal identifier, saved-progression folder and original chord library.
- Reads older saved progressions without per-slot octave offsets; new settings may not be compatible with older builds when downgrading.
- Intended distribution is a ready-to-install `maestro.pack` plus selected modification source, rather than a full upstream source release.

### Validation status

- v116 is the version identified by the supplied pack recipe.
- The source supplement's independent circular-renderer test passed 945 chord-label combinations and checked all 24 tile positions for overlap.
- The complete compiled pack and its supported open-field version range require release verification. The standalone renderer test does not constitute full hardware validation.
