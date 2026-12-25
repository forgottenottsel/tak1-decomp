#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad00[0xc0];
    s32 parent;         /* 0xc0 */
    u8 padc4[0x14];
    s32 shape;          /* 0xd8 */
} Bone;

typedef struct { s32 bone; u8 pad04[0x3c]; } Link;

typedef struct {
    s32 pad00;
    s32 name;           /* 0x04 */
    s32 pad08;
    s32 links;          /* 0x0c */
    s32 pad10;
    f32 reach;          /* 0x14: squared */
} Chain;


extern s32 av1_fn_0022a780(s32 log, const char *text);
extern s32 av1_fn_002d8620(char *text);
extern s32 av1_fn_002e0bf8(void *self, s32 bone, s32 shape, s32 flags, void *offset);
extern s32 av1_fn_003821d0(char *text, const char *format, ...);
extern u8 av1_g_00413998[];
extern s32 av1_g_004283ac;

static __inline__ f32 length_squared(ps2_u128 v) {
    ps2_u128 sum, sq;
    f32 r;
    PS2_VU0J_ONE(sum);
    PS2_VU0J_V3(mul, xyzw, sq, v, v);
    PS2_VU0J_ADDAY_MADDZK(sum, sq);
    PS2_VU0J_QMFC2(r, sum);
    return r;
}

/* Places a link of the chain; its bone must hang on the bone of the link before it. */
s32 func_002DFA00(Chain *self, s32 index, s32 place, ps2_u128 *offset) {
    const Link *link = (const Link *)PS2_PTR(index * (s32)sizeof(Link) + self->links);
    const Bone *bone = (const Bone *)PS2_PTR(link->bone);
    f32 reach;

    if (bone->parent != link[-1].bone) {
        char text[256];
        av1_fn_003821d0(text, (const char *)av1_g_00413998, index - 1, self->name, index);
        av1_fn_002d8620(text);
        av1_fn_0022a780(av1_g_004283ac, text);
        return 0;
    }
    av1_fn_002e0bf8(self, place, bone->shape, 0, offset);
    reach = length_squared(*offset);
    if (self->reach < reach) self->reach = reach;
    return 1;
}
