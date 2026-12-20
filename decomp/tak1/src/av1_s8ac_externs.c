#include "ps2_types.h"

#if !defined(__mips__)
#include <stdarg.h>
#include <string.h>

typedef struct OPENTAK_ALIGNED(16) {
    u64 lo;
    u64 hi;
} Av1S8AcU128;

typedef struct {
    uintptr_t key;
    u32 p32;
    const void *val;
} Av1S8AcPtr32Slot;

#define AV1_S8AC_PTR32_CAP 4096U
static Av1S8AcPtr32Slot av1_s8ac_ptr32_table[AV1_S8AC_PTR32_CAP];
static u32 av1_s8ac_ptr32_cursor = 0U;

static void av1_s8ac_ptr32_put(uintptr_t key, u32 p32, const void *val) {
    u32 idx = (u32)((key >> 2) ^ (key >> 14)) & (AV1_S8AC_PTR32_CAP - 1U);
    u32 probe;
    for (probe = 0U; probe < AV1_S8AC_PTR32_CAP; probe++) {
        u32 slot = (idx + probe) & (AV1_S8AC_PTR32_CAP - 1U);
        if (av1_s8ac_ptr32_table[slot].key == key || av1_s8ac_ptr32_table[slot].key == 0U) {
            av1_s8ac_ptr32_table[slot].key = key;
            av1_s8ac_ptr32_table[slot].p32 = p32;
            av1_s8ac_ptr32_table[slot].val = val;
            return;
        }
    }
    {
        u32 slot = av1_s8ac_ptr32_cursor & (AV1_S8AC_PTR32_CAP - 1U);
        av1_s8ac_ptr32_cursor++;
        av1_s8ac_ptr32_table[slot].key = key;
        av1_s8ac_ptr32_table[slot].p32 = p32;
        av1_s8ac_ptr32_table[slot].val = val;
    }
}

static int av1_s8ac_ptr32_lookup(const void *base, s32 off, void **out_val, u32 *out_raw32) {
    const u8 *src;
    uintptr_t key;
    u32 raw32 = 0U;
    u32 idx;
    u32 probe;
    if (base == NULL || out_val == NULL || out_raw32 == NULL) {
        return 0;
    }
    src = (const u8 *)base + (s64)off;
    key = (uintptr_t)src;
    idx = (u32)((key >> 2) ^ (key >> 14)) & (AV1_S8AC_PTR32_CAP - 1U);
    memcpy(&raw32, src, sizeof(raw32));
    *out_raw32 = raw32;
    if (raw32 == 0U) {
        return 0;
    }
    for (probe = 0U; probe < AV1_S8AC_PTR32_CAP; probe++) {
        u32 slot = (idx + probe) & (AV1_S8AC_PTR32_CAP - 1U);
        if (av1_s8ac_ptr32_table[slot].key == key) {
            if (av1_s8ac_ptr32_table[slot].p32 == raw32) {
                *out_val = (void *)(uintptr_t)av1_s8ac_ptr32_table[slot].val;
                return 1;
            }
            break;
        }
        if (av1_s8ac_ptr32_table[slot].key == 0U) {
            break;
        }
    }
    return 0;
}

void av1_s8ac_ptr32_write(void *base, s32 off, const void *val);
void *av1_s8ac_ptr32_read(const void *base, s32 off);

void av1_s8ac_ptr32_write(void *base, s32 off, const void *val) {
    u8 *dst;
    u32 p32;
    if (base == NULL) {
        return;
    }
    dst = (u8 *)base + (s64)off;
    p32 = (val != NULL) ? (((u32)(uintptr_t)val) | 1U) : 0U;
    memcpy(dst, &p32, sizeof(p32));
    av1_s8ac_ptr32_put((uintptr_t)dst, p32, val);
}

void *av1_s8ac_ptr32_read(const void *base, s32 off) {
    void *v = NULL;
    u32 raw32 = 0U;
    if (base == NULL) {
        return NULL;
    }
    if (av1_s8ac_ptr32_lookup(base, off, &v, &raw32)) {
        return v;
    }
    return NULL;
}

typedef struct { u8 *ptr; u8 pad[12]; } Av1S8AcLuiPtr;
typedef struct { u32 val; u8 pad[12]; } Av1S8AcLuiU32;
typedef struct { f32 val; u8 pad[12]; } Av1S8AcLuiF32;
typedef Av1S8AcLuiPtr Av1S8AcG8LuiPtr;
typedef Av1S8AcLuiU32 Av1S8AcG8LuiU32;
typedef Av1S8AcLuiF32 Av1S8AcG8LuiF32;
typedef Av1S8AcLuiPtr Av1S8AcB4LuiPtr;
typedef Av1S8AcLuiU32 Av1S8AcB2LuiU32;
typedef struct { s32 f0; s32 f4; } Av1S8AcB4Entry8;
typedef struct { void *p[18]; } Av1S8AcPtr18;
typedef struct { u8 c[7]; } Av1S8AcStr7;
typedef Av1S8AcU128 Av1S8AcB2U128;
typedef Av1S8AcU128 Av1S8AcB4U128;

Av1S8AcB4Entry8 av1_s8ac_arr_003e2890[64] = { { 0, 0 } };
Av1S8AcPtr18 av1_s8ac_arr_003fb7d8 = { { NULL } };
f32 av1_s8ac_arr_00423ea0[4] = { 0.0f };
u8 *av1_s8ac_g_00421628 = NULL;
u8 *av1_s8ac_g_00421f38 = NULL;
s32 av1_s8ac_g_00423ec8 = 0;
u8 *av1_s8ac_g_0042820c = NULL;
Av1S8AcLuiPtr av1_s8ac_g_0042820c_lui = { NULL, { 0 } };
Av1S8AcG8LuiU32 av1_s8ac_g_0042ad48_lui = { 0U, { 0 } };
u32 av1_s8ac_g_0042ad4c = 0U;
u8 *av1_s8ac_g_0042b988 = NULL;
Av1S8AcLuiPtr av1_s8ac_g_0042b988_lui = { NULL, { 0 } };
Av1S8AcG8LuiU32 av1_s8ac_g_0042c6a0_lui = { 0U, { 0 } };
Av1S8AcB2LuiU32 av1_s8ac_g_0042c800_lui = { 0U, { 0 } };
Av1S8AcB2LuiU32 av1_s8ac_g_0042c804_lui = { 0U, { 0 } };
u32 av1_s8ac_g_0042c820 = 0U;
Av1S8AcG8LuiU32 av1_s8ac_g_0042c824_lui = { 0U, { 0 } };
Av1S8AcLuiU32 av1_s8ac_g_0042c980_lui = { 0U, { 0 } };
Av1S8AcLuiU32 av1_s8ac_g_0042c984_lui = { 0U, { 0 } };
Av1S8AcG8LuiU32 av1_s8ac_g_0042c990_lui = { 0U, { 0 } };
Av1S8AcG8LuiU32 av1_s8ac_g_0042c994_lui = { 0U, { 0 } };
u8 av1_s8ac_g_0043f9a0[64] = { 0 };
f32 av1_s8ac_g_0043f9bc = 0.0f;
u8 av1_s8ac_g_00440c20[64] = { 0 };
u8 av1_s8ac_g_004442a8[64] = { 0 };
Av1S8AcB4LuiPtr av1_s8ac_g_004442a8_lui = { NULL, { 0 } };
u8 av1_s8ac_g_00444350[64] = { 0 };
const char av1_s8ac_str_003f96d0[] = "";
const char av1_s8ac_str_003f96e8[] = "";
const char av1_s8ac_str_003f9ba8[] = "";
const char av1_s8ac_str_003f9bc0[] = "";
const char av1_s8ac_str_00420af0[] = "";
const char av1_s8ac_str_00423d38[] = "fan right";
const char av1_s8ac_str_00423d48[] = "fan left";
const char av1_s8ac_str_00423e98[] = "";
Av1S8AcStr7 av1_s8ac_str_00423eb8 = { { 0 } };
const char av1_s8ac_str_00423ec0[] = "Healed";
const char av1_s8ac_str_00424490[] = "";
const char av1_s8ac_str_004244a0[] = "";
const char av1_s8ac_str_004244b0[] = "";
const char av1_s8ac_str_00424600[] = "";
const char av1_s8ac_str_004246c8[] = "strong_charge";
const char av1_s8ac_str_004246d8[] = "";
u8 av1_s8ac_vt_003fe3f8[64] = { 0 };
u8 av1_s8ac_vt_003fe4c0[64] = { 0 };
u8 av1_s8ac_vt_003fe4e0[64] = { 0 };
u8 av1_s8ac_vt_003fe588[64] = { 0 };

s32 av1_s8ac_00122298(void *a0, void *a1);
s32 av1_s8ac_00123770(void *a0, void *a1, void *a2, s32 a3);
s32 av1_s8ac_001238f8(void *a0, const char *a1);
void av1_s8ac_00123920(void *a0, const char *a1, s32 a2);
void *av1_s8ac_00136bf0(void);
void *av1_s8ac_00136bf0_2(void *a0, void *a1);
void av1_s8ac_00137c18(void *a0, s32 a1, f32 f0);
void av1_s8ac_00138808(void *a0, s32 a1, s32 a2);
void av1_s8ac_00141040(void *a0, s32 a1);
void av1_s8ac_00158400(void *a0, s32 a1);
void av1_s8ac_00158420(void *a0, s32 a1);
void av1_s8ac_00158448(void *a0, s32 a1);
void *av1_s8ac_00182390(void *a0, Av1S8AcB4U128 a1, s32 a2, f32 f0);
void av1_s8ac_00183c70(void *a0);
void av1_s8ac_001847e8(void *a0, s32 a1);
s32 av1_s8ac_00188f80(void *a0);
void av1_s8ac_00189a38(void *a0);
void av1_s8ac_0018a0c8(void *a0);
void av1_s8ac_0018a2d0(void *a0);
void av1_s8ac_0018a918(void *a0);
void av1_s8ac_0018ee88(void *a0, s32 a1);
void av1_s8ac_0019e330(void *a0, void *a1, Av1S8AcB2U128 a2);
void *av1_s8ac_0019f1b0(void *a0);
void av1_s8ac_0019f570(void *a0, f32 f0, f32 f1, f32 f2, f32 f3);
f32 av1_s8ac_001ac988(void *a0);
void av1_s8ac_001afe90(void *a0, f32 f0, f32 f1);
void av1_s8ac_001b3588(void *a0, s32 a1);
void av1_s8ac_001b3750(void *a0);
void *av1_s8ac_001c1950(Av1S8AcB4U128 a0);
s32 av1_s8ac_001e1768(void *a0);
void *av1_s8ac_0021d158(s32 sz);
void av1_s8ac_0021d2b8(void *p);
void av1_s8ac_0021d348(void *p);
void *av1_s8ac_00226b80(void *a0, s32 a1);
s32 av1_s8ac_00287fe0(void *a0, s32 a1, f32 f0, f32 f1);
s32 av1_s8ac_00288208(void *a0, void *a1, f32 f0, void *a2, f32 f1);
void av1_s8ac_00288380(void *a0, f32 f0);
void av1_s8ac_002883d0(void *a0, f32 f0);
s32 av1_s8ac_00288480(void *a0);
void *av1_s8ac_0028ff30(void *a0, void *a1);
void *av1_s8ac_0029c5e0(const char *a0, void *a1, u32 a2, f32 f0);
void av1_s8ac_002a8b38(void *a0);
void av1_s8ac_002a8ba0(void *a0);
void av1_s8ac_002bdf98(void *a0, void *a1, s32 a2);
void av1_s8ac_002bdfe0(void *a0, void *a1, f32 f0);
void *av1_s8ac_002be098(void *a0, void *a1);
f32 av1_s8ac_002be0f8(void *a0, void *a1);
f32 av1_s8ac_002be0f8_2(void *a0, void *a1);
void *av1_s8ac_002be150(void *a0, void *a1, u8 *a2);
void av1_s8ac_002be390(void *a0, s32 a1, const char *a2, s32 a3);
void av1_s8ac_002be3e0(void *a0, s32 a1, const char *a2, f32 f0);
void av1_s8ac_002bfd60(void *a0);
s32 av1_s8ac_002c0900(void *a0, u32 *a1, const char *a2);
void av1_s8ac_002c3920(void *a0, s32 a1, void *a2, void *a3, void *a4);
s32 av1_s8ac_002c4b80(void *a0, void *a1, s32 a2);
f32 av1_s8ac_002d27d0(void *a0);
void av1_s8ac_002dccf0(void *a0, s32 a1, s32 a2, s32 a3, s32 a4);
s32 av1_s8ac_002dcde0(void *a0, void *a1);
void av1_s8ac_002de9f0(void *a0, const char *a1);
void av1_s8ac_002deb50(void *a0, const void *a1);
void *av1_s8ac_002eeab8(void *a0);
void *av1_s8ac_0030b660(void *a0, const void *a1, void *a2);
void av1_s8ac_0030b6b0(void *a0, const char *a1, void *a2);
void av1_s8ac_0030b700(void *a0, f32 f0);
void *av1_s8ac_0030bc98(void *a0);
void av1_s8ac_0030c308(void *a0, s32 a1);
s32 av1_s8ac_00310d88(void *a0);
s32 av1_s8ac_00324dc0(void *a0, const char *a1);
void av1_s8ac_0032efd0(void *a0, f32 f0, f32 f1);
s32 av1_s8ac_0034b9a8(void *a0, void *a1, s32 a2, f32 f0, f32 f1);
void av1_s8ac_0034df28(void *a0, f32 f0);
void av1_s8ac_0034e1d8(void *a0);
void av1_s8ac_00355698(void *a0, s32 a1);
s32 av1_s8ac_00366510(void *a0, void *a1, Av1S8AcB2U128 *a2);
f32 av1_s8ac_0037cdc8(f32 f0, f32 f1);
void av1_s8ac_00380e38(void *dst, s32 c, s32 n);

s32 av1_s8ac_00122298(void *a0, void *a1) { (void)a0; (void)a1; return 0; }
s32 av1_s8ac_00123770(void *a0, void *a1, void *a2, s32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; return 0; }
s32 av1_s8ac_001238f8(void *a0, const char *a1) { (void)a0; (void)a1; return 0; }
void av1_s8ac_00123920(void *a0, const char *a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void *av1_s8ac_00136bf0(void) { return NULL; }
void *av1_s8ac_00136bf0_2(void *a0, void *a1) { (void)a0; (void)a1; return NULL; }
void av1_s8ac_00137c18(void *a0, s32 a1, f32 f0) { (void)a0; (void)a1; (void)f0; }
void av1_s8ac_00138808(void *a0, s32 a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s8ac_00141040(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s8ac_00158400(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s8ac_00158420(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s8ac_00158448(void *a0, s32 a1) { (void)a0; (void)a1; }
void *av1_s8ac_00182390(void *a0, Av1S8AcB4U128 a1, s32 a2, f32 f0) { (void)a0; (void)a1; (void)a2; (void)f0; return NULL; }
void av1_s8ac_00183c70(void *a0) { (void)a0; }
void av1_s8ac_001847e8(void *a0, s32 a1) { (void)a0; (void)a1; }
s32 av1_s8ac_00188f80(void *a0) { (void)a0; return 0; }
void av1_s8ac_00189a38(void *a0) { (void)a0; }
void av1_s8ac_0018a0c8(void *a0) { (void)a0; }
void av1_s8ac_0018a2d0(void *a0) { (void)a0; }
void av1_s8ac_0018a918(void *a0) { (void)a0; }
void av1_s8ac_0018ee88(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s8ac_0019e330(void *a0, void *a1, Av1S8AcB2U128 a2) { (void)a0; (void)a1; (void)a2; }
void *av1_s8ac_0019f1b0(void *a0) { (void)a0; return NULL; }
void av1_s8ac_0019f570(void *a0, f32 f0, f32 f1, f32 f2, f32 f3) { (void)a0; (void)f0; (void)f1; (void)f2; (void)f3; }
f32 av1_s8ac_001ac988(void *a0) { (void)a0; return 0.0f; }
void av1_s8ac_001afe90(void *a0, f32 f0, f32 f1) { (void)a0; (void)f0; (void)f1; }
void av1_s8ac_001b3588(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s8ac_001b3750(void *a0) { (void)a0; }
void *av1_s8ac_001c1950(Av1S8AcB4U128 a0) { (void)a0; return NULL; }
s32 av1_s8ac_001e1768(void *a0) { (void)a0; return 0; }
void *av1_s8ac_0021d158(s32 sz) { (void)sz; return NULL; }
void av1_s8ac_0021d2b8(void *p) { (void)p; }
void av1_s8ac_0021d348(void *p) { (void)p; }
void *av1_s8ac_00226b80(void *a0, s32 a1) { (void)a0; (void)a1; return NULL; }
s32 av1_s8ac_00287fe0(void *a0, s32 a1, f32 f0, f32 f1) { (void)a0; (void)a1; (void)f0; (void)f1; return 0; }
s32 av1_s8ac_00288208(void *a0, void *a1, f32 f0, void *a2, f32 f1) { (void)a0; (void)a1; (void)f0; (void)a2; (void)f1; return 0; }
void av1_s8ac_00288380(void *a0, f32 f0) { (void)a0; (void)f0; }
void av1_s8ac_002883d0(void *a0, f32 f0) { (void)a0; (void)f0; }
s32 av1_s8ac_00288480(void *a0) { (void)a0; return 0; }
void *av1_s8ac_0028ff30(void *a0, void *a1) { (void)a0; (void)a1; return NULL; }
void *av1_s8ac_0029c5e0(const char *a0, void *a1, u32 a2, f32 f0) { (void)a0; (void)a1; (void)a2; (void)f0; return NULL; }
void av1_s8ac_002a8b38(void *a0) { (void)a0; }
void av1_s8ac_002a8ba0(void *a0) { (void)a0; }
void av1_s8ac_002bdf98(void *a0, void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s8ac_002bdfe0(void *a0, void *a1, f32 f0) { (void)a0; (void)a1; (void)f0; }
void *av1_s8ac_002be098(void *a0, void *a1) { (void)a0; (void)a1; return NULL; }
f32 av1_s8ac_002be0f8(void *a0, void *a1) { (void)a0; (void)a1; return 0.0f; }
f32 av1_s8ac_002be0f8_2(void *a0, void *a1) { (void)a0; (void)a1; return 0.0f; }
void *av1_s8ac_002be150(void *a0, void *a1, u8 *a2) { (void)a0; (void)a1; (void)a2; return NULL; }
void av1_s8ac_002be390(void *a0, s32 a1, const char *a2, s32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
void av1_s8ac_002be3e0(void *a0, s32 a1, const char *a2, f32 f0) { (void)a0; (void)a1; (void)a2; (void)f0; }
void av1_s8ac_002bfd60(void *a0) { (void)a0; }
s32 av1_s8ac_002c0900(void *a0, u32 *a1, const char *a2) { (void)a0; (void)a1; (void)a2; return 0; }
void av1_s8ac_002c3920(void *a0, s32 a1, void *a2, void *a3, void *a4) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; }
s32 av1_s8ac_002c4b80(void *a0, void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; return 0; }
f32 av1_s8ac_002d27d0(void *a0) { (void)a0; return 0.0f; }
void av1_s8ac_002dccf0(void *a0, s32 a1, s32 a2, s32 a3, s32 a4) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; }
s32 av1_s8ac_002dcde0(void *a0, void *a1) { (void)a0; (void)a1; return 0; }
void av1_s8ac_002de9f0(void *a0, const char *a1) { (void)a0; (void)a1; }
void av1_s8ac_002deb50(void *a0, const void *a1) { (void)a0; (void)a1; }
void *av1_s8ac_002eeab8(void *a0) { (void)a0; return NULL; }
void *av1_s8ac_0030b660(void *a0, const void *a1, void *a2) { (void)a0; (void)a1; (void)a2; return NULL; }
void av1_s8ac_0030b6b0(void *a0, const char *a1, void *a2) { (void)a0; (void)a1; (void)a2; }
void av1_s8ac_0030b700(void *a0, f32 f0) { (void)a0; (void)f0; }
void *av1_s8ac_0030bc98(void *a0) { (void)a0; return NULL; }
void av1_s8ac_0030c308(void *a0, s32 a1) { (void)a0; (void)a1; }
s32 av1_s8ac_00310d88(void *a0) { (void)a0; return 0; }
s32 av1_s8ac_00324dc0(void *a0, const char *a1) { (void)a0; (void)a1; return 0; }
void av1_s8ac_0032efd0(void *a0, f32 f0, f32 f1) { (void)a0; (void)f0; (void)f1; }
s32 av1_s8ac_0034b9a8(void *a0, void *a1, s32 a2, f32 f0, f32 f1) { (void)a0; (void)a1; (void)a2; (void)f0; (void)f1; return 0; }
void av1_s8ac_0034df28(void *a0, f32 f0) { (void)a0; (void)f0; }
void av1_s8ac_0034e1d8(void *a0) { (void)a0; }
void av1_s8ac_00355698(void *a0, s32 a1) { (void)a0; (void)a1; }
s32 av1_s8ac_00366510(void *a0, void *a1, Av1S8AcB2U128 *a2) { (void)a0; (void)a1; (void)a2; return 0; }
f32 av1_s8ac_0037cdc8(f32 f0, f32 f1) { (void)f0; (void)f1; return 0.0f; }
void av1_s8ac_00380e38(void *dst, s32 c, s32 n) { (void)dst; (void)c; (void)n; }
#else
typedef int av1_s8ac_externs_mips_dummy;
#endif
