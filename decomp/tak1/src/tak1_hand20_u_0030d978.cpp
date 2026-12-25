#include "ps2_types.h"
#include "ps2_new.h"
#include "ps2_vu0_mmi.h"

extern "C" {

struct Array {
    s32 data;
    s32 count;
    s32 capacity;
    s32 grow;
    u8 clear;
};

typedef struct {
    u8 pad000[0xc];
    s32 skeleton;
    u8 pad010[0xf4];
    u32 flags; /* 0x104 */
} Model;

typedef struct {
    u8 pad000[0x10];
    s32 flags; /* 0x010 */
    u8 pad014[0x90];
    s32 model; /* 0x0a4: Model */
    u8 pad0a8[0x1e2];
    u8 has_properties; /* 0x28a */
    u8 pad28b[0x1fd];
    s32 state; /* 0x488 */
    u8 pad48c[0xd4];
    f32 speed; /* 0x560 */
    u8 field_564, field_565, field_566;
    u8 can_carry; /* 0x567 */
    u8 field_568, field_569, field_56a, field_56b, field_56c;
    u8 pad56d[7];
    u8 field_574;
    u8 pad575[0xb];
    s32 field_580;
    f32 field_584;
    f32 start_speed; /* 0x588 */
    u8 pad58c[4];
    u8 field_590;
    u8 pad591[0x4f];
    s32 rider_bone; /* 0x5e0: Bone */
    u8 pad5e4[0x14];
    s32 field_5f8;
    f32 field_5fc;
    s32 field_600;
    u8 pad604[0x1c];
    Array contacts; /* 0x620 */
} Mover;

extern s32 av1_fn_0030bd90(void *self);
extern s32 av1_gp_0042c6b0;
extern u8 av1_g_0042cf10[]; /* the property reader */
extern void av1_fn_0030ba40(void *reader);
extern void av1_fn_0030ba48(void *reader, const void *section);
extern f32 av1_fn_0030ba78(void *reader, const void *section, const void *name);
extern const u8 av1_g_0042b1f8[]; /* "mover_info" */
extern const u8 av1_g_0042b208[]; /* "mover_step_up" */
extern const u8 av1_g_0042b218[]; /* "stepup_height" */
extern const u8 av1_g_0042b228[]; /* "riderbone" */
extern f32 av1_g_0042b234[];      /* the value of a property that is not set */
extern void av1_fn_0030e208(void *self, f32 height);
extern void *av1_fn_0030b660(void *memory, const void *name, s32 skeleton);
extern void av1_fn_0030b688(void *bone, s32 how);
extern void av1_fn_00380e38(void *dst, s32 value, u32 size);

typedef struct {
    s32 bone;
    u8 pad04[0x4c];
} Bone;

#define DELETE 3 /* destroy, then free */
#define MODEL_FLAG_24 0x1000000

static __inline__ void array_clear(Array *array) {
    if (array->clear && array->data) av1_fn_00380e38(PS2_PTR(array->data), 0, array->capacity * 4);
    array->count = 0;
}

/* Reads how high the mover can step, when it has properties. */
static __inline__ void read_step_height(Mover *self) {
    f32 height;
    av1_fn_0030ba40(av1_g_0042cf10);
    av1_fn_0030ba48(av1_g_0042cf10, av1_g_0042b1f8);
    height = av1_fn_0030ba78(av1_g_0042cf10, av1_g_0042b208, av1_g_0042b218);
    if (height != av1_g_0042b234[0]) av1_fn_0030e208(self, height);
}

static __inline__ void set_can_carry(Mover *self, bool on) { self->can_carry = on; }

/* Sets up a mover; false if its base cannot be set up. */
bool func_0030D978(Mover *self) {
    Bone *bone;
    if (!av1_fn_0030bd90(self)) return false;
    self->flags |= av1_gp_0042c6b0;
    self->state = 2;
    self->field_568 = 0;
    ((Model *)PS2_PTR(self->model))->flags &= ~MODEL_FLAG_24;
    self->field_590 = 0;
    self->start_speed = self->speed;
    self->field_574 = 0;
    self->field_600 = 0;
    if (self->has_properties) read_step_height(self);
    bone = (Bone *)av1_fn_0030b660(PS2_NEW Bone, av1_g_0042b228, ((Model *)PS2_PTR(self->model))->skeleton);
    self->rider_bone = PS2_ADDR(bone);
    if (bone->bone == 0) {
        if (bone) av1_fn_0030b688(bone, DELETE);
        self->rider_bone = 0;
    }
    self->field_584 = 2.0f;
    self->field_580 = -1;
    self->field_564 = 1;
    self->field_5fc = 0.5f;
    self->field_5f8 = 0;
    array_clear(&self->contacts);
    set_can_carry(self, true);
    self->field_565 = 0;
    self->field_566 = 0;
    self->field_569 = 0;
    self->field_56b = 0;
    self->field_56a = 0;
    self->field_56c = 0;
    return true;
}

}
