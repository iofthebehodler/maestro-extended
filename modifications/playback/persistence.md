# New persistence fields (implementation summary)

- State format version 3 adds twelve signed per-slot octave offsets, with range -2 through +2. Older state formats load zero offsets.
- New saved progression JSON includes an optional `octaves` array of twelve offsets. Missing arrays default to zero.
- Melody method is persisted in the state flags starting at bit 6.
- Bass and Bass+Chord use sustained HOLD by default. The new state stores a migration marker to distinguish the revised default from older saved settings.
- Existing register IDs 0–6 remain unchanged; 7–18 encode open, drop-2, drop-3 and spread with three inversions each.
- Save compatibility with the unmodified original in the reverse direction is not guaranteed. Back up both Maestro data directories before installing a derivative.

The upstream serialization implementation and whole-file diffs are not distributed.
