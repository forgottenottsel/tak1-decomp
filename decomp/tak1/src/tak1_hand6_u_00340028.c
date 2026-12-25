#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0025ac28(u16 id, u16 mask);
extern s32 av1_fn_0025c840(u16 id);
extern s32 av1_fn_0025c9a0(u16 id);
extern u16 av1_fn_00253cd0(void *a0, s32 a1);
extern s32 av1_fn_0028d5c0(s32 a0, const char *a1, s32 a2, s32 a3);
extern const char av1_g_0042b8c0[];

#define ALL_FRAMES 0x12345678

typedef struct {
    u32 pad0;
    u16 x, y;
    u16 pad8;
    u16 w, h;
    u16 extra;
} Frame;

typedef struct {
    u8 pad0[0x24];
    u32 count;
    s32 packed;
    s32 pad2c;
    u32 frames;
} Sheet;

typedef struct {
    u8 pad0[0x10];
    u32 sheet;
    s32 name;
    u32 frame;
    s32 w, h;
} Sprite;

void func_00340028(Sprite *o, s32 name, u32 frame) {
    Sheet *sh;

    if (name != 0) {
        if (o->name != name) {
            o->sheet = (u32)av1_fn_0028d5c0(0x82, av1_g_0042b8c0, name, 0);
            if (o->sheet == 0) o->sheet = (u32)av1_fn_0028d5c0(0x86, av1_g_0042b8c0, name, 0);
        }
    }
    if (name == 0) {
        o->sheet = 0;
        o->name = 0;
        o->frame = 0;
    }
    sh = (Sheet *)PS2_PTR(o->sheet);
    if (sh != 0) {
        if (frame != ALL_FRAMES) frame %= sh->count;
        if (o->name != name || o->frame != frame) {
            s32 mw;
            s32 mh;

            o->name = name;
            o->frame = frame;
            mw = 0;
            mh = 0;
            o->w = 0;
            o->h = 0;
            if (frame == ALL_FRAMES) {
                o->h = o->w = 0x40;
            } else if (sh->packed == 0) {
                u16 id = av1_fn_00253cd0(sh, (s32)frame);
                if (av1_fn_0025ac28(id, 8) != 0) {
                    o->w = av1_fn_0025c9a0(id);
                    o->h = av1_fn_0025c840(id);
                } else {
                    o->w = av1_fn_0025c840(id);
                    o->h = av1_fn_0025c9a0(id);
                }
            } else {
                Frame *f = (Frame *)PS2_PTR(sh->frames);
                s32 n = f[frame].extra;
                s32 i;

                for (i = 0; i <= n; i++) {
                    s16 w = (s16)(f[frame + i].w + f[frame + i].x);
                    s16 h = (s16)(f[frame + i].h + f[frame + i].y);
                    if (w > mw) mw = w;
                    if (h > mh) mh = h;
                }
                o->w = mw;
                o->h = mh;
            }
        }
    }
}
