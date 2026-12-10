// Pending-copy and dedicated control-menu presentation
// Extracted from v116 build_maestro_page.cpp. Integration fragment, not standalone.

    const bool pending = v->pending_to >= 0;
    const bool strum_menu = red && v->play == MAESTRO_PLAY_CHORD;
    const bool method_menu = red && v->melody && !shift && !pending;
    static bool was_strum_menu = false;
    if (was_strum_menu && !strum_menu) {
        show(P_WORD + X_TOP, 1);
        show(P_WORD + X_TOP + 1, 1);
        laid_x[X_TOP + 2] = -1;
        red_laid = 0;
    }
    was_strum_menu = strum_menu;
    const bool push_on = pending && ((ms - v->pending_at) / 300u) % 2u == 0u;

// Separate insertion point in top_row, after playback label layout.
    // Reuse the native HUMANIZE labels; no new graphics parts or audio changes.
    if (pending) {
        fit(i + 3, "push", 0, TEXT_X[i + 3], TEXT_MID[i + 3], 0);
        const i32 right = says_play ? M_PLAY_RIGHT - laid_wide[X_PLAY] - 6 * PX : 380 * PX;
        const bool small = laid_wide[i + 3] > right - TEXT_X[i + 3];
        if (small) say(X_FEEL_SMALL, "push");
        // Lift the prompt alone by four pixels; restore the usual baseline afterward.
        shifted(P_WORD + i + 3, 0, -4 * PX);
        shifted(P_WORD + X_FEEL_SMALL, 0, -4 * PX);
        show(P_WORD + i + 3, push_on && !small);
        show(P_WORD + X_FEEL_SMALL, push_on && small);
        // If red is held, force its HUMANIZE-area setting to be restored on the next non-pending frame.
        red_laid &= ~(1u << 2);
    } else {
        unmoved(P_WORD + i + 3);
        unmoved(P_WORD + X_FEEL_SMALL);
        show(P_WORD + i + 3, !((red_small >> 2) & 1));
        show(P_WORD + X_FEEL_SMALL, (red_small >> 2) & 1);
    }

    // Dedicated fixed-height native labels for the chord/strum settings.
    // Keep the ordinary header and other playback settings untouched.
    show(P_WORD + X_RED_STRUM, strum_menu);
    show(P_WORD + X_RED_ORDER, strum_menu);
    show(P_WORD + X_RED_METHOD, method_menu);
    if (strum_menu) {
        say(X_RED_STRUM, v->row[0]);
        say(X_RED_ORDER, v->row[1]);
        show(P_WORD + X_TOP, 0);
        show(P_WORD + X_TOP + 1, 0);
        show(P_WORD + X_TOP + 2, 0);
        show(P_WORD + X_SET_SMALL, 0);
    }
    if (method_menu) {
        say(X_RED_METHOD, v->row[2]);
        show(P_WORD + X_TOP + 3, 0);
        show(P_WORD + X_FEEL_SMALL, 0);
    }
