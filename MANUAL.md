# Maestro Extended — User manual

Version 139 · OP-1 Field / open-field

**Release status:** The v139 compiled pack is supplied by the project maintainer. Host regression checks passed; full hardware regression has not been independently established.

## QUICK START GUIDE

MAESTRO has four settings screens. Encoder turns adjust the values shown in the current screen. A single click of the Red encoder toggles between the main menu and playback settings; holding Shift reveals the corresponding secondary menu.

### 1. MAIN MENU

**Blue encoder**
- Turn = musical key / scale selection.
- Click = restore chord or cleared slot; cancel pending assignment.
- Hold a left-hand chord key + click = clear that slot.

**Ochre encoder**
- Turn = chord set selection.
- Single-click = enter chord set browser.
- Double-click = save custom chord set; click once more within three seconds to confirm blinking SAVE ?.

**Grey encoder**
- Turn = melody black-key method selection.
- Click = toggle MELODY / CHORD mode (confirm PUSH instead when a chord assignment is pending).

**Red encoder**
- Turn = CHORDS / BASS / BASS + CHORDS (B+CH) / ARP selection.
- Single-click = toggle playback settings menu.
- Double-click = mute / unmute left-hand chords.

### 2. SHIFT MENU

*Access by holding Shift while the main menu is displayed. Release Shift to return.*

- **Blue encoder turn** = voicing selection.
- **Ochre encoder turn** = chord quality selection (MAJ / MIN / DIM / AUG / SUS2 / SUS4).
- **Grey encoder turn** = chord type / extension selection (TRIAD through 13TH).
- **Red encoder turn** = chord FREE / HOLD.

Shift + right-hand piano key selects the root of the selected chord chromatically. Shift + Ochre click restores the loaded progression.

### 3. BASS / ARP SETTINGS MENU (PLAYBACK SETTINGS)

*Access or exit with a single Red encoder click. Available settings depend on the selected playback mode.*

| Encoder turn | CHORDS | BASS / B+CH | ARP |
| --- | --- | --- | --- |
| Blue | Strum | Bass pattern | Arp pattern |
| Ochre | Strum order | Rate | Rate |
| Grey | FEEL (humanize) | FEEL (humanize) | FEEL (humanize) |
| Red | — | Note length | Gate length |

Red single-click returns to the main menu; Red double-click toggles harmonic mute without changing menus.

### 4. BASS / ARP SHIFT MENU (ADDITIONAL PLAYBACK SETTINGS)

*Access by holding Shift while playback settings are displayed. Release Shift to return to playback settings.*

| Encoder turn | CHORDS | BASS / B+CH | ARP |
| --- | --- | --- | --- |
| Blue | — | Bass octave | Note set |
| Ochre | — | Bass source note | Arp octave |
| Grey | FEEL (humanize) | Swing | Span in CHORD mode / swing in MELODY mode |
| Red | — | — | CARRY / RESTART |

### Chord set browser

Access with a single Ochre click from the main menu.

- **Blue:** turn = navigate filters; click = toggle filter.
- **Ochre:** turn = browse chord sets; click = load selected set.
- **Grey:** click = exit browser.
- **Red:** click = arm DELETE ? for a MINE set; click again within three seconds to confirm.

For full details on chord assignment, octave shifting, voicings and playback parameters, see the detailed sections below.

## 1. Getting started

Install `maestro.pack` as described in the [README](README.md). Select a synth sound, hold Shift and press the sequencer key to select MAESTRO. Press the sequencer key to toggle it on or off. After a restart, the sequencer starts off; the saved settings are restored separately.

The 24 physical keys are divided into two groups of 12. The left group holds a progression of chords; the right group changes function between CHORDS and MELODY. Each circular tile corresponds to a key.

The main header displays the musical key (C for major, C MIN for minor, with octave offsets as applicable), preset name and number, black-key method in MELODY only, grey CHORD / MELODY, then red CHORDS / BASS / B+CH / ARP. The red playback value is always visible, including ordinary chord playback. PUSH temporarily replaces the method label when confirming an assignment. The header values retain their fixed font size and baseline. HOLD is shown in the Shift menu only.

## 2. Main controls

| Encoder | Turn | Press |
| --- | --- | --- |
| Blue | Musical key (24 major/minor choices) | Restore selected chord, restore the most recently cleared slot, or cancel a pending assignment |
| Ochre | Preset or saved progression | Single-click: browser; double-click: arm SAVE ?; click again to confirm |
| Grey | Black-key Melody method | Switch CHORD / MELODY, or confirm a pending PUSH assignment first |
| Red | CHORDS → BASS → B+CH → ARP | Single-click: playback settings; double-click: mute left chords |

Changing the musical key transposes the chords relative to the new tonic. FEEL (humanize) introduces variation in timing and velocity during chord playback; open playback settings with a Red click and turn Grey to adjust it.

## 3. CHORDS and MELODY

### CHORD (chord suggestions)

Play a left-hand key to sound its chord and make it the harmonic reference. The right side offers twelve related chord suggestions; play them to audition them. White-key suggestions favor the selected key, while black-key suggestions explore outside it. The suggestion library is inherited from the original Maestro; this edition also incorporates a voice-leading preference when ranking suggestions.

### MELODY


Press Grey to change the right-hand side into a melodic keyboard (unless confirming a pending assignment). Play a left chord to change the reference harmony. The right-hand white keys ascend through its chord tones; black keys supply additional notes. Each group ascends independently, so the complete right-hand keyboard is not necessarily one continuous ascending scale.

Turn Grey on the main menu to choose the black-key allocation method. This setting remains accessible in both modes; its label is shown only in MELODY, except for the PUSH prompt.

| Method | Behavior |
| --- | --- |
| SCALE | Other notes of the selected key; chord tones are used as a fallback if necessary |
| EXTEND | Chord extensions and tensions, with preferences based on the harmony and key |
| BLUES | Chord-quality-dependent blues-oriented note choices |
| APPR (Approach) | Non-chord notes close to chord tones, favoring semitone approaches |
| HYBRID | A combination of extension, approach and blues choices |

The Melody method is retained in the current state. FEEL is on Grey in playback settings; swing and span are on the Shift layer of playback settings, as described in section 6.

## 4. Reading the display

Chord tiles use a restrained palette based on chord quality and extension. The approximate color families are:

| Color | Chord group |
| --- | --- |
| Grey | Major and other neutral-category chords |
| Blue | Minor |
| Ochre | Dominant-type extensions not assigned to another quality family |
| Purple | Diminished |
| Teal | Suspended |
| Dark grey | Empty slot |

In MELODY, bright grey marks the first note of the current chord voicing and its octave equivalents; grey marks other chord tones, green marks other notes in the key, and blue marks chromatic notes outside it. Colors describe pitch classes, not octave position. In CHORDS, the central readout remembers the last accepted playable chord from either side, even after key release. A single white outline follows that chord; playing suggestions does not change the left-hand harmonic reference. During assignment confirmation the destination pulse temporarily replaces the outline. If a tile no longer matches the remembered chord after an edit or key change, the readout remains but the outline is suppressed. Loading a new session clears the history. In Melody, the right-hand outlines follow physically held keys as before. Muted left-hand tiles are dimmed. The individual chord tiles have no note-count dots. Dots beneath the central last-played chord indicate how many notes its voicing contains (not the number of notes currently generated by a bass or arp pattern). Tile labels use adaptive font sizing; short names have a reduced maximum size for consistency, with plain dominant seventh labels capped at 17 pixels rather than 19. All sus2 tile labels use two centered lines; other long suspended and added-ninth labels can wrap when needed. The central label stays on one line. The screenshot below shows CHORD mode with ARP playback in v130.

![CHORD mode and ARP playback](screenshots/chords.webp)

### Chord abbreviations

| Label example | Meaning |
| --- | --- |
| C | C major |
| Cm | C minor |
| C7 | C dominant seventh |
| CM7 | C major seventh |
| Cm7 | C minor seventh |
| CmM7 | C minor-major seventh |
| Cadd9 / Cmadd9 | C major / minor added ninth |
| C9 / Cm9 | C dominant / minor ninth |
| C° / C°7 | C diminished / diminished seventh |
| Cø7 | C half-diminished seventh |
| C+ / C7#5 | C augmented triad / augmented dominant seventh |
| Csus2 / Csus | C suspended second / fourth |
| C9sus | C suspended dominant ninth |
| C11 / C13 | C eleventh / thirteenth |

Lowercase `b` denotes a flat; `#` denotes a sharp. `M7` indicates a major seventh, and `7` alone indicates a dominant seventh. `sus` without a number means suspended fourth. Some suspended extensions share the same pitches and are displayed with equivalent labels. The Shift header retains full quality/extension labels. Display notation changes do not change pitches, voicings or saved progressions.

## 5. Editing chords

Play a left-hand chord to select it, then hold Shift to access its editing controls. These edits change the assigned slot, not just its next performance.

![Chord editing and chromatic root selection](screenshots/chord-edit.webp)

| Control | Function |
| --- | --- |
| Shift + Blue turn | Register / inversion / voicing |
| Shift + Ochre turn | MAJ, MIN, DIM, AUG, SUS2, SUS4 |
| Shift + Grey turn | TRIAD, 6TH, 7TH, MAJ7, 9TH, ADD9, 11TH, 13TH |
| Shift + physical right-hand note | Set the selected chord's root chromatically, retaining its other chord settings |

While Shift is held on the main page, the right-hand tiles show a chromatic root-selection keyboard from F through E. The physical right-hand keys change the root instead of playing suggestions or melody. This editing gesture does not apply to incoming MIDI notes.

### Voicing choices

There are 19 available register/voicing states, in this order:

| Family | Choices |
| --- | --- |
| Conventional | -1 ROOT, -1 INV 1, -1 INV 2, 0 ROOT, 0 INV 1, 0 INV 2, +1 ROOT |
| OPEN | ROOT, INV 1, INV 2 |
| DROP 2 | ROOT, INV 1, INV 2 |
| DROP 3 | ROOT, INV 1, INV 2 |
| SPREAD | ROOT, INV 1, INV 2 |

ROOT, INV 1 and INV 2 mean root position, first inversion and second inversion. Open and spread distribute the pitches across a wider register; drop-2 and drop-3 lower selected upper voices. Extended voicings can contain up to seven notes; the number of distinct notes depends on the chord quality and extension.

### Assign a suggestion to the left side

1. Enter CHORD mode.
2. Hold the desired right-hand chord key and tap the left-hand destination key. The destination is not played or overwritten yet.
3. The destination outline pulses and `PUSH` appears in the header.
4. Press Grey within four seconds to commit the assignment. The slot flashes to confirm.

Press Blue with no left-hand key held to cancel, or allow the request to expire. Playing another chord or suggestion also cancels an unconfirmed assignment. You can release the keys before confirming.

### Clear or restore

- Hold a left-hand chord key and press Blue to clear that slot (without a Chord suggestion held).
- Press Blue with no key held to restore the most recently cleared slot to its loaded preset value. If no cleared slot is awaiting restoration, Blue restores the currently selected chord.
- Shift + Ochre press reloads all twelve chords and slot octave offsets from the loaded progression.

### Octaves

| Gesture | Range / result |
| --- | --- |
| Left/right arrow | Native instrument octave, applied to Melody notes |
| Shift + left/right arrow, no left chord key held | Shared chord octave, −3 to +3 |
| Hold a left-hand chord + Shift + left/right arrow | Offset that slot by −2 to +2 octaves relative to the shared chord octave |

If several left keys are held, the most recently struck one is edited. Shared octave changes retain individual offsets. Shared octave also affects Chord suggestions. The register/voicing setting and octave offsets can be combined.

## 6. Performance and playback

Turn Red on the main menu to choose the playback mode. Click Red once to toggle playback settings; double-click Red to mute or unmute left chords without changing menus. Hold Shift on the main menu for chord editing, or hold Shift in playback settings for additional playback parameters. Release Shift to return to the underlying menu. Manual encoder retrigger gestures have been removed; automatic chord updates remain.

| Gesture | Function |
| --- | --- |
| Red single-click | Toggle playback settings |
| Red double-click | Mute/unmute left-hand chords |
| Shift held on main menu + Red turn | FREE / HOLD |
| Grey press on main menu | Switch CHORD / MELODY; confirm PUSH first when pending |

HOLD sustains the last left chord until the next one is played. Mute can be used after recording chords to tape to play a melody over the recording.

### CHORD

| Playback settings | Parameter |
| --- | --- |
| Blue | Strum: 0–250 ms, in 5 ms steps |
| Ochre | Low-high, high-low, alternate, outside-in, inside-out, random |
| Grey | FEEL (humanize): 0–100 |

FEEL remains available on Grey when Shift is held in playback settings in ordinary chord playback.

### BASS and BASS + CHORD (B+CH)

BASS substitutes a bass part for the chord. B+CH plays the chord and a bass part together. They share bass settings; HOLD is the default bass pattern (one sustained note). Rhythmic patterns follow the instrument's tempo.

| Encoder | Playback settings | Playback settings + Shift |
| --- | --- | --- |
| Blue | Pattern | Bass octave −2 to +5 |
| Ochre | Rate | Source note: chord's lowest, root, 3rd, 5th, 7th |
| Grey | FEEL 0–100 | Swing 0–100 |
| Red | Length 10–100% | — |

Patterns: HOLD, PULSE, ROOT-FIFTH, OCTAVE, WALK, 1-5-8-5, ARPEGGIO, TRESILLO, OFFBEAT. Rates, slow to fast: 1/2, 1/4, 1/4T, 1/8, 1/8T, 1/16, 1/16T, 1/32, 1/32T (T denotes triplets). Length controls how much of the scheduled duration the note occupies; the sustained HOLD pattern does not behave like repeated short pulses.

### ARP

The arpeggiator follows the newest held chord and the instrument's tempo.

| Encoder | Playback settings | Playback settings + Shift |
| --- | --- | --- |
| Blue | Pattern | Note set: CHORD, +9, POWER, SHELL, PENTA |
| Ochre | Rate | Octave −2 to +2 |
| Grey | FEEL 0–100 | CHORDS: span 1–3 octaves; MELODY: swing 0–100 |
| Red | Gate 5–100% | CARRY or RESTART on chord change |

Patterns: UP, DOWN, UP-DOWN, CONVERGE, DIVERGE, THUMB, PINKY, UP IN 3RDS, RANDOM, SHUFFLE, WALK. Rates are the same as in BASS. To change arpeggiator span, select CHORDS before holding Shift in playback settings; to change swing, select MELODY first. Gate determines the fraction of each step occupied by the note. CARRY preserves arpeggio continuity across chord changes; RESTART starts the pattern again.

## 7. Presets and saved progressions

The original set browser remains available. Press Ochre briefly to open it. Turn Blue to navigate the filters and press Blue to toggle a filter; turn Ochre to navigate matching sets and press it to load. Grey closes the browser. Red arms or confirms deletion of the highlighted saved MINE progression; it does not close the browser. MINE and family filters are inclusive; mood filters narrow the results. With no filters enabled, everything is listed.

To save a progression, double-click Ochre on the main menu to arm blinking SAVE ?, then click again within three seconds to confirm. Single and double clicks are distinguished by a 250 ms window. The first available slot is used; there are 64 slots. `SAVED!` indicates success and `NOT SAVED` indicates failure. The saved file includes the twelve chords, their per-slot octave offsets, musical key, FEEL (humanize), Hold and playback mode. Shared octave, Melody method and detailed playback settings belong to the current state, not to each saved progression.

The `maestro` folder contains numbered JSON progression files. Back them up in disk mode. To free a slot on the instrument, highlight a MINE progression in the browser and press Red to arm the blinking DELETE ? prompt. Press Red again within three seconds, after the prompt appears, to confirm. Moving either cursor, changing a filter, closing the browser or entering disk mode cancels the request. Factory entries cannot be deleted. The currently loaded MINE progression can be deleted; the next available set is loaded. You can also delete a saved file in disk mode. Current settings are stored separately by the pack in `maestro-state`. Older progression files without octave offsets load with zero offsets. Back up both folders where accessible before switching versions; compatibility when downgrading to original Maestro is not guaranteed. **Rate compatibility:** v118 renumbered the saved bass and arp rate IDs from 0–3 to 0–8 in slow-to-fast order without migration. Recheck any existing saved bass/arp rate settings after upgrading from v117 or earlier.

## 8. Removing the pack and troubleshooting

See the [README](README.md) for installation, replacement and recovery. Remove the compiled file from the `packs` directory and restart to remove the sequencer. Saved progressions are separate from the pack itself. If the loader reports a pack left out, check that there is only one installed pack with the internal name `maestro` and that your open-field/base version is compatible. If the unit will not start normally, hold Help while powering on to bypass all packs for that boot.

This manual describes v139. Host renderer, last-played, deletion confirmation, mocked browser/input integration and header layout checks passed during development. A compiled v139 pack has been supplied; comprehensive physical-device verification has not been independently established. The minimum compatible open-field/base release for v139, including its op1f_remove service, has not been independently established.
