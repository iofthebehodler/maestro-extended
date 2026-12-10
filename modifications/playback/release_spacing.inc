// Nonblocking note-release spacing
// Extracted from v116 build_maestro_play.cpp. Integration fragment, not standalone.

// Diagnostic: space consecutive release requests without blocking the sequencer.
enum { RELEASE_GAP_MS = 20 };
static u32 release_at, release_spacing;

// In play_out, before issuing a pending note-off.
            // The sounding mask retains every not-yet-released pitch. Re-evaluate
            // ownership on the next tick instead of queueing stale note-offs.
            if (!flush && release_spacing && op1f_ms() - release_at < (u32)RELEASE_GAP_MS) {
                playing_out = 0;
                op1f_unmask(was);
                return;
            }

// After reacquiring the mask following the note-off.
            release_at = op1f_ms();
            release_spacing = !flush;

// Reset when no releases remain.
        release_spacing = 0; // isolated releases and new note-ons need no wait
