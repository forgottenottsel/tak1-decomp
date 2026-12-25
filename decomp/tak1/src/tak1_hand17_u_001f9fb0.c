#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad000[0x108]; u8 animation[0xc]; s32 clip; } Model;
typedef struct { u8 pad0000[0xa4]; s32 model; u8 pad00a8[0x43f0]; s32 item; } Body;
typedef struct { s32 body; u8 pad004[0xf4]; s16 wanted; u8 pad0fa[0xa]; s32 action; u8 is_running; } Player;

enum { ACTION_CRANK = 7, MESSAGE_CRANKED = 0x20011 };

#define BODY(self) ((const Body *)PS2_PTR((self)->body))
#define MODEL(self) ((const Model *)PS2_PTR(BODY(self)->model))

extern f32 av1_g_0042b840;  /* pi */
extern f32 av1_g_0042b844;  /* 2 pi */
extern u8 av1_g_004442a8[]; /* message queue */
extern s32 av1_fn_002c1690(const void *animation);
extern s32 av1_fn_002c1580(s32 clip);
extern void av1_fn_002c3920(void *queue, s32 message, const void *data, void *sender, s32 to);
extern s32 av1_fn_002be8c8(s32 model, s32 layer);

static __inline__ f32 angle_wrapped(f32 angle) {
    if (angle > 1000.0f || angle < -1000.0f) angle = 0.0f;
    while (angle < -av1_g_0042b840) angle += av1_g_0042b844;
    while (angle > av1_g_0042b840) angle -= av1_g_0042b844;
    return angle;
}

/* Runs the player's current action: tells a crank how far it has turned, and ends an animation that was replaced. */
void func_001F9FB0(Player *self) {
    switch (self->action) {
    case ACTION_CRANK: {
        s32 frame = av1_fn_002c1690(MODEL(self)->animation);
        s32 length = av1_fn_002c1580(MODEL(self)->clip);
        s32 angle = (s32)(angle_wrapped((f32)frame / (f32)length * av1_g_0042b844) * 1000.0f);
        av1_fn_002c3920(av1_g_004442a8, MESSAGE_CRANKED, &angle, self, BODY(self)->item ? BODY(self)->item + 0x200 : 0);
        break;
    }
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
        break;
    }
    if (self->wanted && (s16)av1_fn_002be8c8(BODY(self)->model, 0) != self->wanted) self->is_running = 0;
}
