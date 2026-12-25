#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0010b390(void *self, s32 token, s32 low, s32 high);
extern s32 av1_fn_00385298(const void *a, const void *b);
extern s32 av1_fn_0021ca78(s32 size, s32 align, s32 a2);
extern s32 av1_fn_00108780(void *self);
extern s32 av1_fn_00108880(void *self);
extern s32 av1_fn_00108970(void *self);
extern s32 av1_fn_00108a18(void *self);
extern s32 av1_fn_00108af8(void *self);
extern s32 av1_fn_00108b18(void *self);
extern s32 av1_fn_00108bd0(void *self);
extern s32 av1_fn_00108d00(void *self);
extern s32 av1_fn_00108d58(void *self);
extern s32 av1_fn_00108e50(void *self);
extern s32 av1_fn_00108e70(void *self);
extern s32 av1_g_00409390[][2]; /* name and number of every kind of animator */
extern s32 av1_gp_00420afc;     /* how many kinds there are */

/* Plays a list of timed events on an actor. */
typedef struct {
    s32 word_00;
    s32 word_04, word_08, word_0c, word_10, word_14;
    s32 kind;
    s32 kind_name;
    s32 word_20, word_24;
    u8 pad_028[0x14];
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
    s32 tracks;
    s32 track_limit;
    s32 track_count;
} Animator;

static __inline__ ps2_u128 vec_zero(void) { ps2_u128 q; PS2_MMI_ZERO_NV(q); return q; }
static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 q;
    PS2_MMI_PEXTLW_NV(q, z, x);
    PS2_MMI_PEXTLW_NV(q, y, q);
    return q;
}

static __inline__ void set_kind(Animator *self, s32 kind, s32 name) {
    self->kind_name = name;
    self->kind = kind;
}

/* Reads an animator's header, makes room for its tracks and starts it by its kind; false on bad data. */
s32 func_00108528(Animator *self, s32 a1, s32 a2, s32 a3, s32 a4) {
    s32 i;
    self->word_20 = a1;
    self->word_24 = a2;
    self->word_04 = a3;
    self->word_08 = a4;
    self->position = vec_zero();
    self->rotation = vec_zero();
    self->scale = vec_make(1.0f, 1.0f, 1.0f);
    if (!av1_fn_0010b390(self, 0, -1, -1)) return 0;
    for (i = 0; i < av1_gp_00420afc; i++) {
        if (av1_fn_00385298(PS2_PTR(av1_g_00409390[i][0]), self->effect_name) == 0) break;
    }
    if (i == av1_gp_00420afc) return 0;
    set_kind(self, av1_g_00409390[i][1], av1_g_00409390[i][0]);
    if (self->kind != 1) {
        if (!av1_fn_0010b390(self, 19, -1, -1)) return 0;
        self->word_0c = self->option;
        if (!av1_fn_0010b390(self, 20, -1, -1)) return 0;
        self->word_10 = self->option;
        if (!av1_fn_0010b390(self, 21, -1, -1)) return 0;
        self->track_limit = self->option;
        if (self->track_limit > 0 && self->tracks == 0) self->tracks = av1_fn_0021ca78(self->track_limit * 0x3c, 16, 0);
        self->track_count = 0;
        switch (self->kind) {
        case 2:
            if (!av1_fn_00108780(self)) return 0;
            break;
        case 3:
            if (!av1_fn_00108880(self)) return 0;
            break;
        case 4:
            if (!av1_fn_00108970(self)) return 0;
            break;
        case 5:
            if (!av1_fn_00108a18(self)) return 0;
            break;
        case 6:
            if (!av1_fn_00108af8(self)) return 0;
            break;
        case 7:
            if (!av1_fn_00108b18(self)) return 0;
            break;
        case 8:
            if (!av1_fn_00108bd0(self)) return 0;
            break;
        case 9:
            if (!av1_fn_00108d00(self)) return 0;
            break;
        case 10:
            if (!av1_fn_00108d58(self)) return 0;
            break;
        case 12:
            if (!av1_fn_00108e50(self)) return 0;
            break;
        case 11:
            if (!av1_fn_00108e70(self)) return 0;
            break;
        default: return 0;
        }
    }
    return 1;
}
