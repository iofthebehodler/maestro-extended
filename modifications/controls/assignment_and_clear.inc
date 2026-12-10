// Stage, confirm, cancel, clear and restore gestures
// Extracted from v116 build_maestro_play.cpp. Integration fragment, not standalone.

// Field chord copying requires a grey-encoder confirmation within four seconds.
// A plain blue click clears a physically held left slot immediately, without confirmation.
static MaestroChord pending_chord;
static i32 pending_from = -1, pending_to = -1;  // valid only for staged Field chord copies
static i32 last_cleared = -1;                 // empty left slot awaiting a one-click default restore
static u32 pending_at;

// Stage assignment (within left_down).
        // Stage a copy, but do not overwrite the assigned chord yet.
        // Holding another suggestion and tapping a new slot replaces this pending copy.
        chord_copy(&pending_chord, &holders[from].chord);
        pending_from = (i32)(from - RIGHT);
        pending_to = (i32)k;
        pending_at = op1f_ms();
        if (!already) tapped |= bit;                // the assignment tap has no note-off

// New click handler branches; legacy retrigger code omitted.
    if (pending_to >= 0 && op1f_ms() - pending_at >= (u32)COPY_CONFIRM_MS)
        pending_to = pending_from = -1;
    if (key == (u32)CLICK_BLUE) {
        // Hold a left key and click blue to clear that slot immediately.
        // This takes priority over the normal blue revert/cancel operation.
        // A Field suggestion held on the right still takes priority for the
        // separate confirmed copy gesture.
        if (!fields) {
            u32 held = (down[0] | down[1]) & (u32)LEFT_BITS & ~tapped;
            u32 target = (u32)MAESTRO_KEYS, newest = 0;
            for (u32 bits = held; bits; bits &= bits - 1u) {
                u32 k = lowest(bits);
                if (target == (u32)MAESTRO_KEYS || holders[k].serial >= newest) {
                    target = k;
                    newest = holders[k].serial;
                }
            }
            if (target < (u32)MAESTRO_KEYS) {
                MaestroChord empty, tonic;
                chord_of(0xffu, &empty);            // canonical empty-slot encoding
                maestro_tonic(cur.key, &tonic);
                pending_to = pending_from = -1;     // cancel any staged copy
                key_chord_is(target, &empty, &tonic); // stops notes and repairs anchor
                last_cleared = (i32)target;            // bare blue click can restore this slot
                ++stores;                           // existing three-blink feedback
                store_from = -1;
                store_to = (i32)target;
                op1f_unmask(was);
                return;
            }
        }
        // Without a held left key, blue cancels a staged copy instead of reverting the chord.
        if (pending_to >= 0) { pending_to = pending_from = -1; op1f_unmask(was); return; }
        op1f_unmask(was);
        revert();
        return;
    }
    if (key == (u32)CLICK_GREY && pending_to >= 0) {
        u32 target = (u32)pending_to;
        chord_copy(&cur.chords[target], &pending_chord);
        if (last_cleared == (i32)target) last_cleared = -1;
        // If this slot is the current anchor, refresh the harmonic suggestions.
        if (cur.anchor_at == pending_to) anchor_is(&pending_chord, pending_to);
        ++stores;                                   // confirmed copies trigger three blinks
        store_from = pending_from;
        store_to = pending_to;
        pending_to = pending_from = -1;
        op1f_unmask(was);
        return;
    }

// Restore a cleared slot (within revert).
    // Clearing the active slot resets anchor_at to -1.  Remember that slot
    // independently so a subsequent bare blue click can restore its original
    // chord, even though it is no longer the current harmonic anchor.
    if (last_cleared >= 0) {
        u32 target = (u32)last_cleared;
        last_cleared = -1;
        if (target < (u32)MAESTRO_KEYS && cur.chords[target].degree < 0) {
            key_chord_is(target, &chords[target], &tonic);
            op1f_unmask(was);
            return;
        }
    }
