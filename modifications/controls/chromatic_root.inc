// Shift-held chromatic root editor
// Extracted from v116 build_maestro_play.cpp. Integration fragment, not standalone.

    // Holding shift in the chord editor makes physical right-hand keys a chromatic root selector.
    // Consume their releases even if shift is released first. MIDI input stays playable.
    if (!source && k >= (u32)RIGHT) {
        if (!is_down && (root_keys & bit)) {
            root_keys &= ~bit;
            op1f_unmask(was);
            return 1;
        }
        if (is_down && (root_keys & bit)) {
            op1f_unmask(was);
            return 1;
        }
        if (is_down && e->shift && !red_knob.held && !red_click.held && !browsing &&
            (shown_how & (u32)OP1F_SHOWN_UP) && !(shown_how & (u32)OP1F_SHOWN_COVERED) && !(down[0] & bit)) {
            root_keys |= bit;
            pending_to = pending_from = -1;
            i32 at = cur.anchor_at;
            if ((u32)at < (u32)MAESTRO_KEYS && cur.chords[at].degree >= 0) {
                MaestroChord chord;
                chord_copy(&chord, &cur.chords[at]);
                // F, F#, G, ... E; stored relative to the selected tonic.
                chord.degree = (s8)((k - RIGHT + 5u + 12u - (cur.key >> 1)) % 12u);
                key_chord_is((u32)at, &chord, &chord);
            }
            op1f_unmask(was);
            play_out();
            return 1;
        }
    }
