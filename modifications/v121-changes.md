# v117–v121 selected additions

These integration excerpts document the custom changes since the public v116 baseline. They are not complete translation units; upstream types, helpers, chord data and selection code are omitted.

## Fixed-size header and reserved spacing

```cpp
// All three headers share one font height and baseline. Measure native text,
// never scale it. Only arbitrary user preset names may be shortened if needed.
static i32 header_width(i32 i, const char* word) {
    if (differs(said[i], word) || (!laid_wide[i] && word[0]))
        laid_wide[i] = measured(i, word) * PX;
    return laid_wide[i];
}
static void header_at(i32 i, i32 x, bool visible) {
    shifted(P_WORD + i, x - TEXT_X[i], 0);
    show(P_WORD + i, visible);
}
struct HeaderColumn { char word[TEXT_ROOM]; i32 x, minimum, right, width; u32 valid; };
static HeaderColumn main_set_column;
static void header_column(HeaderColumn* c, i32 i, const char* word, i32 minimum, i32 right) {
    if (!c->valid || c->minimum != minimum || c->right != right || differs(c->word, word)) {
        keep(c->word, word);
        c->minimum = minimum; c->right = right; c->valid = 1;
        i32 width = measured(i, word);
        c->x = most(minimum, least(TEXT_X[i], right - (width + 1) * PX));
        c->width = cut(i, width, most((right - c->x) >> 10, 2)) * PX;
    }
    header_at(i, c->x, true);
}
enum { HEADER_LEFT = 7 * PX, HEADER_RIGHT = 473 * PX, HEADER_GAP = 4 * PX, MAIN_RED_GAP = 14 * PX, MAIN_METHOD_PLAY_GAP = 12 * PX };
static void red_row(const MaestroView* v, bool visible, bool push_on) {
    const i32 words[4] = { X_RED_STRUM, X_RED_ORDER, X_RED_METHOD, X_RED_PLAIN };
    if (!visible) {
        for (i32 k = 0; k < 4; ++k) show(P_WORD + words[k], 0);
        return;
    }
    const bool pending = v->pending_to >= 0;
    const bool chord = v->play == MAESTRO_PLAY_CHORD;
    const bool bass_shift = v->shift && (v->play == MAESTRO_PLAY_BASS || v->play == MAESTRO_PLAY_BASS_CHORD);
    i32 widths[4], remaining[4];
    for (i32 k = 0; k < 4; ++k) widths[k] = header_width(words[k], k == 2 && pending ? "push" : v->row[k]);
    i32 room = 0;
    for (i32 k = 3; k >= 0; --k) {
        remaining[k] = room;
        if (widths[k]) room += widths[k] + HEADER_GAP;
    }
    i32 end = HEADER_LEFT - HEADER_GAP;
    for (i32 k = 0; k < 4; ++k) {
        i32 w = words[k];
        i32 preferred = TEXT_X[w];
        if (k == 2 && (chord || bass_shift)) preferred = 282 * PX;
        if (k == 3) preferred = HEADER_RIGHT - widths[k];
        i32 x = most(end + HEADER_GAP, least(preferred, HEADER_RIGHT - widths[k] - remaining[k]));
        header_at(w, x, widths[k] && (k != 2 || !pending || push_on));
        if (widths[k]) end = x + widths[k];
    }
}

// Reserve room for the longest fixed red and grey words, so switching modes
// never makes the adjacent labels change size or position. Use the native
// text metrics, not a guessed character count.
static i32 main_mode_room, main_play_room, main_method_room;
static void main_rooms() {
    if (main_mode_room) return;
    main_mode_room = most(measured(X_MODE_PLAIN, "chords"), measured(X_MODE_PLAIN, "melody")) * PX;
    for (i32 k = 1; k < MAESTRO_PLAYS; ++k)
        main_play_room = most(main_play_room, measured(X_PLAY, PLAY_WORDS[k]) * PX);
    for (i32 k = 0; k < MAESTRO_MELODY_METHODS; ++k)
        main_method_room = most(main_method_room, measured(X_MAIN_METHOD, METHOD_WORDS[k]) * PX);
    main_method_room = most(main_method_room, measured(X_MAIN_METHOD, "push") * PX);
    laid_wide[X_MODE_PLAIN] = laid_wide[X_PLAY] = laid_wide[X_MAIN_METHOD] = 0;
}

    if (main_menu) {
        i32 mode_width = header_width(X_MODE_PLAIN, v->melody ? "melody" : "chords");
        i32 play_width = header_width(X_PLAY, PLAY_WORDS[play]);
        i32 play_right = HEADER_RIGHT - main_mode_room - MAIN_RED_GAP;
        i32 method_x = play_right - main_play_room - MAIN_METHOD_PLAY_GAP - main_method_room;
        header_at(X_MODE_PLAIN, HEADER_RIGHT - mode_width, true);
        header_at(X_PLAY, play_right - play_width, play != MAESTRO_PLAY_CHORD);
        const char* method = METHOD_WORDS[v->melody_method < MAESTRO_MELODY_METHODS ? v->melody_method : 0];
        header_width(X_MAIN_METHOD, pending ? "push" : method);
        header_at(X_MAIN_METHOD, method_x, !pending || push_on);
    } else {
        show(P_WORD + X_MODE_PLAIN, 0);
        show(P_WORD + X_PLAY, 0);
        show(P_WORD + X_MAIN_METHOD, 0);
    }
    if (!red && shift) {
        i32 w = header_width(X_HOLD_PLAIN, HOLD_WORDS[v->hold ? 1 : 0]);
        header_at(X_HOLD_PLAIN, HEADER_RIGHT - w, true);
    } else show(P_WORD + X_HOLD_PLAIN, 0);

```

The artwork uses the same 12-pixel font height and baseline across the main, Shift and Red-held menus. Ochre and grey anchors move inward; red capsules and the HOLD dot are hidden. APPR and CHORDS are display labels only.

## Main encoder routing

```cpp
    if (knob == (u32)KNOB_GREY) {
        i32 method = (i32)cur.melody_method + steps;
        while (method < 0) method += MAESTRO_MELODY_METHODS;
        while (method >= MAESTRO_MELODY_METHODS) method -= MAESTRO_MELODY_METHODS;
        if ((u32)method != cur.melody_method) {
            cur.melody_method = (u32)method;
            ++anchors; // refresh note labels; do not retrigger already-held notes
        }
        op1f_unmask(was);
        return;
    }
    if (shift) hold_is(steps > 0 ? 1u : 0u);
    else {
        // Encoder order only; keep the persisted play-mode IDs unchanged.
        const u8 order[MAESTRO_PLAYS] = { MAESTRO_PLAY_CHORD, MAESTRO_PLAY_BASS, MAESTRO_PLAY_BASS_CHORD, MAESTRO_PLAY_ARP };
        i32 at = 0;
        for (i32 k = 0; k < MAESTRO_PLAYS; ++k) if (order[k] == cur.play) at = k;
        play_is(order[clamp(at + steps, MAESTRO_PLAYS - 1)]);
    }

```

## Red-held FEEL routing

```cpp
    if (knob == (u32)KNOB_GREY && (!shift || cur.play == (u32)MAESTRO_PLAY_CHORD)) {
        cur.feel = (u32)clamp((i32)cur.feel + steps, FEEL_MOST);
        op1f_unmask(was);
        return;
    }

```

With Shift + Red held, Grey adjusts bass swing or arp span (CHORDS) / swing (MELODY).

## Expanded rate IDs

```cpp
enum { MAESTRO_RATE_2, MAESTRO_RATE_4, MAESTRO_RATE_4T, MAESTRO_RATE_8, MAESTRO_RATE_8T, MAESTRO_RATE_16, MAESTRO_RATE_16T, MAESTRO_RATE_32, MAESTRO_RATE_32T, MAESTRO_RATES };
static const char RATE_WORDS[MAESTRO_RATES][6] = { "1/2", "1/4", "1/4t", "1/8", "1/8t", "1/16", "1/16t", "1/32", "1/32t" };
static const u8 STEP_TICKS[MAESTRO_RATES] = { 192, 96, 64, 48, 32, 24, 16, 12, 8 }; // 96 ticks per quarter; ordered by duration
```

The new sequential IDs deliberately do not migrate older stored rate values.
