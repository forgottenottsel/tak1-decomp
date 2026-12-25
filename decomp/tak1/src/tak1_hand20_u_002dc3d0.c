#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad000[0x94];
    s32 joints;         /* 0x094 */
    u8 pad098[0x18];
    u8 joint_data[0x50];
    s32 owner;          /* 0x100 */
    u8 pad104[0xcc];
} Pose;

typedef struct {
    u8 pad000[0x10];
    s32 flags;          /* 0x010 */
    u8 pad014[0x8c];
    f32 health;         /* 0x0a0 */
    s32 pose;           /* 0x0a4 */
    s32 unk0a8;
    u8 unk0ac;
    u8 unk0ad;
    u8 pad0ae[2];
    s32 unk0b0;
    u8 is_active;       /* 0x0b4 */
    u8 pad0b5[3];
    s32 unk0b8;
    s32 unk0bc;
    s32 unk0c0;
    u8 pad0c4[0x40];
    u8 unk104;
    u8 pad105[0x5b];
    s32 name_hash;      /* 0x160 */
    s32 number;         /* 0x164 */
    u8 pad168[4];
    s32 unk16c;
    s32 unk170;
} Actor;

extern s32 av1_fn_0021ca78(s32 size, s32 alignment, s32 heap);
extern void *av1_fn_00380e38(void *to, s32 value, u32 size);
extern void av1_fn_002dc908(void *self);
extern s32 av1_fn_002b80f0(const void *name);
extern u8 av1_g_0042cdb0[];
extern s32 av1_gp_0042ab68; /* actors made so far */
extern s32 av1_g_0042c690[]; /* the flag that marks an actor */

#define POSE(self) ((Pose *)PS2_PTR((self)->pose))

/* Prepares a new actor: its pose, its place at the origin and its running number. */
void func_002DC3D0(Actor *self) {
    self->pose = av1_fn_0021ca78(sizeof(Pose), 16, 0);
    av1_fn_00380e38(POSE(self), 0, sizeof(Pose));
    POSE(self)->joints = PS2_ADDR(POSE(self)->joint_data);
    POSE(self)->owner = self->pose;
    av1_fn_002dc908(self);
    self->health = 100.0f;
    self->unk0ac = 0;
    self->unk0ad = 0;
    self->unk104 = 0;
    self->unk0a8 = 0;
    self->unk0b0 = 0;
    self->unk16c = 0;
    self->flags |= av1_g_0042c690[0];
    self->number = av1_gp_0042ab68++;
    self->unk0bc = 0;
    self->unk0c0 = 0;
    self->unk0b8 = 0;
    self->is_active = 1;
    self->name_hash = av1_fn_002b80f0(av1_g_0042cdb0);
    self->unk170 = 0;
}
