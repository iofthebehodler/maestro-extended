# Maestro Extended

An expanded edition of Maestro, the chord and melody sequencer for the Teenage Engineering OP-1 Field running open-field.

Play complete chords with single keys, explore harmonic suggestions, build custom progressions and improvise melodies. Maestro Extended retains the original chord-set library and adds a redesigned interface, deeper chord editing and more performance options.

**Development baseline: v165 · Published release: v164** · OP-1 Field OS 1.7.3 · No compilation required

**v165** simplifies chord deletion: hold a left-hand chord key and click Blue, without Shift. It removes the redundant Shift + Ochre whole-set restore gesture while preserving individual slot restoration and all v164 copy and playback behavior. Successful hardware operation is reported by the maintainer. The v165 binary is prepared for publication; [download the published v164 pack](https://github.com/iofthebehodler/maestro-extended/releases/download/v164/maestro.pack) until the new release is uploaded.

## QUICK START GUIDE

MAESTRO has four settings screens. Encoder turns adjust the values shown in the current screen. A single click of the Red encoder toggles between the main menu and playback settings; holding Shift reveals the corresponding secondary menu.

### 1. MAIN MENU

**Blue encoder**
- Turn = musical key / scale selection.
- Click = cancel pending copy first; otherwise restore chord or cleared slot.
- Hold a left-hand chord key + click = clear that slot if no copy is pending; Shift is not required. If several left-hand keys are held, the newest is selected.

**Ochre encoder**
- Turn = chord set selection.
- Single-click = arm blinking COPY? when a populated chord key is held in CHORDS mode; otherwise enter chord set browser with no chord held.
- Double-click = save custom chord set; click once more within three seconds to confirm blinking SAVE ?.

**Grey encoder**
- Turn = CHORDS / MELODY mode selection.
- Click = no main-menu assignment action.

**Red encoder**
- Turn = CHORD / BASS / BASS + CHORDS (B+CH) / ARP selection.
- Single-click = toggle playback settings menu.
- Double-click = mute / unmute left-hand chords.

### 2. SHIFT MENU

*Access by holding Shift while the main menu is displayed. Release Shift to return.*

- **Blue encoder turn** = voicing selection.
- **Ochre encoder turn** = chord quality selection (MAJ / MIN / DIM / AUG / SUS2 / SUS4).
- **Grey encoder turn** = chord type / extension selection (TRIAD through 13TH).
- **Red encoder turn** = chord FREE / HOLD.

Only Blue, Ochre and Grey turns in this chord-editing menu re-articulate the sounding edited chord on actual value changes. Red and all encoder turns in the other three menus do not request a new strike. Clocked bass and arp playback continues normally.

Shift + right-hand piano key selects the root of the selected chord chromatically.

Hold an empty left-hand key and enter this Shift menu to silently initialize a C major triad (0 ROOT / MAJ / TRIAD / FREE), regardless of the selected key. Subsequent chord edits audition normally; releasing without editing remains silent.

### 3. BASS / ARP SETTINGS MENU (PLAYBACK SETTINGS)

*Access or exit with a single Red encoder click. Available settings depend on the selected playback mode.*

| Encoder turn | CHORD | BASS / B+CH | ARP |
| --- | --- | --- | --- |
| Blue | Strum | Bass pattern | Arp pattern |
| Ochre | Strum order | Rate | Rate |
| Grey | FEEL (humanize) | FEEL (humanize) | FEEL (humanize) |
| Red | — | Note length | Gate length |

Red single-click returns to the main menu; Red double-click toggles harmonic mute without changing menus.

### 4. BASS / ARP SHIFT MENU (ADDITIONAL PLAYBACK SETTINGS)

*Access by holding Shift while playback settings are displayed. Release Shift to return to playback settings.*

| Encoder turn | CHORD | BASS / B+CH | ARP |
| --- | --- | --- | --- |
| Blue | — | Bass octave | Note set |
| Ochre | — | Bass source note | Arp octave |
| Grey | FEEL (humanize) | Swing | Span in CHORDS mode / swing in MELODY mode |
| Red | — | — | CARRY / RESTART |

### Copy, create and clear chords

- In CHORDS mode, hold a populated left or right chord key, click Ochre to arm blinking COPY?, then tap a different left-hand destination to copy silently. The newest still-held chord is the source. The destination outline flashes three times; no further confirmation is required. Blue cancels, or the request expires after four seconds. Ordinary overlapping presses play normally.
- Hold an empty left-hand key and hold Shift to create a C major triad silently for editing.
- Hold a left-hand key and click Blue to clear its slot (no Shift required). The outline flashes three times. If COPY? is pending, Blue cancels the copy instead. With no key held, Blue restores the most recently cleared slot or the selected chord. To restore the entire progression, select another chord set and return.

### Chord set browser

Access with a single Ochre click from the main menu with no chord held.

- **Blue:** turn = navigate filters; click = toggle filter.
- **Ochre:** turn = browse chord sets; click = load selected set.
- **Grey:** click = exit browser.
- **Red:** click = arm DELETE ? for a MINE set; click again within three seconds to confirm.

For full details on chord assignment, octave shifting, voicings and playback parameters, see the [user manual](MANUAL.md).

| CHORDS | MELODY | Shift — chord editing |
| --- | --- | --- |
| ![CHORDS mode](screenshots/chords.webp) | ![MELODY mode](screenshots/melody.webp) | ![Chord editing](screenshots/chord-edit.webp) |

*Maintainer-supplied screenshots showing the v154 interface, representative of normal v165 operation; the screenshots predate the COPY? gesture and the reduced anchor-note brightness.*

## Features

- Circular, color-coded chord and melody tiles aligned with the physical keyboard, with conventional chord notation, adaptive two-line labels for long suspended and added-ninth chords, and note-count indicators only beneath the central chord readout.
- **CHORDS:** twelve chord suggestions derived from the selected left-hand chord. One persistent last-played chord readout and white outline follow the most recent chord played on either side, even after release.
- **MELODY:** chord tones on the right-hand white keys, with automatic context-aware complementary notes on the black keys, taking the key, chord and neighboring white-key pitches into account.
- Chord extensions through the 13th, plus 19 inversion/register and voicing choices, including open, drop-2, drop-3 and spread voicings.
- Chromatic root editing, Ochre-armed left-to-left and right-to-left chord copying, silent empty-slot initialization, individual slot clearing and octave offsets.
- Chord, bass, arpeggio and combined bass + chord playback; strum, FEEL (humanize), hold and left-hand mute controls; nine bass and arpeggio rates from half notes to thirty-second-note triplets.
- Original preset browser and up to 64 saved user progressions.
- Grey turn selects CHORDS / MELODY; Ochre click arms COPY? with a chord held; a destination tap commits silently. Red click toggles playback settings; Red double-click mutes left chords. Shift exposes contextual editing or additional playback parameters. Confirmed deletion of MINE progressions is available in the browser.

## Download and installation

Download `maestro.pack` from the [Releases](https://github.com/iofthebehodler/maestro-extended/releases) page (or from the repository root). You do not need the source supplement or a compiler.

1. Install [open-field](https://lap0573.github.io/open-field/) and its shared `base.pack` on an OP-1 Field running OS 1.7.3, following the project's instructions.
2. Back up your existing Maestro pack and saved progressions to your computer.
3. Connect your OP-1 Field in disk mode. Copy `maestro.pack` into the device's `packs` directory, replacing the existing Maestro pack if present.
4. Eject the drive safely and restart the instrument.
5. On a synth sound, hold Shift and press the sequencer key, select **MAESTRO**, then toggle the sequencer on with its key as needed.

Alternatively, the open-field installation page can accept local pack files via its pack controls.

**This is a replacement, not a separate sequencer:** v165 uses the same internal `maestro` identifier as the original. Do not install both simultaneously, even under different filenames. The original v10 documentation specifies open-field 0.14 or later; the minimum compatible release for v165 has not been independently established. Use a compatible, up-to-date open-field/base installation and consult the release notes for tested versions.

If startup fails, hold the Help (speech bubble) key while powering on to start without packs. You can then remove or replace the file in disk mode. Back up your progressions before changing versions; newer chord and voicing options may not be understood by the original pack. v118 introduced new rate IDs, so recheck saved bass and arpeggiator rates when upgrading from v117 or earlier.

## Documentation

- [User manual](MANUAL.md) — v165 controls, chord editing, performance modes and saving.
- [Changelog](CHANGELOG.md) — changes from the original v10 baseline.
- [Modification source](modifications/README.md) — selected implementation excerpts and graphics components. These historical excerpts do not reflect all v165 changes and are not a complete buildable source tree for Maestro.

## Credits and project scope

Maestro was created by Faust (LaP0573), developer of [open-field](https://github.com/LaP0573/open-field). The original pack is available in [open-field-packs](https://github.com/LaP0573/open-field-packs).

Maestro Extended is an independent modification of that work. The original chord library and harmonic selection implementation are not included in the published source supplement. The compiled pack retains the original Maestro implementation together with the additions described here.

The original developer has granted permission for distribution of this modified compiled pack and the selected modification source. See [LICENSE](LICENSE) for the MIT license and copyright notices. The original Maestro source is not distributed in this repository.

**Use at your own risk:** open-field modifies device firmware. Back up your data before installing or changing packs.

This project is unofficial and is not affiliated with Teenage Engineering.
