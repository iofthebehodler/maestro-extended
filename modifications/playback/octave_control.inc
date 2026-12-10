// Independent per-slot octave shifts
// Extracted from v116 build_maestro_play.cpp. Integration fragment, not standalone.

// Change one physical left-hand key's register without changing the others.
// Held chord voices retune immediately; running bass/arp lines use the offset at their next step.
static void slot_octave_by(u32 k, i32 steps) {
    if (k >= (u32)MAESTRO_KEYS) return;
    i32 to = (i32)cur.slot_octave[k] + steps;
    if (to < -2) to = -2;
    if (to > 2) to = 2;
    if (to == (i32)cur.slot_octave[k]) return;
    u32 was = op1f_mask();
    cur.slot_octave[k] = (s8)to;
    if (used & (1u << k)) change(k);
    op1f_unmask(was);
}

// Arrow event handling fragment.
            // The most recently struck physically held left chord takes the individual change.
            // A right-side held key does not affect the choice; without a held left key, adjust all.
            u32 held = (down[0] | down[1]) & (u32)LEFT_BITS & ~tapped;
            u32 target = (u32)MAESTRO_KEYS, newest = 0;
            for (u32 bits = held; bits; bits &= bits - 1u) {
                u32 k = lowest(bits);
                if (target == (u32)MAESTRO_KEYS || holders[k].serial >= newest) {
                    target = k;
                    newest = holders[k].serial;
                }
            }
            i32 step = key == (u32)ARROW_RIGHT ? 1 : -1;
            if (target < (u32)MAESTRO_KEYS) slot_octave_by(target, step);
            else octave_by(step);
