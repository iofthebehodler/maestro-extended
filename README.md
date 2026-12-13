# Maestro Extended

An expanded edition of Maestro, the chord and melody sequencer for the Teenage Engineering OP-1 Field running open-field.

Play complete chords with single keys, explore harmonic suggestions, build custom progressions and improvise melodies. Maestro Extended retains the original chord-set library and adds a redesigned interface, deeper chord editing and more performance options.

**Downloadable release: v126** · OP-1 Field OS 1.7.3 · No compilation required

**Development update: v130** — revised main-menu labels and controls, consistent two-line sus2 notation, and confirmed MINE deletion. The selected source modifications and manual describe v130; the downloadable pack remains v126 until the new native build is supplied and verified.

| MELODY — main menu | CHORDS — main menu |
| --- | --- |
| ![Melody mode, v126](screenshots/melody.png) | ![Chords mode, v126](screenshots/chords.png) |

*Screenshots above are from v121, not v130. The current downloadable v126 pack uses the revised chord labels and dot-free tiles; v130 further revises the header and controls.*

## Features

- Circular, color-coded chord and melody tiles aligned with the physical keyboard, with conventional chord notation, adaptive two-line labels for long suspended and added-ninth chords, and note-count indicators only beneath the central chord readout.
- **CHORDS:** twelve chord suggestions derived from the selected left-hand chord. One persistent last-played chord readout and white outline follow the most recent chord played on either side, even after release.
- **MELODY:** chord tones on the right-hand white keys, with five methods for allocating complementary notes to the black keys.
- Chord extensions through the 13th, plus 19 inversion/register and voicing choices, including open, drop-2, drop-3 and spread voicings.
- Chromatic root editing, confirmed chord assignment, individual slot clearing and octave offsets.
- Chord, bass, arpeggio and combined bass + chord playback; strum, FEEL (humanize), hold and left-hand mute controls; nine bass and arpeggio rates from half notes to thirty-second-note triplets.
- Original preset browser and up to 64 saved user progressions.
- In development v130: Grey click switches CHORD / MELODY (pending PUSH takes priority), quick Red click retriggers, and the red playback value always shows CHORDS / BASS / B+CH / ARP. Confirmed deletion of inactive MINE progressions is available in the browser.

## Download and installation

Download `maestro.pack` from the [Releases](https://github.com/iofthebehodler/maestro-extended/releases) page (or from the repository root). You do not need the source supplement or a compiler.

1. Install [open-field](https://lap0573.github.io/open-field/) and its shared `base.pack` on an OP-1 Field running OS 1.7.3, following the project's instructions.
2. Back up your existing Maestro pack and saved progressions to your computer.
3. Connect your OP-1 Field in disk mode. Copy `maestro.pack` into the device's `packs` directory, replacing the existing Maestro pack if present.
4. Eject the drive safely and restart the instrument.
5. On a synth sound, hold Shift and press the sequencer key, select **MAESTRO**, then toggle the sequencer on with its key as needed.

Alternatively, the open-field installation page can accept local pack files via its pack controls.

**This is a replacement, not a separate sequencer:** v126 uses the same internal `maestro` identifier as the original. Do not install both simultaneously, even under different filenames. The original v10 documentation specifies open-field 0.14 or later; the minimum compatible release for v126 has not been independently established. Use a compatible, up-to-date open-field/base installation and consult the release notes for tested versions.

If startup fails, hold the Help (speech bubble) key while powering on to start without packs. You can then remove or replace the file in disk mode. Back up your progressions before changing versions; newer chord and voicing options may not be understood by the original pack. v118 introduced new rate IDs, so recheck saved bass and arpeggiator rates when upgrading from v117 or earlier.

## Documentation

- [User manual](MANUAL.md) — v130 development controls, chord editing, performance modes and saving. For the currently downloadable pack, see the [v126 manual](https://github.com/iofthebehodler/maestro-extended/blob/98284171bf7be41dba53bb8effbce4015b43dd43/MANUAL.md).
- [Changelog](CHANGELOG.md) — changes from the original v10 baseline.
- [Modification source](modifications/README.md) — selected implementation excerpts and graphics components. These are not a complete buildable source tree for Maestro.

## Credits and project scope

Maestro was created by Faust (LaP0573), developer of [open-field](https://github.com/LaP0573/open-field). The original pack is available in [open-field-packs](https://github.com/LaP0573/open-field-packs).

Maestro Extended is an independent modification of that work. The original chord library and harmonic selection implementation are not included in the published source supplement. The compiled pack retains the original Maestro implementation together with the additions described here.

The original developer has granted permission for distribution of this modified compiled pack and the selected modification source. See [LICENSE](LICENSE) for the MIT license and copyright notices. The original Maestro source is not distributed in this repository.

**Use at your own risk:** open-field modifies device firmware. Back up your data before installing or changing packs.

This project is unofficial and is not affiliated with Teenage Engineering.
