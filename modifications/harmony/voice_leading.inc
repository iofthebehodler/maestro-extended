// Additional voice-leading cost helper only; original Field ranking and integration omitted
// Extracted from v116 build_maestro_harmony.cpp. Integration fragment, not standalone.

// Voice-leading is a *secondary* tie-breaker for Field suggestions.  Compare the real MIDI notes
// of the selected anchor voicing against each candidate in the original seven positions.
// The symmetric nearest-note sum copes with triads versus larger chords without requiring
// an equal voice count or dropping notes.  The division is by a compile-time constant.
static u8 best_voice_cost(const Candidate* candidate, u32 key, const u8* anchor_notes, u32 anchor_count) {
    MaestroChord chord;
    set_chord(&chord, candidate->root, candidate->quality, candidate->colour, MAESTRO_REGISTER_HOME);
    u32 best = 255;
    for (u32 reg = 0; reg < MAESTRO_CLASSIC_REGISTERS; reg++) {
        chord.reg = (u8)reg;
        u8 voice[MAESTRO_NOTES_MOST];
        u32 count = (u32)maestro_voice(&chord, key, voice);
        u32 sum = 0;
        for (u32 i = 0; i < anchor_count; i++) {
            u32 nearest = 127;
            for (u32 j = 0; j < count; j++) {
                u32 move = (u32)size_of((i32)anchor_notes[i] - (i32)voice[j]);
                if (move < nearest) nearest = move;
            }
            sum += nearest;
        }
        for (u32 j = 0; j < count; j++) {
            u32 nearest = 127;
            for (u32 i = 0; i < anchor_count; i++) {
                u32 move = (u32)size_of((i32)voice[j] - (i32)anchor_notes[i]);
                if (move < nearest) nearest = move;
            }
            sum += nearest;
        }
        if (sum < best) best = sum;
    }
    // Roughly two semitones of aggregate movement per score step. Cap the influence so
    // tonal compatibility still dominates and changing inversion only gently reshuffles.
    u32 cost = (best + 3) >> 2;
    return (u8)(cost > 24 ? 24 : cost);
}
