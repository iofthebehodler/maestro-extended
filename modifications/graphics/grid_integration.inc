// Grid display, chord notation, dynamic layout and selected-key feedback
// Extracted from v116 build_maestro_page.cpp. Integration fragment, not standalone.

// ---- v12: the simplified Field / Melody tile display ------------------------------------------------------
// The new SVG overlay conceals the older figures but retains the working v11 sound and top bar.
// Palette in maestro_art.py: neutral, minor, dominant, diminished, suspended, melody chord tone.
static i32 grid_last_left = NONE, grid_last_right = NONE, grid_store_to = NONE;
static u32 grid_store_at, grid_seen_stores = NEVER;
static u32 grid_words[25];
static u32 grid_melody = NEVER;

static i32 grid_colour(const MaestroChord* c) {
    if (c->degree < 0) return 6;                  // empty: darker neutral gray
    if (c->quality == MAESTRO_DIM) return 3;
    if (c->quality == MAESTRO_SUS2 || c->quality == MAESTRO_SUS4) return 4;
    if (c->quality == MAESTRO_MIN) return 1;
    if (c->colour == MAESTRO_SEVENTH || c->colour == MAESTRO_NINTH ||
        c->colour == MAESTRO_ELEVENTH || c->colour == MAESTRO_THIRTEENTH) return 2;
    return 0;
}

// Three mutually-exclusive note families, checked in order of musical information.
// v92 palette mapping for right-hand Melody mode:
//   repeated first chord tone      -> bright grey (family 7)
//   other in-chord tones           -> grey        (same family as major chords)
//   other in-key melody notes      -> green       (same family as green chords)
//   chromatic / out-of-scale notes -> blue        (same family as minor chords)
// This keeps the left-hand chord-family palette intact while making melody-mode
// repetition points easier to see on the right-hand keyboard.
static i32 grid_note_colour(const MaestroView* v, i32 k) {
    i32 pitch = twelfth((i32)v->melody_notes[k]);
    i32 degree = twelfth(pitch - (i32)(v->key >> 1));
    u32 mask = (v->key & 1u) ? 0x5adu : 0xab5u;
    u8 pitches[MAESTRO_NOTES_MOST];
    i32 count = maestro_voice(&v->anchor, v->key, pitches);
    if (count > 0 && twelfth((i32)pitches[0]) == pitch) return 7; // repeated first note: brighter grey
    for (i32 n = 0; n < count; ++n)
        if (twelfth((i32)pitches[n]) == pitch) return 0;          // other chord tone: grey
    if (mask & (1u << degree)) return 8;                          // other in-scale note: green
    return 1;                                                     // chromatic / other: blue
}

static i32 grid_voice_count(const MaestroChord* c, u32 key) {
    u8 pitches[MAESTRO_NOTES_MOST];
    return within(maestro_voice(c, key, pitches), 0, MAESTRO_NOTES_MOST);
}

// The native OP-1 Field text renderer uppercases strings. Use a short,
// unambiguous *display-only* quality suffix from the actual chord structure.
// Major triads have no suffix; minor M, diminished D, suspended S.
// The sounding chord and stored progression are never changed.
static const char* grid_quality_suffix(const MaestroChord* c) {
    // Small-screen, native-font suffixes; no partial words or ellipses.
    // J7 = major seventh; A9 = added ninth (distinct from dominant 9).
    // The leading M always denotes MINOR, while major triads have no suffix.
    // HD7 / HD9 denote half-diminished seventh / its added ninth.
    // Identical pitch-class sets: sus2/add9 = sus2, sus2/9 = sus2/7,
    // sus4/11 = sus4/9. Do not remove extensions that add distinct tones.
    static const char* suffix[MAESTRO_QUALITIES][MAESTRO_COLOURS] = {
        {"",   "6",   "7",   "J7",   "9",   "A9",   "11",   "13"},
        {"M",  "M6",  "M7",  "MJ7",  "M9",  "MA9",  "M11",  "M13"},
        {"D",  "D7",  "HD7","DJ7",  "HD9","DA9",  "D11",  "D13"},
        {"+",  "+6",  "+7",  "+J7",  "+9",  "+A9",  "+11",  "+13"},
        {"S2", "S26", "S27", "S2J7", "S27", "S2", "S211", "S213"},
        {"S4", "S46", "S47", "S4J7", "S49", "S4A9", "S49", "S413"},
    };
    if (!c || c->degree < 0 || (u32)c->quality >= MAESTRO_QUALITIES ||
        (u32)c->colour >= MAESTRO_COLOURS) return "";
    return suffix[c->quality][c->colour];
}

// v60: native text widths determine the largest legible single-line combination.
// The original hidden artwork supplies a second root size and two extra suffix
// sizes; its scale-style flat/sharp paths are reused at both root sizes.
static void grid_label(i32 slot, const char* name, const MaestroChord* chord, u32 identity) {
    if (grid_words[slot] == identity) return;
    grid_words[slot] = identity;
    const u32 centre = slot == 24;
    const i32 big = centre ? X_BOARD : X_LEFT + 2 * slot;
    const i32 roots[2] = {big, X_GRID + slot};
    const i32 suffixes[3] = {big + 1, X_GRID_SUFFIX + slot,
                            centre ? X_BOARD_SMALL : X_NOTE + slot};
    const i32 rh[2] = {centre ? 24 : 16, centre ? 16 : 12};
    const i32 sh[3] = {centre ? 18 : 12, centre ? 13 : 10, centre ? 8 : 6};
    const i32 room = centre ? 100 : 47;
    const i32 cx = TEXT_X[roots[0]] + room * PX / 2;
    char root[3] = {name[0], 0, 0};
    if (name[0] && (name[1] == 'b' || name[1] == '#')) root[1] = name[1];
    const char* kind = root[0] && chord ? grid_quality_suffix(chord) : "";
    i32 rw[2], sw[3], tighten[2] = {0, 0};
    for (i32 r = 0; r < 2; ++r) {
        rw[r] = measured_name(roots[r], root);
        // Tighten the leading gap of either accidental in grid/board labels.
        // Whole-pixel motion preserves the artwork's stroke alignment.
        if (root[1] == '#' || root[1] == 'b') {
            i32 extra = FLAT_GAP[FLAT_OF[roots[r]]] / PX - (centre ? 2 : 1);
            if (extra > 0) tighten[r] = extra;
            rw[r] -= tighten[r];
        }
    }
    for (i32 k = 0; k < 3; ++k) sw[k] = measured(suffixes[k], kind);
    i32 best_r = 1, best_k = 2, best_score = -1;
    for (i32 r = 0; r < 2; ++r) {
        if (!kind[0]) {
            if (rw[r] <= room && rh[r] > best_score) {
                best_r = r; best_score = rh[r];
            }
            continue;
        }
        for (i32 k = 0; k < 3; ++k) {
            if (sh[k] > rh[r]) continue;
            i32 gap = root[1] == '#' ? 0 : root[1] == 'b' ? (centre ? 4 : 3) : (sh[k] >= 11 ? 2 : 1);
            if (centre) gap += 4;  // improve separation between the root and suffix in the center readout
            if (rw[r] + gap + sw[k] > room) continue;
            // Favor readable suffixes over a disproportionately large root.
            i32 score = rh[r] + 3 * sh[k];
            if (score > best_score) {
                best_r = r; best_k = k; best_score = score;
            }
        }
    }
    i32 gap = root[1] == '#' ? 0 : root[1] == 'b' ? (centre ? 4 : 3) : (sh[best_k] >= 11 ? 2 : 1);
    if (centre) gap += 4;  // match the selection-time spacing above
    i32 total = rw[best_r] + (kind[0] ? gap + sw[best_k] : 0);
    i32 left = left_of(cx, total);
    i32 ri = roots[best_r], si = suffixes[best_k];
    shifted(P_WORD + ri, left - TEXT_X[ri], 0);
    if (kind[0]) shifted(P_WORD + si, left + (rw[best_r] + gap) * PX - TEXT_X[si], 0);
    for (i32 r = 0; r < 2; ++r) {
        show(P_WORD + roots[r], root[0] && r == best_r);
        place_mark(roots[r], tighten[r]);
    }
    for (i32 k = 0; k < 3; ++k) show(P_WORD + suffixes[k], kind[0] && k == best_k);
}

static void grid_tiles(const MaestroView* v) {
    if ((u32)v->anchor_at < (u32)MAESTRO_KEYS) grid_last_left = v->anchor_at;
    if ((u32)v->right_sounding < (u32)MAESTRO_KEYS) grid_last_right = v->right_sounding;
    if (grid_seen_stores == NEVER) grid_seen_stores = v->stores;
    if (v->stores != grid_seen_stores) {
        grid_seen_stores = v->stores;
        grid_store_to = (u32)v->store_to < (u32)MAESTRO_KEYS ? v->store_to : NONE;
        grid_store_at = v->ms;
    }
    u32 blink = grid_store_to >= 0 && v->ms - grid_store_at < 900u;
    if (!blink) grid_store_to = NONE;
    i32 centre_count = grid_voice_count(&v->board, v->key);
    char word[TEXT_ROOM];
    maestro_chord_name(&v->board, v->key, word);
    grid_label(24, word, &v->board, chord_word(&v->board, v->key));
    // Each art part is a full, centered row of d+1 dots. Show exactly one.
    for (i32 d = 0; d < MAESTRO_NOTES_MOST; ++d)
        show(P_CENTERDOT + d, d + 1 == centre_count);

    for (i32 half = 0; half < 2; ++half) {
        for (i32 k = 0; k < MAESTRO_KEYS; ++k) {
            i32 slot = half * MAESTRO_KEYS + k;
            const MaestroChord* c = half ? &v->field[k].chord : &v->chords[k];
            u32 name_id;
            i32 family, count;
            if (half && v->root_select) {
                static const char* const roots[12] = {"f", "gb", "g", "ab", "a", "bb", "b", "c", "db", "d", "eb", "e"};
                keep(word, roots[k]);
                name_id = 0x80000000u | (u32)k;
                family = 0;
                count = 0;
            } else if (half && v->melody) {
                maestro_note_name(v->melody_notes[k], &v->anchor, v->key, word);
                name_id = note_word(v->melody_notes[k], &v->anchor, v->key);
                family = grid_note_colour(v, k);
                count = 0;
            } else {
                maestro_chord_name(c, v->key, word);
                name_id = chord_word(c, v->key);
                family = grid_colour(c);
                count = grid_voice_count(c, v->key);
            }
            i32 selected = half ? (v->melody ? ((v->right_held >> k) & 1u) != 0 : grid_last_right == k) : grid_last_left == k;
            if (half && v->root_select)
                selected = v->anchor_at >= 0 && v->anchor.degree >= 0 &&
                    twelfth(k + 5) == twelfth((i32)(v->key >> 1) + v->anchor.degree);
            if (!half && blink && k == grid_store_to)
                selected = ((v->ms - grid_store_at) / 150u) % 2u == 0u;
            // Slower pulsing outline means the slot is awaiting grey-click confirmation.
            // The original rapid 3-blink feedback happens only after the copy succeeds.
            else if (!half && k == v->pending_to)
                selected = ((v->ms - v->pending_at) / 300u) % 2u == 0u;
            char root[3] = {word[0], 0, 0};
            if (root[0] >= 'a' && root[0] <= 'g') root[0] -= 'a' - 'A';
            if (word[0] && (word[1] == 'b' || word[1] == '#')) root[1] = word[1];
            const char* suffix = (half && (v->melody || v->root_select)) ? "" : grid_quality_suffix(c);
            circle_tile(slot, root, suffix, name_id, family, count, !half && v->muted, selected != 0);
        }
    }
}
