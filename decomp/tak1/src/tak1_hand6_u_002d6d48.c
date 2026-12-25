#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct Strm_2d6d48 {
    u8 pad00[16];
    s32 state;  /* 0x10 */
    s32 buf;    /* 0x14 */
    s32 cur;    /* 0x18 */
    s32 size;   /* 0x1c */
    s32 pos;    /* 0x20 */
    u8 name[4]; /* 0x24 */
} Strm_2d6d48;

extern s32 av1_fn_0021a890(void *name, s32 *size, void *tmp);
extern void av1_fn_0021d098(s32 buf);
extern s32 av1_fn_002d6d20(void *s, s32 cur);
extern s32 av1_g_0043f9a4[];
extern s8 av1_g_00427e8c;
extern s32 av1_g_00427e90;

/* Streaming state 2: loads the file on first use, then steps one record and stops at the end marker. */
void func_002D6D48(Strm_2d6d48 *s) {
    u8 tmp[16];
    s32 n;
    s32 v;
    if (s->state != 2) return;
    if (s->size == 0) {
        s->cur = s->buf = av1_fn_0021a890(s->name, &s->size, tmp);
        av1_g_00427e8c = 1;
    }
    n = av1_fn_002d6d20(s, s->cur);
    s->pos += n;
    s->cur += n;
    v = *(s32 *)PS2_PTR(s->cur);
    av1_g_00427e90 = v;
    s->cur += 4;
    s->pos += 4;
    if (s->pos < s->size && (u32)v != 0xffffffffU) return;
    s->state = 3;
    av1_fn_0021d098(s->buf);
    av1_g_00427e8c = 0;
    av1_g_00427e90 = av1_g_0043f9a4[0];
}
