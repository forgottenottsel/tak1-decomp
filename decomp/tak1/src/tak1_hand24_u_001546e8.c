#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

#define NO_INTEGER 0x7fffffff /* what the reader gives for a missing number */
#define NAME_SIZE 50

typedef struct { s32 bits; } Flags;
typedef struct { ps2_u128 row[3]; f32 x, y, z, w; } Matrix;
typedef struct {
    u8 pad_00[2];
    u16 flags;               /* 0x02 */
    u8 pad_04[0xc];
    Matrix world;            /* 0x10 */
} Frame;

/* A place in the level where a thing can appear. */
typedef struct {
    s32 frame;               /* 0x00 */
    s32 unk_04;
    u8 pad_08[8];
    ps2_u128 position;       /* 0x10 */
    s32 next;                /* 0x20 */
    u8 pad_24[0xc];
} Place;

typedef struct {
    u8 pad_000[0x10];
    Flags flags;             /* 0x010 */
    u8 pad_014[0x178];
    Flags how;               /* 0x18c */
    u8 pad_190[0x70];
    u8 listener[0x8a];       /* 0x200 */
    u8 has_settings;         /* 0x28a */
    u8 pad_28b[0x215];
    u8 place_name[NAME_SIZE];/* 0x4a0 */
    u8 name_4d2[NAME_SIZE];
    u8 name_504[NAME_SIZE];
    u8 name_536[NAME_SIZE];
    u8 name_568[NAME_SIZE];
    u8 name_59a[NAME_SIZE];
    u8 flag_5cc;
    u8 flag_5cd;
    u8 flag_5ce;
    u8 flag_5cf;
    u8 flag_5d0;
    u8 flag_5d1;
    u8 flag_5d2;
    u8 flag_5d3;
    u8 flag_5d4;
    u8 pad_5d5[3];
    s32 amount;              /* 0x5d8 */
    s32 unk_5dc;
    u8 has_kind;             /* 0x5e0 */
    s32 kind;                /* 0x5e4 */
    u8 flag_5e8;
    f32 number_5ec;
    f32 number_5f0;
    s32 unk_5f4;
    f32 scale;               /* 0x5f8 */
    u8 flag_5fc;
    u8 flag_5fd;
    f32 number_600;
    s32 unk_604;
    s32 unk_608;
    s32 places;              /* 0x60c */
    s32 unk_610;
    s32 wanted;              /* 0x614 */
} Spawner;

extern void *av1_fn_0021ca78(s32 size, s32 alignment, s32 a2); /* allocates memory */
extern void av1_fn_002c3768(void *events, void *listener, s32 a2);
extern void *av1_fn_002c4db0(void *scene, const void *name, s32 a2); /* finds a frame by name */
extern void av1_fn_0030ba40(void *settings);
extern void av1_fn_0030ba48(void *settings, void *section);
extern s32 av1_fn_0030ba50(void *settings, void *key, void *short_key);
extern f32 av1_fn_0030ba78(void *settings, void *key, void *short_key);
extern s32 av1_fn_0030baa0(void *settings, void *key, void *short_key);
extern s32 av1_fn_00324e30(void *self);
extern void *av1_fn_00380e38(void *to, s32 value, u32 size); /* memset */
extern void av1_fn_0038131c(void *to, s32 text); /* strcpy */
extern s32 av1_fn_003821d0(void *to, const void *format, ...); /* sprintf */
extern s32 av1_fn_00385298(const void *a, s32 b); /* strcmp */
extern s32 av1_g_003e2620[][14]; /* names with a number behind each */
extern s32 av1_g_0042c6f8;
extern s32 av1_g_0042c708;
extern u8 av1_g_003f3aa8[];
extern u8 av1_g_003f3ac0[];
extern u8 av1_g_003f3ad8[];
extern u8 av1_g_003f3af0[];
extern u8 av1_g_003f3b08[];
extern u8 av1_g_004231d0[];
extern u8 av1_g_004231e0[];
extern u8 av1_g_004231f0[];
extern u8 av1_g_00423200[];
extern u8 av1_g_00423210[];
extern u8 av1_g_00423220[];
extern u8 av1_g_00423230[];
extern u8 av1_g_00423240[];
extern u8 av1_g_00423250[];
extern u8 av1_g_00423260[];
extern u8 av1_g_00423270[];
extern u8 av1_g_00423280[];
extern u8 av1_g_00423290[];
extern u8 av1_g_004232a0[];
extern u8 av1_g_004232a8[];
extern u8 av1_g_004232b8[];
extern u8 av1_g_004232c0[];
extern u8 av1_g_004232d0[];
extern u8 av1_g_004232d8[];
extern u8 av1_g_004232e8[];
extern u8 av1_g_004232f8[];
extern u8 av1_g_00423308[];
extern u8 av1_g_0042cf10[];
extern u8 av1_g_004442a8[];
extern u8 av1_g_00444350[];

/* A constant that is a Flags object of its own. */
#define FLAGS(global) (*(const Flags *)(const void *)&(global))
#define SETTINGS ((void *)av1_g_0042cf10)
#define KIND_NUMBER(i) av1_g_003e2620[i][13]

/* The next frame of a numbered row of them, or 0. */
static __inline__ Frame *next_frame(u8 *text, const u8 *name, s32 *number) {
    av1_fn_003821d0(text, av1_g_00423308, name, *number);
    (*number)++;
    return av1_fn_002c4db0(av1_g_00444350, text, 0);
}

static __inline__ ps2_u128 matrix_position(const Matrix *m) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, m->z, m->x);
    PS2_MMI_PEXTLW_NV(v, m->y, v);
    return v;
}

/* Sets up what does not depend on the settings; tells whether the spawner has any. */
static __inline__ s32 set_up(Spawner *self) {
    self->flag_5e8 = 0;
    self->unk_5f4 = 0;
    self->flags.bits |= FLAGS(av1_g_0042c6f8).bits;
    self->how = FLAGS(av1_g_0042c708);
    return self->has_settings;
}

/* Reads the settings of a spawner from the level and collects the places it can use. */
s32 func_001546E8(Spawner *self) {
    s32 place_name = 0, name_4d2 = 0, name_504 = 0, name_536 = 0, name_568 = 0, name_59a = 0;
    s32 number = 0;
    s32 switch_5ce, switch_5d3, done;
    u8 text[64];

    av1_fn_002c3768(av1_g_004442a8, self->listener, 0x20000);
    if (av1_fn_00324e30(self) == 0) return 0;
    if (!set_up(self)) return 0;
    if (self->has_settings) {
        self->wanted = 1;
        av1_fn_0030ba40(SETTINGS);
        av1_fn_0030ba48(SETTINGS, av1_g_004231d0);
        name_536 = av1_fn_0030baa0(SETTINGS, av1_g_004231e0, av1_g_004231e0);
        place_name = av1_fn_0030baa0(SETTINGS, av1_g_004231f0, av1_g_004231f0);
        name_4d2 = av1_fn_0030baa0(SETTINGS, av1_g_00423200, av1_g_00423200);
        name_504 = av1_fn_0030baa0(SETTINGS, av1_g_00423210, av1_g_00423210);
        self->flag_5cd = av1_fn_0030ba50(SETTINGS, av1_g_00423220, av1_g_00423220) == 1;
        if (self->flag_5cd) {
            self->number_5ec = av1_fn_0030ba78(SETTINGS, av1_g_003f3aa8, av1_g_003f3aa8);
            self->number_5f0 = av1_fn_0030ba78(SETTINGS, av1_g_003f3ac0, av1_g_003f3ac0);
        }
        self->flag_5cf = av1_fn_0030ba50(SETTINGS, av1_g_00423230, av1_g_00423230) == 1;
        switch_5ce = av1_fn_0030ba50(SETTINGS, av1_g_00423240, av1_g_00423240);
        if (switch_5ce == 1 || switch_5ce == NO_INTEGER) {
            self->flag_5ce = 1;
        } else {
            self->flag_5ce = 0;
        }
        self->flag_5d0 = av1_fn_0030ba50(SETTINGS, av1_g_00423250, av1_g_00423250) == 1;
        self->flag_5d2 = av1_fn_0030ba50(SETTINGS, av1_g_003f3ad8, av1_g_003f3ad8) == 1;
        self->flag_5d1 = av1_fn_0030ba50(SETTINGS, av1_g_00423260, av1_g_00423260) == 1;
        if (self->flag_5d1) {
            self->amount = av1_fn_0030ba50(SETTINGS, av1_g_00423270, av1_g_00423270);
            if (self->amount < 1 || self->amount > 10) self->amount = 1;
            if (self->flag_5d2) self->wanted = self->amount;
        }
        self->flag_5d4 = av1_fn_0030ba50(SETTINGS, av1_g_00423280, av1_g_00423280) == 1;
        switch_5d3 = av1_fn_0030ba50(SETTINGS, av1_g_00423290, av1_g_00423290);
        if (switch_5d3 == 1 || switch_5d3 == NO_INTEGER) {
            self->flag_5d3 = 1;
        } else {
            self->flag_5d3 = 0;
        }
        self->flag_5cc = av1_fn_0030ba50(SETTINGS, av1_g_004232a0, av1_g_004232a0) == 1;
        if (self->flag_5cc) {
            self->flag_5d1 = 1;
            self->wanted = av1_fn_0030ba50(SETTINGS, av1_g_003f3af0, av1_g_003f3af0);
        } else if (!self->flag_5d2) {
            self->wanted = 1;
        }
        self->scale = av1_fn_0030ba78(SETTINGS, av1_g_004232a8, av1_g_004232a8);
        if (self->scale < 0.1f || self->scale > 10.0f) self->scale = 1.0f;
        self->has_kind = av1_fn_0030ba50(SETTINGS, av1_g_004232b8, av1_g_004232b8) == 1;
        if (self->has_kind) {
            s32 kind_name = av1_fn_0030baa0(SETTINGS, av1_g_004232c0, av1_g_004232c0);
            s32 i = 0;
            while ((u32)KIND_NUMBER(i) != 0xffffffffU && av1_fn_00385298(av1_g_003e2620[i], kind_name) != 0) i++;
            self->kind = KIND_NUMBER(i);
            if (self->kind == -1) self->has_kind = 0;
        }
        self->flag_5fc = av1_fn_0030ba50(SETTINGS, av1_g_004232d0, av1_g_004232d0) == 1;
        if (self->flag_5fc) {
            self->number_600 = av1_fn_0030ba78(SETTINGS, av1_g_004232d8, av1_g_004232e8);
            name_59a = av1_fn_0030baa0(SETTINGS, av1_g_004232f8, av1_g_004232f8);
            name_568 = av1_fn_0030baa0(SETTINGS, av1_g_003f3b08, av1_g_003f3b08);
            self->unk_604 = 0;
            self->flag_5fd = 0;
            self->unk_608 = 0;
        }
    }
    av1_fn_00380e38(self->place_name, 0, NAME_SIZE);
    av1_fn_00380e38(self->name_4d2, 0, NAME_SIZE);
    av1_fn_00380e38(self->name_504, 0, NAME_SIZE);
    av1_fn_00380e38(self->name_536, 0, NAME_SIZE);
    av1_fn_00380e38(self->name_568, 0, NAME_SIZE);
    av1_fn_00380e38(self->name_59a, 0, NAME_SIZE);
    if (place_name != 0) av1_fn_0038131c(self->place_name, place_name);
    if (name_536 != 0) av1_fn_0038131c(self->name_536, name_536);
    if (name_4d2 != 0) av1_fn_0038131c(self->name_4d2, name_4d2);
    if (name_504 != 0) av1_fn_0038131c(self->name_504, name_504);
    if (name_59a != 0) av1_fn_0038131c(self->name_59a, name_59a);
    if (name_568 != 0) av1_fn_0038131c(self->name_568, name_568);
    done = 0;
    do {
        Frame *frame = next_frame(text, self->place_name, &number);
        if (frame == 0) frame = next_frame(text, self->place_name, &number);
        if (frame == 0) {
            done = 1;
        } else {
            Place *place = av1_fn_0021ca78(sizeof(Place), 16, 0);
            if (place != 0) {
                place->frame = PS2_ADDR(frame);
                place->next = self->places;
                place->unk_04 = 0;
                self->places = PS2_ADDR(place);
                place->position = matrix_position(&frame->world);
                frame->flags |= 1;
            }
        }
    } while (!done);
    if (!self->flag_5d1) {
        if (!self->flag_5d2) {
            if (!self->flag_5d3) self->flags.bits |= 0x400;
        }
    }
    return 1;
}
