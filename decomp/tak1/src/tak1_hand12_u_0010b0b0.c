#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0010cbc8(void *self);
extern void av1_fn_0010b388(void *self);
extern s32 av1_fn_0010b550(void *self);
extern s32 av1_fn_0010b390(void *self, s32 token, s32 low, s32 high);
extern s32 av1_fn_00385298(const void *a, const void *b);
extern void *av1_fn_002fed30(const void *name);
extern void av1_fn_002c3920(void *dispatcher, u32 message, s32 a2, s32 a3, void *target);
extern void av1_fn_002c3a80(void *dispatcher, u32 message, s32 a2, s32 a3, void *target);
extern u8 av1_g_004442a8[];
/* "go", "stop", "thorns" and "all" */
extern u8 av1_g_00420b28[];
extern u8 av1_g_00420b30[];
extern u8 av1_g_00420b38[];
extern u8 av1_g_00420b40[];

/* Plays a list of timed events on an actor. */
typedef struct {
    u8 pad_000[0x3c];
    s32 first_wave, second_wave;
    u8 pad_044[0xc];
    ps2_u128 position;
    ps2_u128 rotation;
    ps2_u128 scale;
    u8 pad_080[0x60];
    f32 next_time;
    s32 flags;
    u8 pad_0e8[0x6c];
    s32 option;
    u8 pad_158[4];
    char effect_name[0x64];
    s32 event;
} Animator;
/* Sends the messages that are due by the given time to one actor or to all; false when one is malformed. */
s32 func_0010B0B0(Animator *self, f32 time) {
    while (self->next_time <= time) {
        if (!av1_fn_0010cbc8(self)) return 0;
        if (self->event == 9) {
            u32 message;
            if (!av1_fn_0010b390(self, 43, -1, -1)) return 0;
            if (av1_fn_00385298(self->effect_name, av1_g_00420b28) == 0) message = 0x2000c;
            else if (av1_fn_00385298(self->effect_name, av1_g_00420b30) == 0) message = 0x2000d;
            else if (av1_fn_00385298(self->effect_name, av1_g_00420b38) == 0) message = 0x200d0;
            else return 0;
            if (!av1_fn_0010b390(self, 13, -1, -1)) return 0;
            if (av1_fn_00385298(self->effect_name, av1_g_00420b40) == 0) {
                av1_fn_002c3920(av1_g_004442a8, message, 0, 0, 0);
            } else {
                void *target = av1_fn_002fed30(self->effect_name);
                if (target == 0) return 0;
                av1_fn_002c3a80(av1_g_004442a8, message, 0, 0, target);
            }
        } else {
            av1_fn_0010b388(self);
            return 0;
        }
        if (!av1_fn_0010b550(self)) return 0;
    }
    return 1;
}
