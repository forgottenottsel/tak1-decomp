#include "ps2_types.h"

typedef struct {
    u16 fc;
    u16 dl;
} Av1CtData;

typedef struct {
    u8 pad[0xa74];
    Av1CtData bl_tree[39];
} Av1DeflateState;

void av1_s9w1s1_002cc270(Av1DeflateState *s, Av1CtData *tree, s32 max_code) {
    s32 n;
    s32 prevlen;
    s32 curlen;
    s32 nextlen;
    s32 count;
    s32 max_count;
    s32 min_count;

    prevlen = -1;
    nextlen = tree[0].dl;
    count = 0;
    max_count = 7;
    min_count = 4;

    if (nextlen == 0) {
        max_count = 138;
        min_count = 3;
    }
    tree[max_code + 1].dl = (u16)0xffff;

    for (n = 0; n <= max_code; n++) {
        curlen = nextlen;
        nextlen = tree[n + 1].dl;
        if (++count < max_count && curlen == nextlen) {
            continue;
        } else if (count < min_count) {
            s->bl_tree[curlen].fc += (u16)count;
        } else if (curlen != 0) {
            if (curlen != prevlen) {
                s->bl_tree[curlen].fc++;
            }
            s->bl_tree[16].fc++;
        } else if (count <= 10) {
            s->bl_tree[17].fc++;
        } else {
            s->bl_tree[18].fc++;
        }
        count = 0;
        prevlen = curlen;
        if (nextlen == 0) {
            max_count = 138;
            min_count = 3;
        } else if (curlen == nextlen) {
            max_count = 6;
            min_count = 3;
        } else {
            max_count = 7;
            min_count = 4;
        }
    }
}
