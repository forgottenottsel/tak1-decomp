#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

struct DeflateState_2c7df8 {
    u8 pad0[0x24];
    u32 w_size;
    u8 pad28[4];
    u32 w_mask;
    s32 window; /* u8 * */
    u8 pad34[4];
    s32 prev; /* u16 * */
    u8 pad3c[0x64 - 0x3c];
    u32 strstart;
    s32 match_start;
    u32 lookahead;
    u32 prev_length;
    u32 max_chain_length;
    u8 pad78[0x84 - 0x78];
    u32 good_match;
    s32 nice_match;
};

u32 func_002C7DF8(struct DeflateState_2c7df8 *s, u32 cur_match) {
    u32 chain_length = s->max_chain_length;
    u8 *scan = ((u8 *)PS2_PTR(s->window)) + s->strstart;
    u8 *match;
    s32 len;
    s32 best_len = (s32)s->prev_length;
    s32 nice_match = s->nice_match;
    u32 limit = s->strstart > (s->w_size - 0x106U)
        ? s->strstart - (s->w_size - 0x106U)
        : 0;
    u16 *prev = (u16 *)PS2_PTR(s->prev);
    u32 wmask = s->w_mask;
    u8 *strend = ((u8 *)PS2_PTR(s->window)) + s->strstart + 0x102;
    u8 scan_end1 = scan[best_len - 1];
    u8 scan_end = scan[best_len];

    if (s->prev_length >= s->good_match) {
        chain_length >>= 2;
    }
    if ((u32)nice_match > s->lookahead) {
        nice_match = (s32)s->lookahead;
    }

    do {
        match = ((u8 *)PS2_PTR(s->window)) + cur_match;
        if (match[best_len] != scan_end ||
            match[best_len - 1] != scan_end1 ||
            *match != *scan ||
            *++match != scan[1]) {
            continue;
        }
        scan += 2;
        match++;
        do {
        } while (*++scan == *++match && *++scan == *++match &&
                 *++scan == *++match && *++scan == *++match &&
                 *++scan == *++match && *++scan == *++match &&
                 *++scan == *++match && *++scan == *++match &&
                 scan < strend);
        len = 0x102 - (s32)(strend - scan);
        scan = strend - 0x102;
        if (len > best_len) {
            s->match_start = (s32)cur_match;
            best_len = len;
            if (len >= nice_match) {
                break;
            }
            scan_end1 = scan[best_len - 1];
            scan_end = scan[best_len];
        }
    } while ((cur_match = prev[cur_match & wmask]) > limit && --chain_length != 0);

    if ((u32)best_len <= s->lookahead) {
        return (u32)best_len;
    }
    return s->lookahead;
}
