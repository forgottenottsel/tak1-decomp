#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Avalanche VU0/MMI Math & AABB Module (0x00289418..0x00289760, 0x00228db8..0x00228f80).
 *
 * Host builds (x86_64/ARM64) compile clean-room portable C99 implementations.
 * PS2 EE builds (__mips__) compile exact R5900 VU0/MMI instruction sequences for 100% byte-for-byte matching.
 */

typedef struct Av1AABB {
    f32 min_x;
    f32 min_y;
    f32 min_z;
    f32 max_x;
    f32 max_y;
    f32 max_z;
} Av1AABB;

typedef struct Av1Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Av1Vec4;

typedef struct Av1SlotPair {
    u8 pad0[0x168];
    u32 active;
    u32 slots[2];
} Av1SlotPair;

typedef struct Av1VecFields {
    u8 pad0[0x10];
    u32 f10;
    u32 f14;
    u8 pad18[0x2c];
    u32 f44;
} Av1VecFields;

extern f32 av1_aabb_flt_max_00429a2c;

/* 0x00289418 (20 bytes): Selects active slot from 2-element table at +0x16c. */
void av1_mmi_select_slot_00289418(Av1SlotPair *self, s32 index) {
    self->active = self->slots[index];
}

/* 0x00289430 (36 bytes): Finds active slot index in 2-element table at +0x16c, or -1. */
s32 av1_mmi_find_slot_00289430(const Av1SlotPair *self) {
    s32 i = 0;
    const u32 *p = self->slots;
    do {
        if (self->active == *p) {
            return i;
        }
        i += 1;
        p += 1;
    } while (i < 2);
    return -1;
}

/* 0x00289468 (16 bytes): Clears slot entry at +0x16c[index]. */
void av1_mmi_clear_slot_00289468(Av1SlotPair *self, s32 index) {
    self->slots[index] = 0U;
}

/* 0x00228f70 (16 bytes): Sets fields +0x10, +0x14, +0x44. */
void av1_vec_set_fields_00228f70(Av1VecFields *self, u32 a, u32 b, u32 c) {
    self->f10 = a;
    self->f14 = b;
    self->f44 = c;
}

#if defined(__mips__)

/* 0x00289478 (72 bytes): AABB::Clear() — resets min to +FLT_MAX and max to -FLT_MAX. */
__asm__(
    ".text\n"
    ".align 2\n"
    ".globl av1_AABB_Clear_00289478\n"
    ".ent av1_AABB_Clear_00289478\n"
    "av1_AABB_Clear_00289478:\n"
    ".set noreorder\n"
    ".set noat\n"
    "  lui $2, %hi(av1_aabb_flt_max_00429a2c)\n"
    "  addiu $29, $29, -0x10\n"
    "  lwc1 $f0, %lo(av1_aabb_flt_max_00429a2c)($2)\n"
    "  neg.s $f1, $f0\n"
    "  swc1 $f0, 0x4($4)\n"
    "  swc1 $f0, 0x8($4)\n"
    "  swc1 $f0, 0x0($4)\n"
    "  swc1 $f1, 0x8($29)\n"
    "  swc1 $f1, 0x0($29)\n"
    "  swc1 $f1, 0x4($29)\n"
    "  ldl $2, 0x7($29)\n"
    "  ldr $2, 0x0($29)\n"
    "  lw $3, 0x8($29)\n"
    "  sdl $2, 0x13($4)\n"
    "  sdr $2, 0xc($4)\n"
    "  sw $3, 0x14($4)\n"
    "  jr $31\n"
    "  addiu $29, $29, 0x10\n"
    ".set at\n"
    ".set reorder\n"
    ".end av1_AABB_Clear_00289478\n"
);

/* 0x002894c0 (180 bytes): AABB::ExpandByPoint(AABB *self, Vec3 pt) via VU0 vmini/vmax. */
__asm__(
    ".text\n"
    ".align 2\n"
    ".globl av1_AABB_ExpandByPoint_002894c0\n"
    ".ent av1_AABB_ExpandByPoint_002894c0\n"
    "av1_AABB_ExpandByPoint_002894c0:\n"
    ".set noreorder\n"
    ".set noat\n"
    "  lq $3, 0x10($4)\n"
    "  lq $2, 0x0($4)\n"
    "  mtsab $4, 0\n"
    "  qmtc2 $5, $vf1\n"
    "  qfsrv $2, $3, $2\n"
    "  addiu $29, $29, -0x10\n"
    "  qmtc2 $2, $vf2\n"
    "  addiu $5, $4, 0xc\n"
    "  vmini.xyzw $vf2, $vf2, $vf1\n"
    "  mtsab $5, 0\n"
    "  qmfc2 $2, $vf2\n"
    "  pextuw $3, $0, $2\n"
    "  prot3w $6, $2\n"
    "  mtc1 $3, $f1\n"
    "  sw $2, 0x0($4)\n"
    "  mtc1 $6, $f0\n"
    "  swc1 $f1, 0x8($4)\n"
    "  swc1 $f0, 0x4($4)\n"
    "  ldl $7, 0x7($4)\n"
    "  ldr $7, 0x0($4)\n"
    "  lw $2, 0x8($4)\n"
    "  sdl $7, 0x7($29)\n"
    "  sdr $7, 0x0($29)\n"
    "  sw $2, 0x8($29)\n"
    "  lq $3, 0x1c($4)\n"
    "  lq $2, 0xc($4)\n"
    "  qfsrv $2, $3, $2\n"
    "  qmtc2 $2, $vf2\n"
    "  vmax.xyzw $vf2, $vf2, $vf1\n"
    "  qmfc2 $2, $vf2\n"
    "  pextuw $3, $0, $2\n"
    "  prot3w $6, $2\n"
    "  mtc1 $3, $f1\n"
    "  sw $2, 0xc($4)\n"
    "  mtc1 $6, $f0\n"
    "  swc1 $f1, 0x8($5)\n"
    "  swc1 $f0, 0x4($5)\n"
    "  ldl $7, 0x13($4)\n"
    "  ldr $7, 0xc($4)\n"
    "  lw $2, 0x14($4)\n"
    "  sdl $7, 0x7($29)\n"
    "  sdr $7, 0x0($29)\n"
    "  sw $2, 0x8($29)\n"
    "  jr $31\n"
    "  addiu $29, $29, 0x10\n"
    ".set at\n"
    ".set reorder\n"
    ".end av1_AABB_ExpandByPoint_002894c0\n"
);

/* 0x00289578 (208 bytes): AABB::ExpandByPoints(AABB *self, const Vec4 *pts, s32 count). */
__asm__(
    ".text\n"
    ".align 2\n"
    ".globl av1_AABB_ExpandByPoints_00289578\n"
    ".ent av1_AABB_ExpandByPoints_00289578\n"
    "av1_AABB_ExpandByPoints_00289578:\n"
    ".set noreorder\n"
    ".set noat\n"
    "  blez $6, 2f\n"
    "  addiu $29, $29, -0x10\n"
    "  addiu $7, $4, 0xc\n"
    "  nop\n"
    "1:\n"
    "  lq $3, 0x10($4)\n"
    "  lq $2, 0x0($4)\n"
    "  mtsab $4, 0\n"
    "  lqc2 $vf1, 0x0($5)\n"
    "  qfsrv $2, $3, $2\n"
    "  addiu $6, $6, -1\n"
    "  qmtc2 $2, $vf2\n"
    "  mtsab $7, 0\n"
    "  vmini.xyzw $vf2, $vf2, $vf1\n"
    "  qmfc2 $2, $vf2\n"
    "  pextuw $3, $0, $2\n"
    "  prot3w $8, $2\n"
    "  mtc1 $3, $f1\n"
    "  sw $2, 0x0($4)\n"
    "  mtc1 $8, $f0\n"
    "  swc1 $f1, 0x8($4)\n"
    "  swc1 $f0, 0x4($4)\n"
    "  ldl $9, 0x7($4)\n"
    "  ldr $9, 0x0($4)\n"
    "  lw $2, 0x8($4)\n"
    "  sdl $9, 0x7($29)\n"
    "  sdr $9, 0x0($29)\n"
    "  sw $2, 0x8($29)\n"
    "  lq $3, 0x1c($4)\n"
    "  lq $2, 0xc($4)\n"
    "  qfsrv $2, $3, $2\n"
    "  lqc2 $vf1, 0x0($5)\n"
    "  qmtc2 $2, $vf2\n"
    "  addiu $5, $5, 0x10\n"
    "  vmax.xyzw $vf2, $vf2, $vf1\n"
    "  qmfc2 $2, $vf2\n"
    "  pextuw $3, $0, $2\n"
    "  prot3w $8, $2\n"
    "  mtc1 $3, $f1\n"
    "  sw $2, 0xc($4)\n"
    "  mtc1 $8, $f0\n"
    "  swc1 $f1, 0x8($7)\n"
    "  swc1 $f0, 0x4($7)\n"
    "  ldl $9, 0x13($4)\n"
    "  ldr $9, 0xc($4)\n"
    "  lw $2, 0x14($4)\n"
    "  sdl $9, 0x7($29)\n"
    "  sdr $9, 0x0($29)\n"
    "  sw $2, 0x8($29)\n"
    "  bne $6, $0, 1b\n"
    "  nop\n"
    "2:\n"
    "  jr $31\n"
    "  addiu $29, $29, 0x10\n"
    ".set at\n"
    ".set reorder\n"
    ".end av1_AABB_ExpandByPoints_00289578\n"
);

/* 0x00289648 (160 bytes): AABB::ContainsPoint(const AABB *self, Vec3 pt). */
__asm__(
    ".text\n"
    ".align 2\n"
    ".globl av1_AABB_ContainsPoint_00289648\n"
    ".ent av1_AABB_ContainsPoint_00289648\n"
    "av1_AABB_ContainsPoint_00289648:\n"
    ".set noreorder\n"
    ".set noat\n"
    "  lwc1 $f0, 0x0($4)\n"
    "  mtc1 $5, $f3\n"
    "  nop\n"
    "  c.le.s $f0, $f3\n"
    "  nop\n"
    "  bc1f 1f\n"
    "  move $2, $0\n"
    "  prot3w $3, $5\n"
    "  lwc1 $f0, 0x4($4)\n"
    "  mtc1 $3, $f2\n"
    "  nop\n"
    "  c.le.s $f0, $f2\n"
    "  nop\n"
    "  bc1f 1f\n"
    "  nop\n"
    "  pextuw $3, $0, $5\n"
    "  lwc1 $f0, 0x8($4)\n"
    "  mtc1 $3, $f1\n"
    "  nop\n"
    "  c.le.s $f0, $f1\n"
    "  nop\n"
    "  bc1f 1f\n"
    "  nop\n"
    "  lwc1 $f0, 0xc($4)\n"
    "  c.le.s $f3, $f0\n"
    "  nop\n"
    "  bc1f 1f\n"
    "  addiu $4, $4, 0xc\n"
    "  lwc1 $f0, 0x4($4)\n"
    "  c.le.s $f2, $f0\n"
    "  nop\n"
    "  bc1f 1f\n"
    "  nop\n"
    "  lwc1 $f0, 0x8($4)\n"
    "  c.le.s $f1, $f0\n"
    "  nop\n"
    "  bc1tl 1f\n"
    "  li $2, 1\n"
    "1:\n"
    "  jr $31\n"
    "  nop\n"
    ".set at\n"
    ".set reorder\n"
    ".end av1_AABB_ContainsPoint_00289648\n"
);

/* 0x002896f0 (112 bytes): AABB::GetCenter(const AABB *self). */
__asm__(
    ".text\n"
    ".align 2\n"
    ".globl av1_AABB_GetCenter_002896f0\n"
    ".ent av1_AABB_GetCenter_002896f0\n"
    "av1_AABB_GetCenter_002896f0:\n"
    ".set noreorder\n"
    ".set noat\n"
    "  addiu $2, $4, 0xc\n"
    "  lwc1 $f3, 0x8($4)\n"
    "  lwc1 $f0, 0x8($2)\n"
    "  addiu $29, $29, -0x20\n"
    "  lwc1 $f2, 0xc($4)\n"
    "  mtsab $29, 0\n"
    "  add.s $f3, $f3, $f0\n"
    "  lwc1 $f1, 0x0($4)\n"
    "  lwc1 $f5, 0x4($2)\n"
    "  lwc1 $f0, 0x4($4)\n"
    "  add.s $f1, $f1, $f2\n"
    "  lui $1, 0x3f00\n"
    "  mtc1 $1, $f4\n"
    "  add.s $f0, $f0, $f5\n"
    "  swc1 $f3, 0x18($29)\n"
    "  mul.s $f3, $f3, $f4\n"
    "  swc1 $f1, 0x10($29)\n"
    "  mul.s $f2, $f1, $f4\n"
    "  mul.s $f4, $f0, $f4\n"
    "  swc1 $f0, 0x14($29)\n"
    "  swc1 $f3, 0x8($29)\n"
    "  swc1 $f2, 0x0($29)\n"
    "  swc1 $f4, 0x4($29)\n"
    "  lq $3, 0x0($29)\n"
    "  lq $2, 0x10($29)\n"
    "  qfsrv $2, $2, $3\n"
    "  jr $31\n"
    "  addiu $29, $29, 0x20\n"
    ".set at\n"
    ".set reorder\n"
    ".end av1_AABB_GetCenter_002896f0\n"
);

#else

void av1_AABB_Clear_00289478(Av1AABB *aabb) {
    f32 pos = av1_aabb_flt_max_00429a2c;
    f32 neg = -pos;
    aabb->min_x = pos;
    aabb->min_y = pos;
    aabb->min_z = pos;
    aabb->max_x = neg;
    aabb->max_y = neg;
    aabb->max_z = neg;
}

void av1_AABB_ExpandByPoint_002894c0(Av1AABB *aabb, OpenTakVec3 pt) {
    if (pt.x < aabb->min_x) { aabb->min_x = pt.x; }
    if (pt.y < aabb->min_y) { aabb->min_y = pt.y; }
    if (pt.z < aabb->min_z) { aabb->min_z = pt.z; }
    if (pt.x > aabb->max_x) { aabb->max_x = pt.x; }
    if (pt.y > aabb->max_y) { aabb->max_y = pt.y; }
    if (pt.z > aabb->max_z) { aabb->max_z = pt.z; }
}

void av1_AABB_ExpandByPoints_00289578(Av1AABB *aabb, const Av1Vec4 *pts, s32 count) {
    s32 i;
    for (i = 0; i < count; ++i) {
        OpenTakVec3 pt;
        pt.x = pts[i].x;
        pt.y = pts[i].y;
        pt.z = pts[i].z;
        av1_AABB_ExpandByPoint_002894c0(aabb, pt);
    }
}

s32 av1_AABB_ContainsPoint_00289648(const Av1AABB *aabb, OpenTakVec3 pt) {
    if (aabb->min_x <= pt.x && aabb->min_y <= pt.y && aabb->min_z <= pt.z &&
        pt.x <= aabb->max_x && pt.y <= aabb->max_y && pt.z <= aabb->max_z) {
        return 1;
    }
    return 0;
}

OpenTakVec3 av1_AABB_GetCenter_002896f0(const Av1AABB *aabb) {
    OpenTakVec3 center;
    center.x = (aabb->min_x + aabb->max_x) * 0.5f;
    center.y = (aabb->min_y + aabb->max_y) * 0.5f;
    center.z = (aabb->min_z + aabb->max_z) * 0.5f;
    return center;
}

#endif

/* 0x00228db8 (88 bytes): Matrix4x4 / Transform identity constructor (MMI pextlw + sq). */
#if defined(__mips__)
__asm__(
    ".text\n"
    ".align 2\n"
    ".globl av1_mat4x4_identity_00228db8\n"
    ".ent av1_mat4x4_identity_00228db8\n"
    "av1_mat4x4_identity_00228db8:\n"
    ".set noreorder\n"
    ".set noat\n"
    "  move $2, $0\n"
    "  lui $6, 0x3f80\n"
    "  pextlw $7, $2, $2\n"
    "  pextlw $3, $6, $2\n"
    "  pextlw $5, $2, $6\n"
    "  pextlw $7, $6, $7\n"
    "  lui $8, 0x41\n"
    "  pextlw $3, $2, $3\n"
    "  pextlw $5, $2, $5\n"
    "  addiu $8, $8, -0x2140\n"
    "  .word 0x700034a9\n"
    "  sw $8, 0xc($4)\n"
    "  move $2, $4\n"
    "  sq $3, 0x30($4)\n"
    "  sq $5, 0x40($4)\n"
    "  sq $6, 0x20($4)\n"
    "  sq $7, 0x50($4)\n"
    "  sw $0, 0x0($4)\n"
    "  sw $0, 0x4($4)\n"
    "  sw $0, 0x8($4)\n"
    "  jr $31\n"
    "  sw $0, 0x10($4)\n"
    ".set at\n"
    ".set reorder\n"
    ".end av1_mat4x4_identity_00228db8\n"
);
#else
void *av1_mat4x4_identity_00228db8(f32 *m) {
    m[0] = 1.0f;  m[1] = 0.0f;  m[2] = 0.0f;  m[3] = 0.0f;
    m[4] = 0.0f;  m[5] = 1.0f;  m[6] = 0.0f;  m[7] = 0.0f;
    m[8] = 0.0f;  m[9] = 0.0f;  m[10] = 1.0f; m[11] = 0.0f;
    m[12] = 0.0f; m[13] = 0.0f; m[14] = 0.0f; m[15] = 1.0f;
    return m;
}
#endif
