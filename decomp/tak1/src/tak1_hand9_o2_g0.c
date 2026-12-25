#include "ps2_types.h"

/* Maps an event code to its row in the reaction table, or 0 for events nobody reacts to. */
s32 func_001C5320(void *self, u32 event) {
    (void)self;
    switch (event) {
    case 1: return 11;
    case 4: return 4;
    case 5: return 7;
    case 6: return 8;
    case 7: return 15;
    case 10: return 17;
    case 12: return 12;
    case 16: return 22;
    case 17: return 23;
    case 21: return 25;
    case 26: return 27;
    case 33: return 29;
    case 35: return 30;
    case 0:
    case 52:
    default: return 0;
    }
}
/* Turns a glyph index of the game's font into its ASCII character; unknown glyphs give '*'. */
s8 func_00287590(s8 glyph) {
    if (glyph >= 28 && glyph <= 37) {
        return glyph + ('0' - 28);
    }
    if (glyph >= 2 && glyph <= 27) {
        return glyph + ('A' - 2);
    }
    switch (glyph) {
    case 0: return 0;
    case 1: return '\n';
    case 38: return ' ';
    case 39: return '.';
    case 40: return '[';
    case 41: return ']';
    case 42: return '-';
    default: return '*';
    }
}
