#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_001c19a0(s32 actor, s32 channel, s32 a2, s32 a3, s32 a4, s32 a5);
extern void av1_fn_001c3138(s32 self, s32 form);
extern void av1_fn_002b8a20(s32 model, s32 a1, s32 from, s32 a3);
extern void av1_fn_002dc850(s32 actor, s32 model);
extern void av1_fn_00252e90(s32 anim, u16 frame);
extern s32 av1_g_0040aa68[][5]; /* a row per form; column 4 is the actor kind */

enum { FORM_NONE = 10 };

typedef struct {
    u8 loaded;
    u8 pad1[3];
    s32 model;
    s32 aux;
} Form;

typedef struct {
    s32 actor;       /* 0x00 */
    u8 pad04[4];
    Form forms[10];  /* 0x08 */
    s32 current;     /* 0x80 */
    s32 recent[1];   /* 0x84: last forms used, newest first, ends with FORM_NONE */
} Shifter;

typedef struct {
    u8 pad000[0xa4];
    s32 body;       /* 0xa4 */
    u8 pad0a8[0x14];
    s32 aux;        /* 0xbc */
    u8 pad0c0[0x174];
    s32 kind;       /* 0x234 */
    u8 pad238[0x60];
    f32 elapsed;    /* 0x298 */
    f32 duration;   /* 0x29c */
    u8 pad2a0[0x8c];
    s32 mode;       /* 0x32c */
} Actor;

typedef struct {
    u8 pad000[0x90];
    s32 anim;       /* 0x90 */
    u8 pad094[0x70];
    u32 flags;      /* 0x104 */
} Body;

typedef struct {
    u8 pad00[0xa];
    s16 frame;      /* 0x0a */
    u8 pad0c[4];
    s32 clip;       /* 0x10 */
} Anim;

typedef struct {
    u8 pad00[0xc];
    u32 frames;     /* 0x0c */
} Clip;

#define ACTOR(s) ((Actor *)PS2_PTR((s)->actor))
#define BODY(a) ((Body *)PS2_PTR((a)->body))
#define ANIM(b) ((Anim *)PS2_PTR((b)->anim))



/* Changes the actor into another form: moves it to the front of the recent list, blends in the models of the forms before it
 * and puts the new animation at the same point of its length. Returns 0 when the form has no model. */
s32 func_001C2DB8(Shifter *self, s32 form) {
    if (form != self->current) {
        s32 i;

        if (self->current != 2) av1_fn_001c19a0(self->actor, 0x2300, 1, 1, 0, 1);
        if (!self->forms[form].loaded) av1_fn_001c3138(PS2_ADDR(self), form);
        if (self->forms[form].model == 0) return 0;

        i = 0;
        while (self->recent[i] != form && self->recent[i] != FORM_NONE) i++;
        for (i--; i >= 0; i--) {
            s32 old = self->recent[i];
            self->recent[i + 1] = old;
            av1_fn_002b8a20(self->forms[form].model, 0, self->forms[old].model, 0);
        }
        if (self->current == 0 && ACTOR(self)->mode == 8) BODY(ACTOR(self))->flags &= ~0x200U;
        self->recent[0] = form;
        av1_fn_002dc850(self->actor, self->forms[form].model);
        ACTOR(self)->kind = av1_g_0040aa68[form][4];
        ACTOR(self)->aux = self->forms[form].aux;
        self->current = form;
        if (BODY(ACTOR(self))->anim != 0) {
            f32 done;
            ANIM(BODY(ACTOR(self)))->frame = -1;
            {
                f32 duration = ACTOR(self)->duration;
                done = ACTOR(self)->elapsed / duration;
            }
            av1_fn_00252e90(BODY(ACTOR(self))->anim, (u16)(s32)(done * (f32)(((Clip *)PS2_PTR(ANIM(BODY(ACTOR(self)))->clip))->frames - 1)));
        }
    }
    return 1;
}
