#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct Clk_34e340 {
    f32 scale;  /* 0x00 */
    f32 start;  /* 0x04 */
    s32 vt;     /* 0x08 */
    s32 pad0c;
    f32 len;    /* 0x10 */
} Clk_34e340;

typedef struct Obj_34e340 {
    s32 owner;        /* 0x00 */
    u8 pad04[76];
    s32 state;        /* 0x50: 0 fade-in, 1 fade-out, 2 playing */
    Clk_34e340 c84;   /* 0x54 */
    Clk_34e340 c104;  /* 0x68 */
    u8 pad7c[4];
    s32 snd;          /* 0x80 */
    u8 paused;        /* 0x84 */
    u8 pad85[3];
    s32 delay;        /* 0x88 */
    u32 next;         /* 0x8c */
    s32 cb;           /* 0x90 */
    u8 pad94[4];
    s32 cbarg;        /* 0x98 */
    u8 cbdone;        /* 0x9c */
} Obj_34e340;

extern void av1_fn_0034e840(void *o);
extern u32 av1_fn_0034e970(void *o);
extern void av1_fn_0034ecc8(void *o);
extern s32 av1_fn_0035a4e0(s32 snd);
extern s32 av1_fn_0035a580(s32 snd);

/* owner->GetTimeMs() */
static __inline__ u32 now_(s32 owner) {
    s32 vt = *(s32 *)PS2_PTR(owner + 32);
    return PS2_CALLFN(u32, (s32), *(s32 *)PS2_PTR(vt + 76))(owner + *(s16 *)PS2_PTR(vt + 72));
}

/* True once the clock has run past its length. */
static __inline__ s32 expired_(Clk_34e340 *c, u32 now) {
    return 0.0f < (f32)now * 0.001f - c->start - c->len;
}

/* Per-frame update of a streamed sound with fades: fires the ready callback, then advances the fade state. */
void func_0034E340(Obj_34e340 *o) {
    if (o->cb != 0 && !o->cbdone && o->snd != 0 && av1_fn_0035a580(o->snd) >= 0) {
        PS2_CALLFN(void, (s32, s32), o->cb)(o->cbarg, o->snd);
        o->cb = 0;
        o->cbdone = 1;
    }
    if (o->paused) return;
    if (o->delay > 0) {
        o->delay--;
        return;
    }
    if (now_(o->owner) < o->next) return;
    if ((o->snd != 0 && av1_fn_0035a4e0(o->snd) == 0) || (o->state == 1 && (u8)expired_(&o->c104, now_(o->owner)))) {
        av1_fn_0034ecc8(o);
    }
    if (o->snd == 0) {
        o->next = av1_fn_0034e970(o);
        return;
    }
    if (o->state != 2) av1_fn_0034e840(o);
    if (o->state == 0 && (u8)expired_(&o->c84, now_(o->owner))) o->state = 2;
    o->next = now_(o->owner) + (o->state == 2 ? 100 : 30);
}
