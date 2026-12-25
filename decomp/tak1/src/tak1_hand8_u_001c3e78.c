#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_002880b0(const char *name, s32 pos, s32 a2, s32 a3);
extern void av1_fn_002a2f48(const char *name, s32 pos, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8,
                            f32 delay, f32 volume, f32 pitch, f32 scale);
extern void av1_fn_001c4750(s32 self, s32 state, s32 a2, s32 a3);
extern void av1_fn_0011dc30(s32 obj, s32 model, s32 anim, s32 blend, s32 a4);
extern void av1_fn_0011de58(s32 obj, s32 model);
extern void av1_fn_0011de50(s32 obj, s32 model);
extern void av1_fn_001c39d0(s32 self, s32 next);
extern void av1_fn_001c3ad8(s32 self, s32 next);
extern void av1_fn_0011da18(void);
extern ps2_u128 av1_fn_002dd198(s32 obj, s32 bone);
extern s32 av1_fn_002a8610(const char *name, s32 pos, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8);
extern void av1_fn_001c4290(s32 self);
extern void av1_fn_002aa0b8(s32 effect);
extern u8 av1_g_0043f9a0[];
extern u8 av1_g_0040ab30[];
extern const char av1_g_00424688[]; /* "tak_to_gremlin" */
extern const char av1_g_00424698[]; /* "2TAK_CHANGE" */
extern const char av1_g_00425f00[]; /* "rattle_glitz" */
extern const char av1_g_00425f10[]; /* "SuperRattle" */
extern const char av1_g_00420ac0[]; /* "Sphere" */

#define S32AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define F32AT(p, o) (*(f32 *)PS2_PTR((p) + (o)))
#define U16AT(p, o) (*(u16 *)PS2_PTR((p) + (o)))
#define S16AT(p, o) (*(s16 *)PS2_PTR((p) + (o)))
#define U8AT(p, o) (*(u8 *)PS2_PTR((p) + (o)))
#define QAT(p, o) (*(ps2_u128 *)PS2_PTR((p) + (o)))

#define OBJ(self) S32AT(self, 0x380)
#define STATE(self) S32AT(self, 4)

/* Animation chosen for each state: 12 bytes per state, the first word is the blend source. */
typedef struct {
    s32 anim;
    s32 pad[2];
} StateAnim;

typedef struct {
    s32 clip;
    s32 pad[51];
} StateClip;

/* A header word, then one 0xd0-byte record per state. */
typedef struct {
    s32 header;
    StateClip states[1];
} StateClipTable;

#define STATE_INFO_SIZE 0xd0

static __inline__ f32 frame_time(void) {
    u8 *clock = av1_g_0043f9a0;
    return *(f32 *)(clock + 0x1c);
}

/* Moves a timer towards zero without passing it. */
static __inline__ void step_to_zero(f32 *timer, f32 dt) {
    if (*timer > 0.0f) {
        *timer -= dt;
        if (*timer < 0.0f) {
            *timer = 0.0f;
        }
    } else if (*timer < 0.0f) {
        *timer += dt;
        if (*timer > 0.0f) {
            *timer = 0.0f;
        }
    }
}

/* State flag words are tested as 64-bit values. */
static __inline__ u64 has_flag(u64 flags, s32 bit) {
    return (flags >> bit) & 1;
}

static __inline__ s32 is_real_state(s32 state) {
    return (u32)(state + 1) >= 2;
}

/* Raises a point by a small height. */
static __inline__ void raise_point(ps2_u128 *point, f32 height) {
    ps2_u128 pos, lift;
    pos = *point;
    PS2_VU0J_QMTC2(lift, height);
    PS2_VU0J_VBC(add, y, x, lift, lift, pos);
    PS2_VU0J_VBCK_VF0(add, x, y, pos, lift);
    *point = pos;
}

/* Per-frame update of the shape-change controller: timers, transform sound, state animation, queued changes, effects. */
void func_001C3E78(s32 self) {
    f32 dt = frame_time();
    StateAnim *anims;

    if (F32AT(self, 0x10) > 0.0f) {
        F32AT(self, 0x10) -= dt;
        if (F32AT(self, 0x10) < 0.0f) {
            F32AT(self, 0x10) = 0.0f;
            STATE(self) = 0;
        }
    }

    if (F32AT(self, 0x14) > 0.0f && S32AT(OBJ(self), 0x32c) != 1 &&
        S16AT(S32AT(S32AT(OBJ(self), 0xa4), 0xf0), 0xa) != 0x200) {
        step_to_zero(&F32AT(self, 0x14), frame_time());
        if (F32AT(self, 0x14) == 0.0f) {
            av1_fn_002880b0(av1_g_00424688, OBJ(self) + 0x40, 0, 0);
            av1_fn_002a2f48(av1_g_00424698, OBJ(self) + 0x40, 0, 0, 0, 0, 0, -1, 0, 0.0f, 1.0f, 1.0f, 1.0f);
            av1_fn_001c4750(self, S32AT(self, 0x320), 0, 1);
        }
    }

    anims = (StateAnim *)PS2_PTR(self + 0x18);
    if (STATE(self) != S32AT(self, 8) || anims[STATE(self)].anim != S32AT(self, 0xc)) {
        s32 state = STATE(self);
        s32 model = S32AT(OBJ(self), 0x417c);
        StateClipTable *table = (StateClipTable *)av1_g_0040ab30;
        StateClip *clips = table->states;
        StateClip *clip = &clips[state];
        s32 blend = has_flag((u64)(s64)S32AT(state * STATE_INFO_SIZE + S32AT(self, 0x30c), 0), 5) ? anims[state].anim : 0;
        av1_fn_0011dc30(OBJ(self), model, clip->clip, blend, 0);
        S32AT(self, 8) = STATE(self);
        S32AT(self, 0xc) = anims[STATE(self)].anim;
    }

    if (U8AT(self, 0)) {
        av1_fn_0011de58(OBJ(self), S32AT(OBJ(self), 0x417c));
    } else {
        av1_fn_0011de50(OBJ(self), S32AT(OBJ(self), 0x417c));
    }

    if (S32AT(self, 0x33c) != S32AT(self, 0x334)) {
        F32AT(self, 0x344) -= dt;
        if (F32AT(self, 0x344) < 0.0f) {
            av1_fn_001c39d0(self, S32AT(self, 0x334));
        }
    }
    if (S32AT(self, 0x338) != S32AT(self, 0x330)) {
        F32AT(self, 0x340) -= dt;
        if (F32AT(self, 0x340) < 0.0f) {
            av1_fn_001c3ad8(self, S32AT(self, 0x330));
        }
    }
    av1_fn_0011da18();

    if (S32AT(self, 0x318) == 2 && is_real_state(S32AT(self, 0x30)) &&
        !(U16AT(S32AT(OBJ(self), 0xa4), 2) & 1)) {
        const char *effect = av1_g_00425f00;
        if (U8AT(OBJ(self), 0x445c)) {
            effect = av1_g_00425f10;
        }
        QAT(self, 0x350) = av1_fn_002dd198(OBJ(self), U8AT(OBJ(self), 0x42b4));
        if (S32AT(self, 0x34c) == 0) {
            S32AT(self, 0x34c) = av1_fn_002a8610(effect, self + 0x350, 0, 0, 0, 0, 0, 0, -1);
        }
    } else {
        av1_fn_001c4290(self);
    }

    if (S32AT(self, 0x318) == 0x1c && !(U16AT(S32AT(OBJ(self), 0xa4), 2) & 1)) {
        const char *effect = av1_g_00420ac0;
        QAT(self, 0x370) = av1_fn_002dd198(OBJ(self), U8AT(OBJ(self), 0x42ba));
        raise_point(&QAT(self, 0x370), 0.1f);
        if (S32AT(self, 0x360) == 0) {
            S32AT(self, 0x360) = av1_fn_002a8610(effect, self + 0x370, 0, 0, 0, 0, 0, 0, -1);
        }
    } else if (S32AT(self, 0x360) != 0) {
        av1_fn_002aa0b8(S32AT(self, 0x360));
        S32AT(self, 0x360) = 0;
    }
}
