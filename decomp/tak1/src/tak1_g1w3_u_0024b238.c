#include "ps2_types.h"

struct Out {
    u16 *a;
    s32 b;
};

struct Sub {
    struct Out *out;
    s32 cap;
    s32 count;
};

struct Tree {
    u8 pad[0x778];
    struct Sub sub;
};

struct Arg {
    s32 has_data;
    u16 *val;
    u16 *children[8];
};

static inline void push_out(struct Sub *sub, u16 *a, s32 b) {
    if (sub->count < sub->cap) {
        sub->out[sub->count].a = a;
        sub->out[sub->count].b = b;
        sub->count++;
    }
}

void func_0024b238(struct Tree *t, struct Arg *arg) {
    s32 i;
    if (arg->has_data != 0) {
        push_out(&t->sub, arg->val, arg->has_data);
    }
    for (i = 0; i < 8; i++) {
        u16 *node = arg->children[i];
        if (node != 0) {
            struct Arg child;
            u32 mask;
            s32 j;
            u32 *src;
            u32 *dst;
            child.has_data = node[1];
            child.val = node + 2;
            mask = node[0];
            src = (u32 *)(node + 2 + node[1] * 2);
            dst = (u32 *)child.children;
            for (j = 7; j >= 0; j--) {
                if ((mask & 1) == 0) {
                    *dst = 0;
                } else {
                    *dst = *src++;
                }
                mask >>= 1;
                dst++;
            }
            func_0024b238(t, &child);
        }
    }
}
