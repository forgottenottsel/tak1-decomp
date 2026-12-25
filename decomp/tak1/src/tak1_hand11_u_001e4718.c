#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s32 id[2]; } Lines;
typedef struct { u8 pad0[0xc]; s32 anim; } Motion;
typedef struct { u8 pad0[0x318]; s32 state; } Rider;
typedef struct { u8 pad0[0xa4]; s32 body; u8 pada8[0x3da0]; s32 rider; } Player;
typedef struct { u8 pad0[0x104]; s32 flags; u8 pad108[0x20]; s32 anim; u8 pad12c[0x30]; s32 model; u8 pad160[8]; s32 anims; } Mount;
typedef struct { s32 mount; s32 player; s16 frame; u8 pada[2]; s32 mounting; s32 busy; } Request;
typedef struct { s32 req; } Task;

extern void av1_fn_0013dd08(s32 a0, s32 a1, s32 a2);
extern void av1_fn_001be308(void *a0, s32 a1);
extern void av1_fn_001be468(void *a0, s32 a1);
extern void av1_fn_0021f800(s32 a0);
extern void av1_fn_0021f948(void);
extern void av1_fn_002881e0(void *a0, void *a1, s32 a2);
extern s32 av1_fn_00289430(void *a0);
extern s32 av1_fn_00298c70(void *a0, s32 a1);
extern s32 av1_fn_002c1660(void *a0);
extern s32 av1_fn_002c2848(void *a0);
extern s32 av1_fn_002c5ea0(void *a0, s32 a1);
extern s32 av1_gp_00421f38;
extern u8 av1_g_00422918[];
extern u8 av1_g_004266f0[];
extern u8 av1_g_0042cdf0[8];
extern void *av1_g_0042cb10;

/* Coroutine: plays the mount or dismount animation, then attaches or releases the rider. */
void func_001E4718(void) {
    Lines lines = *(Lines *)(void *)av1_g_004266f0;
    Task *task = av1_g_0042cb10;
    Player *player = (Player *)PS2_PTR(((Request *)PS2_PTR(task->req))->player);
    Mount *mount = (Mount *)PS2_PTR(((Request *)PS2_PTR(task->req))->mount);
    u8 *busy = (u8 *)PS2_PTR(((Request *)PS2_PTR(task->req))->busy);
    s32 frame = ((Request *)PS2_PTR(task->req))->frame;
    s32 was_idle = ((Rider *)PS2_PTR(player->rider))->state == 2;
    s32 on;
    s32 anim;

    if (av1_fn_00289430(mount) == 0) {
        if (((Request *)PS2_PTR(task->req))->mounting != 0) {
            on = 1;
            anim = av1_fn_00298c70(PS2_PTR(mount->anims), 0x3e80053);
        } else {
            on = 0;
            anim = av1_fn_00298c70(PS2_PTR(mount->anims), 0x3e80054);
        }
        av1_fn_001be468(player, !on);
        while (av1_fn_002c2848(PS2_PTR(mount->model)) == 0) {
            Motion *motion = (Motion *)(void *)(((u8 *)PS2_PTR(player->body)) + 0x11c);
            if (motion->anim != anim || av1_fn_002c1660(motion) >= frame) break;
            av1_fn_0021f800(1);
        }
        if (mount->anim == anim && ((Rider *)PS2_PTR(player->rider))->state == 0) {
            av1_fn_001be308(player, on);
            if (on != 0) {
                mount->flags |= 0x400;
                av1_fn_002881e0(av1_g_00422918, player, 0);
                if (was_idle && av1_fn_002c5ea0(av1_g_0042cdf0, 100) < 15) {
                    s32 voice = av1_gp_00421f38;
                    av1_fn_0013dd08(voice, lines.id[av1_fn_002c5ea0(av1_g_0042cdf0, 1)], 0x614);
                }
            } else {
                mount->flags |= 0x2000;
            }
        }
    }
    *busy = 0;
    av1_fn_0021f948();
}
