# v127–v130 selected changes

These are selected custom implementation excerpts, not full translation units. The original harmony library, selection algorithm, stock firmware and private source archive are excluded.

## Header layout

The existing main header reserves room for the longest labels using native text metrics. The Grey mode precedes the Red playback value; ordinary chord playback is no longer hidden. Artwork assigns Grey to W_MODE_PLAIN and Red to W_PLAY. The existing 12-pixel header size is unchanged.

```cpp
    main_mode_room = most(measured(X_MODE_PLAIN, "chord"), measured(X_MODE_PLAIN, "melody")) * PX;
    for (i32 k = 0; k < MAESTRO_PLAYS; ++k)
        main_play_room = most(main_play_room, measured(X_PLAY, PLAY_WORDS[k]) * PX);
```

```cpp
    if (main_menu) {
        i32 mode_width = header_width(X_MODE_PLAIN, v->melody ? "melody" : "chord");
        i32 play_width = header_width(X_PLAY, PLAY_WORDS[play]);
        i32 mode_right = HEADER_RIGHT - main_play_room - MAIN_RED_GAP;
        i32 method_x = mode_right - main_mode_room - MAIN_METHOD_PLAY_GAP - main_method_room;
        header_at(X_MODE_PLAIN, mode_right - mode_width, true);
        header_at(X_PLAY, HEADER_RIGHT - play_width, true);
        const char* method = METHOD_WORDS[v->melody_method < MAESTRO_MELODY_METHODS ? v->melody_method : 0];
        header_width(X_MAIN_METHOD, pending ? "push" : method);
        header_at(X_MAIN_METHOD, method_x, pending ? push_on : v->melody != 0);
    }
```

## Controls

After the existing pending-copy confirmation branch, a plain Grey click switches modes; Shift or Red-held Grey retains retrigger behavior. A quick unshifted Red click now retriggers instead of changing modes. Shift + Red mute and held-Red settings remain unchanged.

```cpp
    if (!shift && !red_knob.held && !red_click.held) {
        cur.melody ^= 1u;
        pending_to = pending_from = -1;
    } else retrigger_held();
    op1f_unmask(was);
```

## In-browser deletion

A Red press queues a browser event. The frame callback checks that the selected identity is an existing valid saved slot, not the currently loaded or pending-load slot, and that the browser is open, focused and outside disk mode. The confirmation state is identity-bound and expires after 3000 ms. A second press is accepted only after the prompt was drawn, avoiding accidental immediate duplicate events. The frame callback revalidates the saved file before calling the SDK's op1f_remove, updates the shelf and reports DELETED or NOT DELETED. Factory entries, malformed files and the loaded progression are protected. Cancellation follows cursor/filter changes or browser departure.

See [the confirmation helper](controls/build_maestro_delete.h). It references the private pack's u32 type, not its original harmony implementation. The source supplement cannot build the pack.

## Verification

The updated circle renderer checks all 1,008 synthetic chord-label combinations including forced sus2 stacking. Development checks also covered 40 header combinations with mock native text metrics, original last-played tracking, identity/expiry/rollover of deletion confirmation, and mocked input and file operations. These host tests are not native firmware qualification. The compiled v130 pack has been supplied for distribution. Comprehensive physical-device verification remains outstanding.
