#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 adjust; s16 index; s32 call; } Method_1b5758;
typedef struct { s32 words[2]; } MethodPointer_1b5758;
/* A set of flags takes eight bytes; only the first word is used here. */
typedef struct { u32 bits; u32 more; } Flags_1b5758;

typedef struct {
    u8 pad00[0xc];
    s32 current;     /* 0x0c */
    u8 pad10[0x68];
    s32 currentInfo; /* 0x78 */
} Loader_1b5758;

/* Calls a member function of another object. */
typedef struct {
    s32 pad00;
    s32 vtable;              /* 0x04 */
    s32 object;              /* 0x08 */
    MethodPointer_1b5758 method; /* 0x0c */
} Callback_1b5758;

typedef struct { f32 m[9]; } Rotation_1b5758;
typedef struct { u8 pad00[0x20]; s32 rotation; s32 state; } Body_1b5758;
typedef struct { u8 pad00[0x24]; f32 step; } Clock_1b5758;

typedef struct {
    u8 pad00[4];
    f32 fade;  /* 0x04 */
    f32 size;  /* 0x08 */
    u8 pad0c[0x1c];
    s16 count; /* 0x28 */
    u8 pad2a[2];
    s32 on;    /* 0x2c */
} Footprints_1b5758;

/* Room for a name, copied a word at a time. */
typedef struct { s32 letters0; u16 letters4; u8 letter6; } Name_1b5758;

typedef struct {
    u8 pad00[0x90];
    s32 shadow;    /* 0x090 */
    u8 pad94[6];
    s16 layer;     /* 0x09a */
    u8 pad9c[8];
    f32 opacity;   /* 0x0a4 */
    u8 pada8[0x28];
    Name_1b5758 name;    /* 0x0d0 */
    u8 padd8[0x28];
    s32 owner;     /* 0x100 */
} Model_1b5758;

/* What the player owns and which of the two characters is active. */
typedef struct {
    u8 pad000[0xd8];
    s32 hasAmulet;  /* 0x0d8 */
    u8 pad0dc[0x1e8];
    s32 isGrown;    /* 0x2c4 */
    u8 pad2c8[0x50];
    s32 state;      /* 0x318 */
    u8 pad31c[4];
    s32 nextState;  /* 0x320 */
} Progress_1b5758;

typedef struct {
    u8 pad0000[0x10];
    u32 flags;            /* 0x0010 */
    s32 kind;             /* 0x0014 */
    u8 pad0018[0x10];
    s32 field28;          /* 0x0028 */
    u8 pad002c[4];
    s32 vtable;           /* 0x0030 */
    u8 pad0034[0xc];
    ps2_u128 position;    /* 0x0040 */
    Rotation_1b5758 rotation; /* 0x0050 */
    u8 pad0074[0xc];
    ps2_u128 velocity;    /* 0x0080 */
    ps2_u128 push;        /* 0x0090 */
    u8 pad00a0[4];
    s32 model;            /* 0x00a4 */
    u8 pad00a8[0x64];
    f32 blendTime;        /* 0x010c */
    u8 pad0110[0x20];
    s32 emitter;          /* 0x0130 */
    u8 pad0134[0x2c];
    u32 options;          /* 0x0160 */
    u8 pad0164[0x2c];
    Body_1b5758 body;         /* 0x0190 */
    u8 pad01b8[0x48];
    u8 sound[0x1c];       /* 0x0200 */
    f32 soundShape[2];    /* 0x021c */
    u8 soundLevel;        /* 0x0224 */
    u8 pad0225[3];
    f32 soundLow;         /* 0x0228 */
    f32 soundHigh;        /* 0x022c */
    u8 pad0230[0x10];
    ps2_u128 lean;        /* 0x0240 */
    f32 leanTime;         /* 0x0250 */
    f32 leanAngle;        /* 0x0254 */
    u8 pad0258[0x2c];
    s32 footprints;       /* 0x0284 */
    s32 leftFoot;         /* 0x0288 */
    s32 rightFoot;        /* 0x028c */
    u8 pad0290[0xc];
    f32 scale;            /* 0x029c */
    s32 field2a0;         /* 0x02a0 */
    s32 field2a4;         /* 0x02a4 */
    u8 states[0x84];      /* 0x02a8 */
    s32 stateCount;       /* 0x032c */
    s32 field330;         /* 0x0330 */
    u8 pad0334[0x1c];
    u8 stateData[0x20];   /* 0x0350 */
    ps2_u128 spine;       /* 0x0370 */
    u8 active;            /* 0x0380 */
    u8 pad0381[3];
    s32 field384;         /* 0x0384 */
    u8 pad0388[0x94];
    s32 callback;         /* 0x041c */
    u8 pad0420[0xc];
    s32 parts[10];        /* 0x042c */
    u8 pad0454[0x39d0];
    Callback_1b5758 onChange; /* 0x3e24 */
    u8 pad3e38[4];
    s32 field3e3c;        /* 0x3e3c */
    u8 pad3e40[4];
    s32 field3e44;        /* 0x3e44 */
    s32 progress;         /* 0x3e48 */
    u8 pad3e4c[4];
    u8 controls[0x280];   /* 0x3e50 */
    u8 camera[0xac];      /* 0x40d0 */
    s32 field417c;        /* 0x417c */
    u8 pad4180[0x40];
    s32 rattleTrail;      /* 0x41c0 */
    s32 clubTrail;        /* 0x41c4 */
    s32 blowgunTrail;     /* 0x41c8 */
    s32 leftHotFoot;      /* 0x41cc */
    s32 rightHotFoot;     /* 0x41d0 */
    u8 pad41d4[0xdf];
    u8 blowgunBone;       /* 0x42b3 */
    u8 rattleBone;        /* 0x42b4 */
    u8 clubBone;          /* 0x42b5 */
    u8 snowboardBone;     /* 0x42b6 */
    u8 spineBone;         /* 0x42b7 */
    u8 bigFeatherBone;    /* 0x42b8 */
    u8 headBone;          /* 0x42b9 */
    u8 rightHandBone;     /* 0x42ba */
    u8 leftFootBone;      /* 0x42bb */
    u8 rightFootBone;     /* 0x42bc */
    u8 amuletBone;        /* 0x42bd */
    u8 pad42be[2];
    f32 rattleScale;      /* 0x42c0 */
    f32 rattleGoal;       /* 0x42c4 */
    s32 field42c8;        /* 0x42c8 */
    s32 spray;            /* 0x42cc */
    s32 turboTrail;       /* 0x42d0 */
    u8 pad42d4[0xc];
    ps2_u128 boardUp;     /* 0x42e0 */
    u8 pad42f0[0x10];
    ps2_u128 boardSide;   /* 0x4300 */
    s32 sandTrack;        /* 0x4310 */
    u8 pad4314[0x18];
    s32 field432c;        /* 0x432c */
} Avatar_1b5758;

enum { LEVEL_SNOWBOARD_1b5758 = 0xd, LEVEL_SANDBOARD_1b5758 = 0x11, STATE_CUTSCENE_1b5758 = 0x10, NO_BONE_1b5758 = 0xff };

extern const char av1_g_003f1e98[];
extern const char av1_g_003f1eb0[];
extern const char av1_g_003fb8b8[];
extern const char av1_g_003fb8d0[];
extern const char av1_g_003fb8e8[];
extern const char av1_g_003fb900[];
extern const char av1_g_003fb918[];
extern const char av1_g_003fb930[];
extern const char av1_g_003fb950[];
extern const char av1_g_003fb968[];
extern const char av1_g_003fb980[];
extern const char av1_g_003fb998[];
extern const char av1_g_003fb9b0[];
extern const char av1_g_003fb9c8[];
extern const char av1_g_003fb9e0[];
extern const char av1_g_003fb9f8[];
extern const char av1_g_003fba10[];
extern const char av1_g_003fba28[];
extern const char av1_g_003fba40[];
extern const char av1_g_003fba58[];
extern const char av1_g_003fba70[];
extern const char av1_g_00420af0[];
extern const char av1_g_00420c28[];
extern const char av1_g_00421ac0[];
extern const char av1_g_00421d50[];
extern const char av1_g_00421d58[];
extern const char av1_g_00422f40[];
extern const char av1_g_00423d68[];
extern const char av1_g_00424870[];
extern const char av1_g_00425830[];
extern const char av1_g_00425838[];
extern const char av1_g_00425848[];
extern const char av1_g_00425858[];
extern const char av1_g_00425868[];
extern const char av1_g_00425878[];
extern const char av1_g_00425888[];
extern const char av1_g_00425898[];
extern const char av1_g_004258a8[];
extern const char av1_g_004258b8[];
extern const char av1_g_004258d0[];
extern const char av1_g_004258e0[];
extern const char av1_g_004258f0[];
extern const char av1_g_004258f8[];
extern const char av1_g_00425908[];
extern const char av1_g_00425918[];
extern const char av1_g_00425928[];
extern const char av1_g_00425930[];
extern const char av1_g_00425938[];
extern const char av1_g_00425948[];
extern const char av1_g_00425958[];
extern const char av1_g_00425968[];
extern u8 av1_g_0020e548[];
extern u8 av1_g_0020e568[];
extern u8 av1_g_0020e588[];
extern u8 av1_g_0020e5a8[];
extern u8 av1_g_0020e5c8[];
extern u8 av1_g_0020e5e8[];
extern u8 av1_g_0020e608[];
extern u8 av1_g_0020e628[];
extern u8 av1_g_0020e648[];
extern u8 av1_g_0020e668[];
extern u8 av1_g_0020e688[];
extern u8 av1_g_0020e6a8[];
extern u8 av1_g_0020e6c8[];
extern u8 av1_g_0020e6e8[];
extern u8 av1_g_0020e708[];
extern u8 av1_g_0020e728[];
extern u8 av1_g_0020e748[];
extern u8 av1_g_0020e768[];
extern u8 av1_g_0020e788[];
extern u8 av1_g_0020e7a8[];
extern u8 av1_g_0020e7c8[];
extern u8 av1_g_0020e7e8[];
extern u8 av1_g_0020e808[];
extern u8 av1_g_0020e828[];
extern u8 av1_g_0020e848[];
extern u8 av1_g_0020e868[];
extern s32 av1_g_00425828[];
extern u8 av1_g_004258c8[];
extern u8 av1_g_004338c0[];
extern u8 av1_g_0043f9a0[];
extern u8 av1_g_004442a8[];
extern u8 av1_g_00444350[];
extern s32 av1_g_00429034;
extern s32 av1_g_004290bc;
extern u8 av1_g_0042c698[8];
extern s32 av1_g_0042c6a0;
extern u8 av1_g_0042c6a8[8];
extern u8 av1_g_0042c6b0[8];
extern s32 av1_g_0042c6c8;
extern s32 av1_g_0042cca4;
extern s32 av1_gp_00421f38;

extern s32 av1_fn_00136bf0(void);
extern void av1_fn_001b94f0(void *self);
extern void av1_fn_001b97d0(void *self);
extern s32 av1_fn_001be110(void *self, void *handler, const char *name, void *owner, s32 a4);
extern void av1_fn_001be208(void *self, const char *name, f32 value, s32 a2);
extern void av1_fn_001beb80(void *self, f32 scale);
extern void av1_fn_001c2d68(void *camera);
extern void av1_fn_001c35c0(s32 progress);
extern void av1_fn_001c5888(void *states, const char *name, s32 a2, void *owner);
extern void av1_fn_001c5cc0(void *states);
extern void av1_fn_001c64a0(void *controls, s32 a1);
extern s32 av1_fn_0026aa18(s32 manager, void *path, const char *name);
extern s32 av1_fn_0026ab68(s32 manager, s32 a1, s32 a2);
extern s32 av1_fn_002741c8(s32 library, const char *name);
extern s32 av1_fn_00274290(s32 library, s32 index);
extern void av1_fn_0027b240(s32 mixer, void *shape);
extern void av1_fn_0028ea10(s32 a0);
extern s32 av1_fn_0029c5e0(const char *name, void *owner, s32 bone, f32 delay);
extern void av1_fn_0029d018(s32 effect, s32 on);
extern s32 av1_fn_002a0288(void);
extern s32 av1_fn_002a8610(const char *name, void *position, void *velocity, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8);
extern s32 av1_fn_002b4848(const char *name, void *owner, s32 bone, f32 a, f32 b, f32 c);
extern void av1_fn_002c3768(void *list, void *item, s32 a2);
extern s32 av1_fn_002c43c0(void *path, const char *text);
extern s32 av1_fn_002dcb08(void *self, const char *model, const char *animations, s32 a3, const char *variant, s32 a5);
extern s32 av1_fn_002dcd88(void *self, const char *bone, void *index);
extern s32 av1_fn_002dcdb8(void *self, s32 bone);
extern ps2_u128 av1_fn_002dce70(void *self, s32 bone);
extern void av1_fn_002dd0b8(void *self, s32 bone, s32 visible);
extern void av1_fn_002dd3f0(void *self, s32 a1);
extern s32 av1_fn_002ee298(void *self, void *info);
extern void av1_fn_00380ef8(char *to, const char *from);
extern void av1_fn_0038131c(char *to, const char *from);
extern s32 av1_fn_00385298(const char *a, const char *b);

#define S32_AT_1b5758(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define FLAGS_1b5758(g) ((const Flags_1b5758 *)(g))
#define ADD_COMMAND_1b5758(self, handler, name) av1_fn_001be110(self, handler, name, self, 0)

/* The flags that are in either set. */
static __inline__ void flags_join_1b5758(Flags_1b5758 *out, const Flags_1b5758 *a, const Flags_1b5758 *b) { out->bits = a->bits | b->bits; }

/* Copies a name of six letters. */
static __inline__ void model_set_name_1b5758(Model_1b5758 *model, const Name_1b5758 *from) {
    model->name.letters0 = from->letters0;
    model->name.letters4 = from->letters4;
    model->name.letter6 = from->letter6;
}

static __inline__ void footprints_shape_1b5758(Footprints_1b5758 *f, f32 size, f32 fade) {
    f->size = size;
    f->fade = fade;
}

static __inline__ void callback_set_1b5758(Callback_1b5758 *callback, void *object, MethodPointer_1b5758 method) {
    callback->object = PS2_ADDR(object);
    callback->method = method;
}

static __inline__ void body_set_1b5758(Body_1b5758 *body, Rotation_1b5758 *rotation, void *state) {
    body->rotation = PS2_ADDR(rotation);
    body->state = PS2_ADDR(state);
}

static __inline__ f32 clock_step_1b5758(const Clock_1b5758 *clock) { return clock->step; }

static __inline__ void loader_forget_1b5758(const Loader_1b5758 *loader, s32 info) {
    if (info == loader->currentInfo) av1_fn_0028ea10(loader->current);
}

static __inline__ ps2_u128 zero_1b5758(void) { ps2_u128 v; PS2_MMI_ZERO_NV(v); return v; }

static __inline__ ps2_u128 vec_1b5758(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

static __inline__ void rotation_reset_1b5758(Rotation_1b5758 *r) {
    r->m[0] = 1.0f;
    r->m[1] = 0.0f;
    r->m[2] = 0.0f;
    r->m[3] = 0.0f;
    r->m[4] = 1.0f;
    r->m[5] = 0.0f;
    r->m[6] = 0.0f;
    r->m[7] = 0.0f;
    r->m[8] = 1.0f;
}

/* Kind of level being played. */
static __inline__ s32 level_kind_1b5758(s32 game) { return S32_AT_1b5758(S32_AT_1b5758(game, 0x21c), 4); }

/* Whether something was found or made. */
static __inline__ u8 is_set_1b5758(s32 value) { return value != 0; }

/* Looks a bone up by name and shows or hides what hangs on it. */
static __inline__ void find_bone_1b5758(Avatar_1b5758 *self, const char *name, u8 *bone, s32 visible) {
    if (is_set_1b5758(av1_fn_002dcd88(self, name, bone))) av1_fn_002dd0b8(self, *bone, visible);
}

static __inline__ s32 same_state_1b5758(s32 a, s32 b) { return a == b; }

static __inline__ s32 wears_amulet_1b5758(const Progress_1b5758 *p) {
    return same_state_1b5758(p->state, STATE_CUTSCENE_1b5758) || same_state_1b5758(p->nextState, STATE_CUTSCENE_1b5758) || p->hasAmulet != 0;
}

/* Keeps the folder that a search path starts with. */
static __inline__ void path_get_1b5758(char *out, const void *path) { av1_fn_0038131c(out, (const char *)PS2_PTR(*(const s32 *)path)); }

/* Sets up the player's character: script commands, states, bones, trails and effects. */
s32 func_001B5758(Avatar_1b5758 *self, const char *name, s32 a2, s32 *info, s32 solid, s32 a5, s32 a6, s32 a7, s32 a8) {
    s32 result;

    loader_forget_1b5758((const Loader_1b5758 *)av1_g_004338c0, info[0]);
    result = av1_fn_002ee298(self, info);
    model_set_name_1b5758((Model_1b5758 *)PS2_PTR(self->model), (const Name_1b5758 *)av1_g_00425828);
    {
        Flags_1b5758 added, some, all;
        flags_join_1b5758(&some, FLAGS_1b5758(av1_g_0042c698), FLAGS_1b5758(av1_g_0042c6b0));
        flags_join_1b5758(&all, &some, FLAGS_1b5758(av1_g_0042c6a8));
        added.bits = all.bits;
        self->flags |= added.bits;
    }
    if (solid) self->flags |= av1_g_0042c6a0;
    {
        char variant[0x100];
        char path[0x80];
        s32 event;
        s32 kind, track, i;
        u8 wears_amulet;

        self->kind = av1_g_0042c6c8;
        self->field330 = a5;
        self->field417c = a6;
        self->field3e44 = 0;
        self->field3e3c = a8;
        /* Dave has a second set of animations. */
        if (av1_fn_00385298(name, av1_g_00421ac0) == 0) {
            av1_fn_0038131c(variant, name);
            av1_fn_00380ef8(variant, av1_g_00425830);
        } else {
            variant[0] = 0;
        }
        ((Model_1b5758 *)PS2_PTR(self->model))->owner = PS2_ADDR(self);

        ADD_COMMAND_1b5758(self, av1_g_0020e548, av1_g_003fb8b8); /* SetAnimationRate */
        ADD_COMMAND_1b5758(self, av1_g_0020e588, av1_g_00425838); /* ShowBlowgun */
        ADD_COMMAND_1b5758(self, av1_g_0020e5c8, av1_g_00425848); /* ShowRattle */
        ADD_COMMAND_1b5758(self, av1_g_0020e5a8, av1_g_00425858); /* ShowSnowboard */
        ADD_COMMAND_1b5758(self, av1_g_0020e5e8, av1_g_003fb8d0); /* CheckPoleVaultVisStatus */
        ADD_COMMAND_1b5758(self, av1_g_0020e688, av1_g_00425868); /* OffsetActor */
        ADD_COMMAND_1b5758(self, av1_g_0020e6a8, av1_g_00425878); /* SetCamTarget */
        ADD_COMMAND_1b5758(self, av1_g_0020e6c8, av1_g_003fb8e8); /* AvatarTriggerEvent */
        ADD_COMMAND_1b5758(self, av1_g_0020e6e8, av1_g_003fb900); /* ClearTripTriggerFlag */
        ADD_COMMAND_1b5758(self, av1_g_0020e708, av1_g_003fb918); /* TempAvatarPlaySfx */
        ADD_COMMAND_1b5758(self, av1_g_0020e728, av1_g_00425888); /* AvatarSay */
        ADD_COMMAND_1b5758(self, av1_g_0020e768, av1_g_003fb930); /* AvatarShowParticleEffect */
        ADD_COMMAND_1b5758(self, av1_g_0020e748, av1_g_003fb950); /* AvatarStopLoopSfx */
        ADD_COMMAND_1b5758(self, av1_g_0020e608, av1_g_003fb968); /* CheckRattleVisStatus */
        ADD_COMMAND_1b5758(self, av1_g_0020e628, av1_g_003fb980); /* CheckHasRattleUpgrade */
        ADD_COMMAND_1b5758(self, av1_g_0020e648, av1_g_003fb998); /* PlayIdleVoiceOver */
        ADD_COMMAND_1b5758(self, av1_g_0020e668, av1_g_003fb9b0); /* PlaySplatVoiceOver */
        ADD_COMMAND_1b5758(self, av1_g_0020e788, av1_g_003fb9c8); /* AvatarAdjustHealth */
        ADD_COMMAND_1b5758(self, av1_g_0020e7e8, av1_g_003fb9e0); /* AvatarCheckCamNoY */
        ADD_COMMAND_1b5758(self, av1_g_0020e808, av1_g_003fb9f8); /* AvatarRattleSwoosh */
        ADD_COMMAND_1b5758(self, av1_g_0020e828, av1_g_00425898); /* AvatarRattleSfx */
        ADD_COMMAND_1b5758(self, av1_g_0020e848, av1_g_003fba10); /* AvatarRattleScale */
        ADD_COMMAND_1b5758(self, av1_g_0020e868, av1_g_003fba28); /* AvatarBlowgunSwoosh */
        ADD_COMMAND_1b5758(self, av1_g_0020e7a8, av1_g_003fba40); /* AvatarOnHotSurface */
        ADD_COMMAND_1b5758(self, av1_g_0020e7c8, av1_g_003fba58); /* AvatarTlalocsPowerBlast */
        ADD_COMMAND_1b5758(self, av1_g_0020e568, av1_g_004258a8); /* DebugSignal */

        av1_fn_001c64a0(self->controls, a7);
        av1_fn_001c2d68(self->camera);
        self->lean = zero_1b5758();
        self->leanAngle = 0.0f;
        self->sandTrack = 0;
        self->field42c8 = 0;
        self->spray = 0;
        self->turboTrail = 0;
        kind = level_kind_1b5758(av1_gp_00421f38);
        if (kind == LEVEL_SNOWBOARD_1b5758 || kind == LEVEL_SANDBOARD_1b5758) {
            self->boardUp = vec_1b5758(0.0f, 1.0f, 0.0f);
            self->boardSide = vec_1b5758(1.0f, 0.0f, 0.0f);
            self->spray = av1_fn_002a8610(av1_g_003fba70, &self->position, &self->velocity, 0, 0, 0, 0, 0, -1);
            self->turboTrail = av1_fn_002a8610(av1_g_004258b8, &self->position, &self->velocity, 0, 0, 0, 0, 0, -1);
        }
        track = 0;
        if (av1_g_004290bc != 0) {
            if (level_kind_1b5758(av1_fn_00136bf0()) == LEVEL_SNOWBOARD_1b5758) track = av1_fn_002741c8(av1_g_004290bc, av1_g_003f1e98);
            else track = av1_fn_002741c8(av1_g_004290bc, av1_g_003f1eb0);
        }
        kind = level_kind_1b5758(av1_fn_00136bf0());
        if ((kind == LEVEL_SNOWBOARD_1b5758 || kind == LEVEL_SANDBOARD_1b5758) && track >= 0) {
            self->sandTrack = av1_fn_00274290(av1_g_004290bc, track);
            if (is_set_1b5758(self->sandTrack)) *(f32 *)PS2_PTR(self->sandTrack + 0x34) = 0.125f;
        }

        {
            Callback_1b5758 *callback = &self->onChange;
            const Method_1b5758 *m;
            callback_set_1b5758(callback, self, *(const MethodPointer_1b5758 *)av1_g_004258c8);
            self->callback = PS2_ADDR(callback);
            event = 0;
            m = (const Method_1b5758 *)PS2_PTR(callback->vtable + 8);
            PS2_CALLFN(void, (s32, s32 *), m->call)(PS2_ADDR(callback) + m->adjust, &event);
        }
        self->stateCount = 10;
        av1_fn_001c5888(self->states, name, a2, self);
        av1_fn_002dcb08(self, name, name, 0xffff, variant, 0xffff);
        for (i = 0; i < 10; i++) {
            s32 part = self->parts[i];
            const Method_1b5758 *m = (const Method_1b5758 *)PS2_PTR(S32_AT_1b5758(part, 4) + 8);
            PS2_CALLFN(void, (s32), m->call)(part + m->adjust);
        }
        av1_fn_001c5cc0(self->states);
        av1_fn_001b94f0(self);
        self->position = zero_1b5758();
        rotation_reset_1b5758(&self->rotation);
        self->velocity = zero_1b5758();
        self->push = zero_1b5758();
        self->spine = zero_1b5758();
        self->field384 = 0;
        self->leanTime = 0.0f;
        self->field432c = 0;
        av1_fn_001be208(self, av1_g_004258d0, clock_step_1b5758((const Clock_1b5758 *)av1_g_0043f9a0), 0);
        self->active = 1;
        body_set_1b5758(&self->body, &self->rotation, self->stateData);
        av1_fn_001b97d0(self);
        {
            const Method_1b5758 *m = (const Method_1b5758 *)PS2_PTR(self->vtable + 0x90);
            PS2_CALLFN(void, (s32), m->call)(PS2_ADDR(self) + m->adjust);
        }
        self->field2a4 = 0;
        self->field2a0 = 0;
        if (((const Progress_1b5758 *)PS2_PTR(self->progress))->isGrown) self->scale = 2.0f;
        else self->scale = 1.0f;
        av1_fn_001beb80(self, self->scale);
        av1_fn_002dd3f0(self, 1);
        self->blendTime = 0.3f;
        self->emitter = av1_fn_002a0288();
        av1_fn_002c3768(av1_g_004442a8, self->sound, 0x10000);
        self->soundLevel = 10;
        self->soundShape[0] = 0.25f;
        self->soundShape[1] = 2.0f;
        self->soundHigh = 4.0f;
        self->soundLow = -0.75f;
        av1_fn_0027b240(av1_g_0042cca4, self->soundShape);

        find_bone_1b5758(self, av1_g_00420c28, &self->blowgunBone, 0);
        find_bone_1b5758(self, av1_g_00421d50, &self->rattleBone, 0);
        find_bone_1b5758(self, av1_g_00421d58, &self->clubBone, 0);
        find_bone_1b5758(self, av1_g_00424870, &self->snowboardBone, 0);
        find_bone_1b5758(self, av1_g_004258e0, &self->amuletBone, 0);
        av1_fn_002dcd88(self, av1_g_004258f0, &self->bigFeatherBone);
        self->rattleScale = 1.0f;
        self->rattleGoal = 1.0f;
        if (is_set_1b5758(av1_fn_002dcd88(self, av1_g_00423d68, &self->spineBone))) {
            self->spine = av1_fn_002dce70(self, self->spineBone);
        } else {
            self->spine = zero_1b5758();
            self->spineBone = NO_BONE_1b5758;
        }
        av1_fn_002dcd88(self, av1_g_00420af0, &self->headBone);
        av1_fn_002dcd88(self, av1_g_00422f40, &self->rightHandBone);
        av1_fn_002dcd88(self, av1_g_004258f8, &self->leftFootBone);
        av1_fn_002dcd88(self, av1_g_00425908, &self->rightFootBone);
        if (((Model_1b5758 *)PS2_PTR(self->model))->shadow != 0)
            *(s16 *)PS2_PTR(((Model_1b5758 *)PS2_PTR(self->model))->shadow + 0xa) = -1;

        /* The footprints are in another folder; the old one is put back afterwards. */
        path_get_1b5758(path, av1_g_00444350);
        av1_fn_002c43c0(av1_g_00444350, av1_g_00425918);
        self->leftFoot = av1_fn_0026aa18(av1_g_00429034, av1_g_00444350, av1_g_00425928);
        self->rightFoot = av1_fn_0026aa18(av1_g_00429034, av1_g_00444350, av1_g_00425930);
        self->footprints = av1_fn_0026ab68(av1_g_00429034, 0, 0);
        ((Footprints_1b5758 *)PS2_PTR(self->footprints))->count = 10;
        ((Footprints_1b5758 *)PS2_PTR(self->footprints))->on = 1;
        footprints_shape_1b5758((Footprints_1b5758 *)PS2_PTR(self->footprints), 5.0f, 1.0f);
        av1_fn_002c43c0(av1_g_00444350, path);

        self->rattleTrail = 0;
        if (self->rattleBone != NO_BONE_1b5758) self->rattleTrail = av1_fn_002b4848(av1_g_00425938, self, self->rattleBone, 0.0f, 1.0f, 12.0f);
        self->clubTrail = 0;
        if (self->clubBone != NO_BONE_1b5758) self->clubTrail = av1_fn_002b4848(av1_g_00425948, self, self->clubBone, 0.0f, 1.0f, 12.0f);
        self->blowgunTrail = 0;
        if (self->blowgunBone != NO_BONE_1b5758) self->blowgunTrail = av1_fn_002b4848(av1_g_00425958, self, self->blowgunBone, 0.0f, 3.0f, 12.0f);
        self->leftHotFoot = av1_fn_0029c5e0(av1_g_00425968, self, av1_fn_002dcdb8(self, self->leftFootBone), 0.0f);
        if (is_set_1b5758(self->leftHotFoot)) av1_fn_0029d018(self->leftHotFoot, 0);
        self->rightHotFoot = av1_fn_0029c5e0(av1_g_00425968, self, av1_fn_002dcdb8(self, self->rightFootBone), 0.0f);
        if (is_set_1b5758(self->rightHotFoot)) av1_fn_0029d018(self->rightHotFoot, 0);

        self->field28 = 0;
        ((Model_1b5758 *)PS2_PTR(self->model))->layer = 0xf;
        ((Model_1b5758 *)PS2_PTR(self->model))->opacity = 1.0f;
        av1_fn_001c35c0(self->progress);
        wears_amulet = wears_amulet_1b5758((const Progress_1b5758 *)PS2_PTR(self->progress));
        if (wears_amulet) find_bone_1b5758(self, av1_g_004258e0, &self->amuletBone, 1);
        self->options |= 0x20000000;
    }
    return result;
}
