// Extension, blues, approach and hybrid non-chord note selection
// Extracted from v116 build_maestro_harmony.cpp. Integration fragment, not standalone.

// Interval preference tables, strongest first, from the chord root. Each row is a permutation
// of the twelve pitch classes. Chord tones are excluded by the selector below.
static const u8 extension_order[MAESTRO_QUALITIES][12] = {
    {2,9,11,6,10,5,3,8,1,4,7,0}, // major: 9, 13, maj7, #11
    {2,5,10,9,11,8,6,1,4,3,7,0}, // minor: 9, 11, b7, 13
    {2,5,8,10,11,9,1,4,7,3,6,0}, // diminished
    {2,6,10,11,9,5,3,1,7,4,8,0}, // augmented
    {9,10,11,5,4,6,3,8,1,2,7,0}, // sus2
    {2,9,10,11,6,3,4,8,1,5,7,0}  // sus4
};
static const u8 blues_order[MAESTRO_QUALITIES][12] = {
    {3,6,10,2,9,5,1,8,11,4,7,0},
    {6,5,10,2,9,4,1,8,11,3,7,0},
    {5,7,10,2,4,9,1,8,11,3,6,0},
    {3,6,10,2,9,5,7,1,11,4,8,0},
    {3,6,10,5,9,4,1,8,11,2,7,0},
    {3,6,10,2,9,4,1,8,11,5,7,0}
};
// Pick an unused non-chord pitch class. Approach mode rewards semitone proximity,
// then whole-tone proximity; ties favour notes in the selected key and extension order.
static u32 pick_melody(u32 allowed, u32 tones, u32 scale, u32 quality, u32 colour, u32 method) {
    const u8* order = method == MAESTRO_MELODY_BLUES ? blues_order[quality] : extension_order[quality];
    i32 best = -1000;
    u32 pick = 0;
    for (u32 i = 0; i < 12; ++i) {
        u32 pc = order[i], bit = 1u << pc;
        if (!(allowed & bit)) continue;
        i32 score = 12 - (i32)i;
        if (method == MAESTRO_MELODY_EXTEND) {
            if (scale & bit) score += 5;
            if (quality == MAESTRO_MAJ && (colour == MAESTRO_SEVENTH || colour == MAESTRO_NINTH || colour == MAESTRO_ELEVENTH || colour == MAESTRO_THIRTEENTH)) {
                if (pc == 1 || pc == 6 || pc == 8) score += 8; // altered dominant tensions
                if (pc == 11) score -= 10; // avoid competing major seventh
            }
        } else if (method == MAESTRO_MELODY_APPROACH) {
            if (tones & ((1u << wrap(pc + 1)) | (1u << wrap(pc + 11)))) score += 32;
            else if (tones & ((1u << wrap(pc + 2)) | (1u << wrap(pc + 10)))) score += 16;
            if (scale & bit) score += 4;
        }
        if (score > best) { best = score; pick = bit; }
    }
    return pick;
}

// Integration excerpt: additional non-scale method selection.
    const u32 scale = turned(key_scale(key), wrap(12 - root));
    u32 available = ALL_PCS & ~tones, selected = 0;
    for (u32 n = 0; n < 5; ++n) {
        u32 kind = method, candidates = available;
        if (method == MAESTRO_MELODY_HYBRID) {
            kind = n < 2 ? MAESTRO_MELODY_EXTEND : n < 4 ? MAESTRO_MELODY_APPROACH : MAESTRO_MELODY_BLUES;
            u32 preferred = n < 2 ? available & scale : available & ~scale;
            if (preferred) candidates = preferred;
        }
        u32 bit = pick_melody(candidates, tones, scale, quality, colour, kind);
        selected |= bit;
        available &= ~bit;
    }
    // There are always at least five non-chord pitch classes; no repeated black-key class.
    climb(selected, low, black_key, 5, notes);
