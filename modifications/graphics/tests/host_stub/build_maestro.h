#pragma once
// Synthetic minimal display-only types for the standalone host test.
// Not the original Maestro header, not a pack build interface.
#include <cstdint>
using i32 = std::int32_t;
using u32 = std::uint32_t;
enum { MAESTRO_KEYS = 12, MAESTRO_MAJ = 0, MAESTRO_MIN = 1, MAESTRO_TRIAD = 0, MAESTRO_SEVENTH = 2 };
struct MaestroChord { std::int8_t degree; std::uint8_t quality, colour, reg; };
struct TestSuggestion { MaestroChord chord; };
struct MaestroView {
    u32 ms, key, melody, shift, board_key, last_played_revision, pending_at, left_held, right_held;
    i32 last_played_slot, pending_to, right_sounding;
    MaestroChord board, anchor, chords[MAESTRO_KEYS];
    TestSuggestion field[MAESTRO_KEYS];
};
