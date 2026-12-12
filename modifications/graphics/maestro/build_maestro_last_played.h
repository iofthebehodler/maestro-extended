#pragma once
#include "build_maestro.h"

// UI history only: no holder, note, harmony or saved-state dependencies.
// Called on accepted chord key-downs under the player's interrupt mask.
struct MaestroLastPlayed {
    i32 slot; // 0..23, -1 before a chord press
    MaestroChord chord;
    u32 key; // original spelling / tonic, even after transposition
    u32 revision; // increments only on a fresh accepted chord press
};

static inline void maestro_remember_chord(MaestroLastPlayed* last, i32 slot,
                                           const MaestroChord* chord, u32 key) {
    if (slot < 0 || slot >= 2 * MAESTRO_KEYS || chord->degree < 0) return;
    last->slot = slot;
    last->chord.degree = chord->degree;
    last->chord.quality = chord->quality;
    last->chord.colour = chord->colour;
    last->chord.reg = chord->reg;
    last->key = key;
    ++last->revision;
}

// Called after the legacy board (used for Melody and editing) is populated.
static inline void maestro_board_history(MaestroView* v, const MaestroLastPlayed* last) {
    v->board_key = v->key;
    v->last_played_slot = last->slot;
    v->last_played_revision = last->revision;
    if (v->melody || v->shift || last->slot < 0) return;
    v->board.degree = last->chord.degree;
    v->board.quality = last->chord.quality;
    v->board.colour = last->chord.colour;
    v->board.reg = last->chord.reg;
    v->board_key = last->key;
}

static inline i32 maestro_chord_outline(const MaestroView* v, i32 flash_slot, bool flash_on) {
    // Copy confirmation temporarily owns the sole outline, even on its off phase.
    if (v->pending_to >= 0 && v->pending_to < MAESTRO_KEYS)
        return ((v->ms - v->pending_at) / 300u) % 2u == 0u ? v->pending_to : -1;
    if (flash_slot >= 0 && flash_slot < MAESTRO_KEYS) return flash_on ? flash_slot : -1;
    const i32 slot = v->last_played_slot;
    if (slot < 0 || slot >= 2 * MAESTRO_KEYS) return -1;
    const MaestroChord* tile = slot < MAESTRO_KEYS ? &v->chords[slot] : &v->field[slot - MAESTRO_KEYS].chord;
    // If a preset, key or edit has replaced the tile, don't mark an unrelated chord.
    if (v->board_key != v->key || tile->degree < 0 || tile->degree != v->board.degree ||
        tile->quality != v->board.quality || tile->colour != v->board.colour) return -1;
    return slot;
}
