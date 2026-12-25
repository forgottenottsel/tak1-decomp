#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z; } Vec3_193e08;

/* Every setting has the value read from the file followed by a second copy. */
typedef struct {
    u8 pad00[0xc];
    char name[0x10];                /* 0x0c */
    f32 iterationRate[2];           /* 0x1c */
    f32 globalDamping[2];           /* 0x24 */
    u8 freeSwinging[4];             /* 0x2c */
    f32 baseMass[2];                /* 0x30 */
    f32 tipMass[2];                 /* 0x38 */
    f32 baseNatFreq[2];             /* 0x40 */
    f32 tipNatFreq[2];              /* 0x48 */
    f32 baseDampFact[2];            /* 0x50 */
    f32 tipDampFact[2];             /* 0x58 */
    f32 baseDragCoeff[2];           /* 0x60 */
    f32 tipDragCoeff[2];            /* 0x68 */
    u8 boxActive[2];                /* 0x70 */
    u8 boxDisplay[2];               /* 0x72 */
    Vec3_193e08 boxLocation[2];     /* 0x74 */
    Vec3_193e08 boxRotation[2];     /* 0x8c */
    Vec3_193e08 boxExtent[2];       /* 0xa4 */
    f32 obbInflateTime[2];          /* 0xbc */
    f32 constraintScale[2];         /* 0xc4 */
    char touchedSound[0x10];        /* 0xcc */
} PlantSettings_193e08;

extern s32 av1_g_004283ac;
extern const char av1_g_00422380[];
extern const char av1_g_00424b60[];
extern const char av1_g_00424b70[];
extern const char av1_g_00424b80[];
extern const char av1_g_00424b90[];
extern const char av1_g_00424ba0[];
extern const char av1_g_00424ba8[];
extern const char av1_g_00424bb8[];
extern const char av1_g_00424bc8[];
extern const char av1_g_00424bd8[];
extern const char av1_g_00424be8[];
extern const char av1_g_00424bf8[];
extern const char av1_g_00424c08[];
extern const char av1_g_00424c18[];
extern const char av1_g_00424c28[];
extern const char av1_g_00424c38[];
extern const char av1_g_00424c48[];
extern const char av1_g_00424c58[];
extern const char av1_g_00424c68[];
extern const char av1_g_00424c78[];
extern void av1_fn_0022a950(s32 config, const char *section);
extern void av1_fn_0022ad28(s32 config, const char *section, const char *path);
extern void av1_fn_0022af58(s32 config, const char *section);
extern void av1_fn_0022b5c0(s32 config, const char *section, const char *key, void *out, f32 scale, s32 a, s32 b, s32 index, s32 c);
extern void av1_fn_0022ba38(s32 config, const char *section, const char *key, void *out, s32 a, s32 index, s32 b);
extern void av1_fn_0022bbe8(s32 config, const char *section, const char *key, void *out, s32 length, s32 a, s32 index, s32 b);
extern void av1_fn_0022bcd8(s32 config, const char *section, const char *key, void *out, s32 a, s32 b, s32 index, s32 c);
extern void av1_fn_00380ef8(void *dst, const void *src);
extern void av1_fn_0038131c(void *dst, const void *src);
extern void av1_fn_00381908(void *dst, const void *src, s32 length);

#define READ_FLOAT_193e08(key, field) av1_fn_0022b5c0(av1_g_004283ac, self->name, key, self->field, 1.0f, 0, 0, -1, 0)
#define READ_FLAG_193e08(key, field) av1_fn_0022ba38(av1_g_004283ac, self->name, key, self->field, 0, -1, 0)
#define READ_VEC3_193e08(key, field) av1_fn_0022bcd8(av1_g_004283ac, self->name, key, self->field, 0, 0, -1, 0)

static __inline__ void set_vec3_193e08(Vec3_193e08 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

/* Loads a plant's physics settings: fills in defaults, reads the named file (or the plant's own), keeps a second copy. */
void func_00193E08(PlantSettings_193e08 *self, const char *name, const char *path) {
    char file[128];

    av1_fn_0038131c(self->name, name);
    self->iterationRate[0] = 300.0f;
    self->globalDamping[0] = 1.0f;
    self->freeSwinging[0] = 0;
    self->baseMass[0] = 1.0f;
    self->tipMass[0] = 1.0f;
    self->baseNatFreq[0] = 10.0f;
    self->tipNatFreq[0] = 10.0f;
    self->baseDampFact[0] = 1.0f;
    self->tipDampFact[0] = 1.0f;
    self->baseDragCoeff[0] = 0.1f;
    self->tipDragCoeff[0] = 0.1f;
    self->boxActive[0] = 0;
    self->boxDisplay[0] = 0;
    set_vec3_193e08(&self->boxLocation[0], 0.0f, 0.0f, 0.0f);
    set_vec3_193e08(&self->boxRotation[0], 0.0f, 0.0f, 0.0f);
    set_vec3_193e08(&self->boxExtent[0], 0.5f, 0.5f, 0.5f);
    self->obbInflateTime[0] = 0.5f;
    self->constraintScale[0] = 1.0f;
    av1_fn_00381908(self->touchedSound, av1_g_00422380, 15);

    if (path != 0 && *path != 0) {
        av1_fn_0038131c(file, path);
        av1_fn_00380ef8(file, self->name);
    } else {
        av1_fn_0038131c(file, self->name);
    }

    av1_fn_0022a950(av1_g_004283ac, self->name);
    av1_fn_0022ad28(av1_g_004283ac, self->name, file);
    READ_FLOAT_193e08(av1_g_00424b60, iterationRate);
    READ_FLOAT_193e08(av1_g_00424b70, globalDamping);
    READ_FLAG_193e08(av1_g_00424b80, freeSwinging);
    READ_FLOAT_193e08(av1_g_00424b90, baseMass);
    READ_FLOAT_193e08(av1_g_00424ba0, tipMass);
    READ_FLOAT_193e08(av1_g_00424ba8, baseNatFreq);
    READ_FLOAT_193e08(av1_g_00424bb8, tipNatFreq);
    READ_FLOAT_193e08(av1_g_00424bc8, baseDampFact);
    READ_FLOAT_193e08(av1_g_00424bd8, tipDampFact);
    READ_FLOAT_193e08(av1_g_00424be8, baseDragCoeff);
    READ_FLOAT_193e08(av1_g_00424bf8, tipDragCoeff);
    READ_FLAG_193e08(av1_g_00424c08, boxActive);
    READ_FLAG_193e08(av1_g_00424c18, boxDisplay);
    READ_VEC3_193e08(av1_g_00424c28, boxLocation);
    READ_VEC3_193e08(av1_g_00424c38, boxRotation);
    READ_VEC3_193e08(av1_g_00424c48, boxExtent);
    READ_FLOAT_193e08(av1_g_00424c58, obbInflateTime);
    READ_FLOAT_193e08(av1_g_00424c68, constraintScale);
    av1_fn_0022bbe8(av1_g_004283ac, self->name, av1_g_00424c78, self->touchedSound, 15, 0, -1, 0);
    av1_fn_0022af58(av1_g_004283ac, self->name);
    av1_fn_0022a950(av1_g_004283ac, self->name);

    self->iterationRate[1] = self->iterationRate[0];
    self->globalDamping[1] = self->globalDamping[0];
    self->freeSwinging[1] = self->freeSwinging[0];
    self->baseMass[1] = self->baseMass[0];
    self->tipMass[1] = self->tipMass[0];
    self->baseNatFreq[1] = self->baseNatFreq[0];
    self->tipNatFreq[1] = self->tipNatFreq[0];
    self->baseDampFact[1] = self->baseDampFact[0];
    self->tipDampFact[1] = self->tipDampFact[0];
    self->baseDragCoeff[1] = self->baseDragCoeff[0];
    self->tipDragCoeff[1] = self->tipDragCoeff[0];
    self->boxActive[1] = self->boxActive[0];
    self->boxDisplay[1] = self->boxDisplay[0];
    self->boxLocation[1] = self->boxLocation[0];
    self->boxRotation[1] = self->boxRotation[0];
    self->boxExtent[1] = self->boxExtent[0];
    self->obbInflateTime[1] = self->obbInflateTime[0];
    self->constraintScale[1] = self->constraintScale[0];
}
