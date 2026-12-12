#pragma once
// Conventional lead-sheet display suffixes. o and @ are internal bitmap
// glyph codes for diminished and half-diminished, not literal labels.
// M7 and mM7 are standard compact major/minor-major spellings.
static const char* const MAESTRO_DISPLAY_SUFFIX[6][8] = {
    {"", "6", "7", "M7", "9", "add9", "11", "13"},
    {"m", "m6", "m7", "mM7", "m9", "madd9", "m11", "m13"},
    {"o", "o7", "@7", "oM7", "m9b5", "oadd9", "m11b5", "m13b5"},
    {"+", "6#5", "7#5", "M7#5", "9#5", "+add9", "11#5", "13#5"},
    {"sus2", "6sus2", "7sus2", "M7sus2", "7sus2", "sus2", "9sus", "13sus"},
    {"sus", "6sus", "7sus", "M7sus", "9sus", "susadd9", "9sus", "13sus"},
};
