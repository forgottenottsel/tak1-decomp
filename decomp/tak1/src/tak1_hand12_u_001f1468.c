#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_001f19c0(void *self);
extern void av1_fn_001f1a68(void *self, s32 state);
extern void av1_fn_001ed768(void *self);
extern s32 av1_fn_001f1420(void *self);
extern void av1_fn_001f1c10(void *self, void *data, s32 saving);
extern void av1_fn_001f1428(void *self);

/* The parts of a character controller that a saved state keeps. */
typedef struct {
    u8 pad_000[0xfea];
    u8 flag_fea, flag_feb, flag_fec;
    u8 pad_fed[7];
    s32 ground_kind;
    f32 time_ff8;
    u8 pad_ffc[4];
    ps2_u128 vec_1000;
    f32 height_1010;
    u8 pad_1014[12];
    ps2_u128 vec_1020;
    u8 pad_1030;
    u8 flag_1031;
    u8 pad_1032[6];
    s32 surface;
    f32 value_103c;
    ps2_u128 vec_1040;
    u8 pad_1050[16];
    ps2_u128 vec_1060, vec_1070, vec_1080, vec_1090;
    f32 value_10a0;
    u8 pad_10a4[12];
    ps2_u128 vec_10b0;
    u8 flag_10c0, flag_10c1, flag_10c2, flag_10c3;
    u8 pad_10c4[2];
    u8 flag_10c6;
    u8 pad_10c7;
    f32 value_10c8, value_10cc;
    u8 byte_10d0, byte_10d1;
    u8 pad_10d2[2];
    f32 value_10d4, value_10d8;
    u8 pad_10dc[0x68];
    s32 word_1144;
    u8 flag_1148, flag_1149;
    u8 pad_114a[2];
    s32 word_114c;
    f32 value_1150;
    s32 attachment;
} Controller;

/* The saved state itself; the state's own data follows it. */
typedef struct {
    s32 state;
    u8 pad_04[12];
    ps2_u128 vec_1000, vec_1020, vec_1040, vec_1060, vec_1070, vec_1080, vec_1090, vec_10b0;
    f32 time_ff8, height_1010, value_103c, value_10a0, value_10c8, value_10cc, value_10d4, value_10d8, value_1150;
    s32 ground_kind, surface, word_1144, word_114c;
    u8 byte_10d0, byte_10d1;
    u8 flag_fea : 1;
    u8 flag_feb : 1;
    u8 flag_fec : 1;
    u8 flag_1031 : 1;
    u8 flag_10c0 : 1;
    u8 flag_10c1 : 1;
    u8 flag_10c2 : 1;
    u8 flag_10c3 : 1;
    u8 flag_10c6 : 1;
    u8 has_attachment : 1;
    u8 flag_1148 : 1;
    u8 flag_1149 : 1;
} SavedState;

/* Saves the controller into a state record, or restores it from one. */
void func_001F1468(Controller *self, SavedState *saved, s32 saving) {
    if (saving) {
        saved->state = av1_fn_001f19c0(self);
        saved->vec_1000 = self->vec_1000;
        saved->vec_1020 = self->vec_1020;
        saved->vec_1040 = self->vec_1040;
        saved->vec_1060 = self->vec_1060;
        saved->vec_1070 = self->vec_1070;
        saved->vec_1080 = self->vec_1080;
        saved->vec_1090 = self->vec_1090;
        saved->vec_10b0 = self->vec_10b0;
        saved->time_ff8 = self->time_ff8;
        saved->height_1010 = self->height_1010;
        saved->value_103c = self->value_103c;
        saved->value_10a0 = self->value_10a0;
        saved->value_10c8 = self->value_10c8;
        saved->value_10cc = self->value_10cc;
        saved->value_10d4 = self->value_10d4;
        saved->value_10d8 = self->value_10d8;
        saved->value_1150 = self->value_1150;
        saved->ground_kind = self->ground_kind;
        saved->surface = self->surface;
        saved->word_1144 = self->word_1144;
        saved->word_114c = self->word_114c;
        saved->byte_10d0 = self->byte_10d0;
        saved->byte_10d1 = self->byte_10d1;
        saved->flag_fea = self->flag_fea;
        saved->flag_feb = self->flag_feb;
        saved->flag_fec = self->flag_fec;
        saved->flag_1031 = self->flag_1031;
        saved->flag_10c0 = self->flag_10c0;
        saved->flag_10c1 = self->flag_10c1;
        saved->flag_10c2 = self->flag_10c2;
        saved->flag_10c3 = self->flag_10c3;
        saved->flag_10c6 = self->flag_10c6;
        saved->has_attachment = self->attachment != 0;
        saved->flag_1148 = self->flag_1148;
        saved->flag_1149 = self->flag_1149;
    } else {
        u8 has_attachment;
        self->vec_1000 = saved->vec_1000;
        self->vec_1020 = saved->vec_1020;
        self->vec_1040 = saved->vec_1040;
        self->vec_1060 = saved->vec_1060;
        self->vec_1070 = saved->vec_1070;
        self->vec_1080 = saved->vec_1080;
        self->vec_1090 = saved->vec_1090;
        self->vec_10b0 = saved->vec_10b0;
        self->time_ff8 = saved->time_ff8;
        self->height_1010 = saved->height_1010;
        self->value_103c = saved->value_103c;
        self->value_10a0 = saved->value_10a0;
        self->value_10c8 = saved->value_10c8;
        self->value_10cc = saved->value_10cc;
        self->value_10d4 = saved->value_10d4;
        self->value_10d8 = saved->value_10d8;
        self->value_1150 = saved->value_1150;
        self->ground_kind = saved->ground_kind;
        self->surface = saved->surface;
        self->word_1144 = saved->word_1144;
        self->word_114c = saved->word_114c;
        self->byte_10d0 = saved->byte_10d0;
        self->byte_10d1 = saved->byte_10d1;
        self->flag_fea = saved->flag_fea;
        self->flag_feb = saved->flag_feb;
        self->flag_fec = saved->flag_fec;
        self->flag_1031 = saved->flag_1031;
        self->flag_10c0 = saved->flag_10c0;
        self->flag_10c1 = saved->flag_10c1;
        self->flag_10c2 = saved->flag_10c2;
        self->flag_10c3 = saved->flag_10c3;
        self->flag_10c6 = saved->flag_10c6;
        self->flag_1148 = saved->flag_1148;
        self->flag_1149 = saved->flag_1149;
        has_attachment = saved->has_attachment;
        if (has_attachment) av1_fn_001ed768(self);
        av1_fn_001f1a68(self, saved->state);
    }
    av1_fn_001f1c10(self, (u8 *)saved + av1_fn_001f1420(self), saving);
    av1_fn_001f1428(self);
}
