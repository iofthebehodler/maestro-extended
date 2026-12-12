#include <cassert>
#include <cstdio>
#include "../maestro/build_maestro_last_played.h"

static const MaestroChord c = {0, MAESTRO_MAJ, MAESTRO_TRIAD, 3};
static const MaestroChord g7 = {7, MAESTRO_MAJ, MAESTRO_SEVENTH, 3};
static const MaestroChord dm7 = {2, MAESTRO_MIN, MAESTRO_SEVENTH, 4};
static const MaestroChord empty = {-1, 0, 0, 0};
static MaestroLastPlayed last = {-1, {-1, 0, 0, 0}, 0, 0};
static MaestroView view = {};

static void frame(i32 expected_slot, const MaestroChord& expected) {
    // Simulate the old board falling back to the anchor on each release.
    view.board = view.anchor;
    maestro_board_history(&view, &last);
    assert(view.board.degree == expected.degree && view.board.quality == expected.quality &&
           view.board.colour == expected.colour && view.board.reg == expected.reg);
    i32 selected = maestro_chord_outline(&view, -1, false);
    assert(selected == expected_slot);
    int outlines = 0;
    for (int k = 0; k < 24; ++k) outlines += k == selected;
    assert(outlines == (expected_slot >= 0 ? 1 : 0));
}
int main() {
    view.pending_to = -1;
    view.anchor = c;
    view.chords[1] = c;
    view.field[3].chord = g7;
    view.field[5].chord = dm7;
    frame(-1, c);
    maestro_remember_chord(&last, 1, &c, 0);
    frame(1, c);
    maestro_remember_chord(&last, 15, &g7, 0);
    view.right_held = 1u << 3;
    frame(15, g7);
    u32 rev = last.revision;
    view.right_held = 0; view.right_sounding = -1;
    frame(15, g7); // right release does not roll back to left
    assert(view.last_played_revision == rev);
    view.left_held = 1u << 1;
    frame(15, g7); // latched/held left chord resuming is not a fresh press
    maestro_remember_chord(&last, 17, &dm7, 0);
    frame(17, dm7);
    view.right_held = 1u << 3;
    frame(17, dm7); // releasing newer right chord while older still held
    maestro_remember_chord(&last, 1, &c, 0);
    frame(1, c); // left press takes sole outline back
    maestro_remember_chord(&last, 2, &empty, 0);
    frame(1, c); // empty keys ignored
    maestro_remember_chord(&last, 15, &g7, 0);
    frame(15, g7);
    view.pending_to = 2; view.pending_at = 1000; view.ms = 1100;
    assert(maestro_chord_outline(&view, -1, false) == 2);
    view.ms = 1400; assert(maestro_chord_outline(&view, -1, false) == -1);
    view.pending_to = -1;
    assert(maestro_chord_outline(&view, 2, true) == 2);
    assert(maestro_chord_outline(&view, 2, false) == -1);
    frame(15, g7);
    view.field[3].chord = dm7;
    frame(-1, g7); // no false highlight if a suggestion gets replaced
    view.field[3].chord = g7; view.key = 2;
    frame(-1, g7); assert(view.board_key == 0);
    view.key = 0;
    view.melody = 1; view.board = c;
    maestro_board_history(&view, &last);
    assert(view.board.degree == c.degree && view.board_key == view.key);
    view.melody = 0; view.shift = 1; view.board = dm7;
    maestro_board_history(&view, &last);
    assert(view.board.degree == dm7.degree);
    view.shift = 0;
    frame(15, g7);
    rev = last.revision;
    maestro_remember_chord(&last, 15, &g7, 0);
    frame(15, g7); assert(view.last_played_revision == rev + 1);
    puts("Last-played snapshot, release, left/right selection, copy pulse, transposition and mode tests passed");
}
