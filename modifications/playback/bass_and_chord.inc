// Combined bass and chord mode integration changes
// Extracted from v116 build_maestro_play.cpp. Integration fragment, not standalone.

// In begin_line, route the combined mode through the existing bass player.
    h->line = (u8)(cur.play == (u32)MAESTRO_PLAY_BASS_CHORD ? (u32)MAESTRO_PLAY_BASS : cur.play);

// In strike, continue to chord articulation when combined mode is active.
        u32 begun = begin_line(k);
        if (cur.play != (u32)MAESTRO_PLAY_BASS_CHORD) {
            if (begun && h->as == (u32)AS_LEFT) ++strikes[k];
            return;
        }
        // Bass+Chord: keep the line and also articulate the chord into the holder's polyphonic notes.
        // Strikes are counted once below rather than once for each bass step.

// In settle, only take the line-only path for the other play modes.
    if (h->line && cur.play != (u32)MAESTRO_PLAY_BASS_CHORD) {  // bass+chord also needs to retune the sounding harmony

// Separate bass-note selection change from build_maestro_bass.cpp:
    // Match the actual lowest voiced pitch, including new open/drop/spread families.
    u8 voice[MAESTRO_NOTES_MOST];
    int voices = maestro_voice(chord, key, voice);
    out->bass = voices > 0 ? pitch_class((u32)voice[0]) : root;
