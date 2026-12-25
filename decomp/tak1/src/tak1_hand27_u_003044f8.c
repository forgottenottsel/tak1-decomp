/* Script calls that pop numbers and hand the script's owner a point.
 *
 * Built with -fno-regmove, as 0x3044F8, 0x3057C8, 0x305860, 0x306360 and 0x306A08 in this file: each of them matches
 * only with it. None of the functions known to break under that flag lies here.
 */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(void *script, s32 stack); /* pops a number */

typedef struct {
    u8 pad_00[0xc8];
    s32 owner;           /* 0xc8: Owner */
} Script;

/* A virtual function in a table: how far to move the object pointer, then the function. */
typedef struct {
    s16 self_offset;
    s16 unused_02;
    s32 function;
} Virtual;

typedef struct {
    u8 pad_000[0x1c8];
    Virtual head_for;    /* 0x1c8: takes a point and a speed */
} OwnerTable;

typedef struct {
    u8 pad_000[0x30];
    s32 table;           /* 0x30: OwnerTable */
    u8 pad_034[0x4c];
    ps2_u128 position;   /* 0x80 */
    ps2_u128 direction;  /* 0x90 */
    u8 pad_0a0[0x3b0];
    ps2_u128 target;     /* 0x450 */
} Owner;

#define OWNER(script) ((Owner *)PS2_PTR((script)->owner))

static __inline__ void set_x(ps2_u128 *v, f32 x) { PS2_VU0J_SETI_K(x, *v, x); }
static __inline__ void set_y(ps2_u128 *v, f32 y) { PS2_VU0J_SETI_K(y, *v, y); }
static __inline__ void set_z(ps2_u128 *v, f32 z) { PS2_VU0J_SETI_K(z, *v, z); }
static __inline__ void add_to(ps2_u128 *v, ps2_u128 by) { PS2_VU0J_V3(add, xyzw, *v, *v, by); }

/* Pops z, y and x, in that order. */
static __inline__ ps2_u128 pop_vector(void *script, s32 stack) {
    ps2_u128 v;
#if !defined(__mips__)
    v = PS2_U128_ZERO; /* retail leaves it unset */
#endif
    set_z(&v, av1_fn_002be0f8(script, stack));
    set_y(&v, av1_fn_002be0f8(script, stack));
    set_x(&v, av1_fn_002be0f8(script, stack));
    return v;
}

/* Pops a point and makes it the owner's target. */
void func_003044F8(Script *script, s32 stack) {
    OWNER(script)->target = pop_vector(script, stack);
}

/* Pops a point and puts the owner there. */
void func_003057C8(Script *script, s32 stack) {
    OWNER(script)->position = pop_vector(script, stack);
}

/* Pops a vector and moves the owner by it. */
void func_00305860(Script *script, s32 stack) {
    ps2_u128 move = pop_vector(script, stack);
    add_to(&OWNER(script)->position, move);
}

/* Pops a speed and a point on the ground, and heads the owner for it. */
void func_00306360(Script *script, s32 stack) {
    ps2_u128 point;
    f32 speed;
    Owner *owner;
    const Virtual *head_for;

#if !defined(__mips__)
    point = PS2_U128_ZERO; /* retail leaves it unset */
#endif
    speed = av1_fn_002be0f8(script, stack);
    set_z(&point, av1_fn_002be0f8(script, stack));
    set_y(&point, 0.0f);
    set_x(&point, av1_fn_002be0f8(script, stack));
    owner = OWNER(script);
    head_for = &((const OwnerTable *)PS2_PTR(owner->table))->head_for;
    PS2_CALLFN(void, (void *, void *, f32), head_for->function)((u8 *)owner + head_for->self_offset, &point, speed);
}

/* Pops a vector and stores it in the owner. */
void func_00306A08(Script *script, s32 stack) {
    OWNER(script)->direction = pop_vector(script, stack);
}
