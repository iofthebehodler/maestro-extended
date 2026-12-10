// Open, drop-2, drop-3 and spread transformations
// Extracted from v116 build_maestro_harmony.cpp. Integration fragment, not standalone.

    if (reg >= MAESTRO_CLASSIC_REGISTERS && n >= 3) {
        u32 family = 0u, position = reg - MAESTRO_CLASSIC_REGISTERS;
        while (position >= 3u) { position -= 3u; ++family; }
        if (family == 0u) {                 // Open: every other voice raised an octave.
            for (int i = 1; i < n; i += 2) notes[i] = (u8)(notes[i] + 12);
        } else if (family == 1u) {          // Drop-2: second-highest voice down one octave.
            notes[n - 2] = (u8)(notes[n - 2] - 12);
        } else if (family == 2u) {          // Drop-3: third-highest voice down one octave.
            notes[n - 3] = (u8)(notes[n - 3] - 12);
        } else {                            // Spread: upper half raised an octave.
            for (int i = n / 2; i < n; ++i) notes[i] = (u8)(notes[i] + 12);
        }
        // Playback expects ascending MIDI pitches. n <= 7, so insertion sort is inexpensive.
        for (int i = 1; i < n; ++i) {
            u8 note = notes[i];
            int j = i;
            while (j > 0 && notes[j - 1] > note) {
                notes[j] = notes[j - 1];
                --j;
            }
            notes[j] = note;
        }
    }
