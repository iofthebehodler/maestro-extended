# v122–v124 display modifications

The renderer now uses conventional chord suffixes and case-sensitive monoline bitmap glyphs. `o` and `@` are internal glyph codes for the diminished and half-diminished symbols. The new suffix table is purely for display; stored chord quality and extension IDs are unchanged.

The standalone renderer and masks in `graphics/maestro/` implement dot-free tiles, the 19-pixel maximum for one- to three-character chord names, and conditional two-line layout at `sus` or `add9` boundaries when it increases legibility. The central board uses the same glyphs without wrapping; native central count dots remain. Older integration excerpts in `graphics/` are historical v116 references.

## Selected integration excerpt

The following new display glue references private types and native drawing services; it is not a complete translation unit.

```cpp
// The custom bitmap font is case-sensitive; leave the harmony's root spelling
// and stored chord definitions untouched. Only the displayed suffix changes.
static const char* grid_quality_suffix(const MaestroChord* c) {
    if (!c || c->degree < 0 || (u32)c->quality >= MAESTRO_QUALITIES ||
        (u32)c->colour >= MAESTRO_COLOURS) return "";
    return MAESTRO_DISPLAY_SUFFIX[c->quality][c->colour];
}

static void grid_label(i32 slot, const char* name, const MaestroChord* chord, u32 identity) {
    if (grid_words[slot] == identity) return;
    grid_words[slot] = identity;
    // The center now uses the same bitmap notation as the tiles. Hide all
    // native center placeholders and their accidentals, but not the dot rows.
    const i32 words[] = {X_BOARD, X_BOARD+1, X_GRID+24, X_GRID_SUFFIX+24, X_BOARD_SMALL};
    for(i32 i=0;i<5;++i)show(P_WORD+words[i],0);
    const i32 roots[] = {X_BOARD,X_GRID+24};
    for(i32 i=0;i<2;++i) {
        i32 m=FLAT_OF[roots[i]];
        marks[m]=NO_MARK;
        show(P_FLAT+m,0);show(P_SHARP+m,0);
    }
    char root[3]={name[0],0,0};
    if(root[0]>='a' && root[0]<='g')root[0]-='a'-'A';
    if(root[0] && (name[1]=='b'||name[1]=='#'))root[1]=name[1];
    board_label(root,grid_quality_suffix(chord),identity);
}

```

The public graphics host test uses synthetic chords and does not require the original library or harmony code.
