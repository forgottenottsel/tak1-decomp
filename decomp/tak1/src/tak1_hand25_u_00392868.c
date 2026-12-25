#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* A program for the vector unit, with what it needs. */
typedef struct {
    s32 parent;          /* 0x00: Program *, the program this one adds to */
    u8 pad04[4];
    u32 inputs;          /* 0x08 */
    u32 textures;        /* 0x0c: the low half is its own */
    u32 outputs;         /* 0x10 */
} Program;

/* The versions of one program: Program * */
typedef struct {
    s32 plain;
    s32 version_a;          /* 0x04 */
    s32 version_b;         /* 0x08 */
} Versions;

typedef struct {
    u32 flags;
    u8 pad04[4];
    u32 outputs;         /* 0x08 */
    u8 pad0c[4];
    s32 blend;           /* 0x10 */
    u8 pad14[4];
    f32 alpha;           /* 0x18 */
} Material;

/* The programs chosen for a material. */
typedef struct {
    s32 unk_00;
    u32 inputs;          /* 0x04 */
    u32 textures;        /* 0x08 */
    u32 outputs;         /* 0x0c */
    u32 count;           /* 0x10 */
    s32 base;            /* 0x14: Program * */
    s32 added[1];        /* 0x18: Program * */
} Chosen;

#define PROGRAM(address) ((const Program *)PS2_PTR(address))

enum {
    VERSION_B = 0x10000, VERSION_A = 0x20000, BLENDED = 0xc0000, SPECIAL_A = 0x200000, SPECIAL_B = 0x400000, EXTRA = 0x800000,
    LAYER_A = 0x2000000, LAYERS = 0x6000000
};

/* The version for the flags. If there is none, takes another one and changes the flags to match. */
static __inline__ const Program *choose(const Versions *versions, u32 flags, u32 *changed) {
    const Program *program = NULL;

    if (flags & VERSION_B) {
        if (versions->version_b) {
            program = PROGRAM(versions->version_b);
        } else if (versions->version_a) {
            program = PROGRAM(versions->version_a);
            *changed = flags & ~(u32)VERSION_B;
            *changed |= VERSION_A;
        }
    } else if (flags & VERSION_A) {
        if (versions->version_a) {
            program = PROGRAM(versions->version_a);
        } else if (versions->version_b) {
            program = PROGRAM(versions->version_b);
            *changed = flags & ~(u32)VERSION_A;
            *changed |= VERSION_B;
        }
    } else if (versions->plain) {
        program = PROGRAM(versions->plain);
    } else if (versions->version_a) {
        program = PROGRAM(versions->version_a);
        *changed = flags | VERSION_A;
    } else {
        program = PROGRAM(versions->version_b);
        *changed = flags | VERSION_B;
    }
    return program;
}

/* Chooses the programs that draw a material, and collects what they need. */
void func_00392868(s32 unused, const s32 *programs, const s32 *extra_program, Material *material, Chosen *out) {
    u32 flags = material->flags;
    s32 kind = 0;
    s32 extra;
    const Versions *versions;
    const Program *program;

    (void)unused;
    out->count = 0;
    out->inputs = 0;
    out->textures = 0;
    out->outputs = 0;
    if (flags & (SPECIAL_A | SPECIAL_B)) {
        extra = 0;
        if (flags & SPECIAL_A) kind = 12;
        else if (flags & SPECIAL_B) kind = 13;
    } else {
        extra = (flags & EXTRA) != 0;
        if (flags & LAYERS) {
            if ((flags & LAYERS) == LAYERS) kind = 8;
            else if (flags & LAYER_A) kind = 6;
            else kind = 4;
            material->blend = 14;
        } else if (flags & BLENDED) {
            kind = 2;
        } else if (material->alpha != 1.0f) {
            kind = 2;
        }
        if (extra) kind++;
    }
    versions = (const Versions *)PS2_PTR(programs[kind]);
    program = choose(versions, flags, &flags);
    material->flags = flags;
    if (program->parent) {
        out->base = program->parent;
        out->inputs |= PROGRAM(program->parent)->inputs;
        out->textures |= PROGRAM(program->parent)->textures;
        out->outputs |= PROGRAM(program->parent)->outputs;
        out->added[out->count++] = PS2_ADDR(program);
        out->inputs |= program->inputs;
        out->textures |= program->textures & 0xffff;
        out->outputs |= program->outputs;
    } else {
        out->base = PS2_ADDR(program);
        out->inputs |= program->inputs;
        out->textures |= program->textures;
        out->outputs |= program->outputs;
    }
    if (extra && (flags & EXTRA)) {
        out->inputs |= PROGRAM(*extra_program)->inputs;
        out->textures |= PROGRAM(*extra_program)->textures & 0xffff;
        out->outputs |= PROGRAM(*extra_program)->outputs;
        out->added[out->count++] = *extra_program;
    }
    material->outputs |= out->outputs;
}
