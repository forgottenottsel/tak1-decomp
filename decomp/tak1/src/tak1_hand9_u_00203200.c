#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002031e0(void *self);
extern s32 av1_fn_00203480(void *self);
extern void av1_fn_002034c0(void *self, s32 animation);

typedef struct {
    s32 pad_000;
    s32 vtable;
    u8 pad_008[0x50];
    f32 value_0;
    u8 pad_05c[0x4b4];
    s32 target;
    s32 mode;
    u8 flag_0;
    u8 pad_519[0x3];
    f32 value_1;
    ps2_u128 vector_0;
    u8 flag_1;
    u8 pad_531[0xf];
    ps2_u128 vector_1;
    f32 value_2;
    f32 value_3;
    u8 pad_558[0x8];
    ps2_u128 vector_2;
    ps2_u128 vector_3;
    f32 value_4;
    u8 flag_2;
    u8 flag_3;
    u8 flag_4;
    u8 pad_587[0xd];
    f32 value_5;
    f32 value_6;
    f32 value_7;
    f32 value_8;
    f32 value_9;
    u8 pad_5a8[0x8];
    ps2_u128 vector_4;
    f32 value_10;
    u8 pad_5c4[0xc];
    ps2_u128 vector_5;
} Actor;

typedef struct {
    ps2_u128 vector_0;
    ps2_u128 vector_1;
    ps2_u128 vector_2;
    ps2_u128 vector_3;
    ps2_u128 vector_4;
    ps2_u128 vector_5;
    f32 value_0;
    f32 value_1;
    f32 value_2;
    f32 value_3;
    f32 value_4;
    f32 value_5;
    f32 value_6;
    f32 value_7;
    f32 value_8;
    f32 value_9;
    f32 value_10;
    s32 animation;
    s32 target;
    s32 mode;
    u64 flags; /* one bit for each of the actor's */
} SavedActor;

/* Copies the actor's state to the saved one, or back from it. */
void func_00203200(Actor *self, SavedActor *saved, s32 is_saving) {
    if (is_saving) {
        saved->vector_0 = self->vector_0;
        saved->vector_1 = self->vector_1;
        saved->vector_2 = self->vector_2;
        saved->vector_3 = self->vector_3;
        saved->vector_4 = self->vector_4;
        saved->vector_5 = self->vector_5;
        saved->value_0 = self->value_0;
        saved->value_1 = self->value_1;
        saved->value_2 = self->value_2;
        saved->value_3 = self->value_3;
        saved->value_4 = self->value_4;
        saved->value_5 = self->value_5;
        saved->value_6 = self->value_6;
        saved->value_7 = self->value_7;
        saved->value_8 = self->value_8;
        saved->value_9 = self->value_9;
        saved->value_10 = self->value_10;
        saved->animation = av1_fn_00203480(self);
        saved->target = self->target;
        saved->mode = self->mode;
        saved->flags = (saved->flags & ~(u64)1) | (self->flag_0 & 1);
        saved->flags = (saved->flags & ~(u64)2) | ((u64)(self->flag_1 & 1) << 1);
        saved->flags = (saved->flags & ~(u64)4) | ((u64)(self->flag_2 & 1) << 2);
        saved->flags = (saved->flags & ~(u64)8) | ((u64)(self->flag_3 & 1) << 3);
        saved->flags = (saved->flags & ~(u64)16) | ((u64)(self->flag_4 & 1) << 4);
    } else {
        PS2_CALLFN(s32, (s32), *(s32 *)PS2_PTR(self->vtable + 0x44))(PS2_ADDR(self) + *(s16 *)PS2_PTR(self->vtable + 0x40));
        av1_fn_002034c0(self, saved->animation);
        self->vector_0 = saved->vector_0;
        self->vector_1 = saved->vector_1;
        self->vector_2 = saved->vector_2;
        self->vector_3 = saved->vector_3;
        self->vector_4 = saved->vector_4;
        self->vector_5 = saved->vector_5;
        self->value_0 = saved->value_0;
        self->value_1 = saved->value_1;
        self->value_2 = saved->value_2;
        self->value_3 = saved->value_3;
        self->value_4 = saved->value_4;
        self->value_5 = saved->value_5;
        self->value_6 = saved->value_6;
        self->value_7 = saved->value_7;
        self->value_8 = saved->value_8;
        self->value_9 = saved->value_9;
        self->value_10 = saved->value_10;
        self->target = saved->target;
        self->mode = saved->mode;
        self->flag_0 = (u8)saved->flags & 1;
        self->flag_1 = (u8)(saved->flags >> 1) & 1;
        self->flag_2 = (u8)(saved->flags >> 2) & 1;
        self->flag_3 = (u8)(saved->flags >> 3) & 1;
        self->flag_4 = (u8)(saved->flags >> 4) & 1;
    }
    av1_fn_002031e0(self);
}
