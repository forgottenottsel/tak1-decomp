#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* A number and what it is called. */
typedef struct { s32 number; s32 name; } Name;
typedef struct { Name name[24]; } Names;

/* One pipeline: its number, and for each of its stages the code that builds it. */
typedef struct {
    s32 number;
    s32 stages; /* address of an s32[count] */
    s32 count;
} Pipeline;

extern u8 av1_g_0041e018[]; /* Names: of the stages */
/* The numbers of the pipelines, */
extern s32 av1_g_0042d1c0;
extern s32 av1_g_0042d1c4;
extern s32 av1_g_0042d1c8;
extern s32 av1_g_0042d1cc;
extern s32 av1_g_0042d1d0;
extern s32 av1_g_0042d1d4;
extern s32 av1_g_0042d1d8;
extern s32 av1_g_0042d1dc;
extern s32 av1_g_0042d1e0;
extern s32 av1_g_0042d1e4;
extern s32 av1_g_0042d1e8;
extern s32 av1_g_0042d1ec;
extern s32 av1_g_0042d1f0;
extern s32 av1_g_0042d1f4;
/* their stages, */
extern u8 av1_g_003e9c78[];
extern u8 av1_g_003e9cd8[];
extern u8 av1_g_003e9d38[];
extern u8 av1_g_003e9d98[];
extern u8 av1_g_003e9df8[];
extern u8 av1_g_003e9e58[];
extern u8 av1_g_003e9eb8[];
extern u8 av1_g_003e9f18[];
extern u8 av1_g_003e9f78[];
extern u8 av1_g_003e9fd8[];
extern u8 av1_g_003ea038[];
extern u8 av1_g_003ea098[];
extern u8 av1_g_003ea0f8[];
extern u8 av1_g_003ea158[];
/* and how many those are. */
extern const s32 av1_g_0042c31c;
extern const s32 av1_g_0042c320;
extern const s32 av1_g_0042c324;
extern const s32 av1_g_0042c328;
extern const s32 av1_g_0042c32c;
extern const s32 av1_g_0042c330;
extern const s32 av1_g_0042c334;
extern const s32 av1_g_0042c338;
extern const s32 av1_g_0042c33c;
extern const s32 av1_g_0042c340;
extern const s32 av1_g_0042c344;
extern const s32 av1_g_0042c348;
extern const s32 av1_g_0042c34c;
extern const s32 av1_g_0042c350;

static __inline__ void pipeline_set(Pipeline *pipeline, s32 number, s32 stages, s32 count) {
    pipeline->number = number;
    pipeline->stages = stages;
    pipeline->count = count;
}

/* Puts together the tables that name the pipelines of the renderer. What used them is gone from the released game. */
void func_0037AB40(void) {
    Names names = *(const Names *)(const void *)av1_g_0041e018;
    Pipeline pipeline0;
    Pipeline pipeline1;
    Pipeline pipeline2;
    Pipeline pipeline3;
    Pipeline pipeline4;
    Pipeline pipeline5;
    Pipeline pipeline6;
    Pipeline pipeline7;
    Pipeline pipeline8;
    Pipeline pipeline9;
    Pipeline pipeline10;
    Pipeline pipeline11;
    Pipeline pipeline12;
    Pipeline pipeline13;

    pipeline_set(&pipeline0, av1_g_0042d1c0, PS2_ADDR(av1_g_003e9c78), av1_g_0042c31c);
    pipeline_set(&pipeline1, av1_g_0042d1c4, PS2_ADDR(av1_g_003e9cd8), av1_g_0042c320);
    pipeline_set(&pipeline2, av1_g_0042d1d0, PS2_ADDR(av1_g_003e9d38), av1_g_0042c324);
    pipeline_set(&pipeline3, av1_g_0042d1d4, PS2_ADDR(av1_g_003e9d98), av1_g_0042c328);
    pipeline_set(&pipeline4, av1_g_0042d1d8, PS2_ADDR(av1_g_003e9df8), av1_g_0042c32c);
    pipeline_set(&pipeline5, av1_g_0042d1c8, PS2_ADDR(av1_g_003ea038), av1_g_0042c344);
    pipeline_set(&pipeline6, av1_g_0042d1e0, PS2_ADDR(av1_g_003e9e58), av1_g_0042c330);
    pipeline_set(&pipeline7, av1_g_0042d1e4, PS2_ADDR(av1_g_003e9eb8), av1_g_0042c334);
    pipeline_set(&pipeline8, av1_g_0042d1e8, PS2_ADDR(av1_g_003e9f18), av1_g_0042c338);
    pipeline_set(&pipeline9, av1_g_0042d1ec, PS2_ADDR(av1_g_003e9f78), av1_g_0042c33c);
    pipeline_set(&pipeline10, av1_g_0042d1f0, PS2_ADDR(av1_g_003e9fd8), av1_g_0042c340);
    pipeline_set(&pipeline11, av1_g_0042d1cc, PS2_ADDR(av1_g_003ea098), av1_g_0042c348);
    pipeline_set(&pipeline12, av1_g_0042d1f4, PS2_ADDR(av1_g_003ea158), av1_g_0042c350);
    pipeline_set(&pipeline13, av1_g_0042d1dc, PS2_ADDR(av1_g_003ea0f8), av1_g_0042c34c);
    (void)names;
    (void)pipeline0;
    (void)pipeline1;
    (void)pipeline2;
    (void)pipeline3;
    (void)pipeline4;
    (void)pipeline5;
    (void)pipeline6;
    (void)pipeline7;
    (void)pipeline8;
    (void)pipeline9;
    (void)pipeline10;
    (void)pipeline11;
    (void)pipeline12;
    (void)pipeline13;
}
