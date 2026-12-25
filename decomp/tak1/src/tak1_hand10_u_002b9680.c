#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00298c70(s32 model, s32 name);
extern s32 av1_fn_002c14e0(s32 flags);
extern s32 av1_fn_002c1580(s32 anim);
extern s32 av1_fn_002c15b0(s32 anim);
extern void av1_fn_002c2860(s32 mixer, void *track, s32 a2);
extern void av1_fn_002c26f0(s32 mixer, void *update, s32 a2, s32 blend, s32 flags, void *voice, void *track);
extern u8 av1_g_002c1500[];

typedef struct {
    u8 pad_00[0x10];
    s32 flags;           /* 0x10 */
} Anim;

typedef struct {
    u16 frame;           /* 0x00 */
    u8 pad_02[6];
    u32 flags;           /* 0x08 */
    s32 current;         /* 0x0c: Anim */
    s32 next;            /* 0x10: Anim */
} Voice;

typedef struct {
    u8 pad_000[0x108];
    Voice voices[4];     /* 0x108 */
    s32 tracks[4];       /* 0x158 */
    s32 model;           /* 0x168 */
    u8 pad_16c[8];
    s32 mixer;           /* 0x174 */
} Machine;

/* Starts an animation on the slot that the mask selects. The start time -1 keeps the relative position of the
 * animation that plays now; -2 is the last frame. */
void func_002B9680(Machine *m, s32 name, s32 start, s32 mask) {
    s32 slot;
    s32 blend;
    Voice *voice;
    s32 *track;
    s32 flags;
    switch ((u32)mask & 0x30100) {
    case 0:
    default:
        slot = 0;
        blend = 2;
        break;
    case 0x100:
        slot = 1;
        blend = 1;
        break;
    case 0x10000:
        slot = 2;
        blend = 1;
        break;
    case 0x20000:
        slot = 3;
        blend = 1;
        break;
    }
    if (mask & 0x200) {
        blend = 3;
    }
    if (mask & 0x400) {
        blend = 0;
    }
    voice = &m->voices[slot];
    track = &m->tracks[slot];
    if ((mask & 0x40000) && voice->current == av1_fn_00298c70(m->model, name)) {
        return;
    }
    voice->next = av1_fn_00298c70(m->model, name);
    if (start == -1) {
        f32 position = (f32)voice->frame / (f32)av1_fn_002c1580(voice->current);
        start = (s32)((f32)av1_fn_002c15b0(voice->next) * position);
    }
    voice->frame = (u16)(s32)((f32)start * 10.000001f);
    if (start == -2) {
        voice->frame = (u16)(av1_fn_002c1580(voice->next) - 1);
    }
    av1_fn_002c2860(m->mixer, track, 20);
    if (mask & 0x4000) {
        if (voice->current == voice->next) {
            mask |= 0x20;
        } else {
            mask = (s32)((u32)mask & 0xffffffdfU);
        }
    }
    voice->flags = (u16)mask;
    voice->current = voice->next;
    if (voice->flags & 0x10) {
        flags = av1_fn_002c14e0(((const Anim *)PS2_PTR(voice->current))->flags);
    } else {
        flags = ((const Anim *)PS2_PTR(voice->current))->flags;
    }
    av1_fn_002c26f0(m->mixer, av1_g_002c1500, 0, blend, flags, voice, track);
}
