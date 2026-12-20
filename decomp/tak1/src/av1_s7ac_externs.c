#include "ps2_types.h"
#include <string.h>

typedef struct OPENTAK_ALIGNED(16) {
    u64 lo;
    u64 hi;
} Av1S7U128;

typedef struct {
    u8 pad[0x30];
} Av1S7ActS48;

#if !defined(__mips__)

typedef struct {
    uintptr_t key;
    u32 p32;
    const void *val;
} Av1S7AcPtr32Slot;

#define AV1_S7AC_PTR32_CAP 4096U
static Av1S7AcPtr32Slot av1_s7ac_ptr32_table[AV1_S7AC_PTR32_CAP];
static u32 av1_s7ac_ptr32_cursor = 0U;

static void av1_s7ac_ptr32_put(uintptr_t key, u32 p32, const void *val) {
    u32 idx = (u32)((key >> 2) ^ (key >> 14)) & (AV1_S7AC_PTR32_CAP - 1U);
    u32 probe;
    for (probe = 0U; probe < AV1_S7AC_PTR32_CAP; probe++) {
        u32 slot = (idx + probe) & (AV1_S7AC_PTR32_CAP - 1U);
        if (av1_s7ac_ptr32_table[slot].key == key || av1_s7ac_ptr32_table[slot].key == 0U) {
            av1_s7ac_ptr32_table[slot].key = key;
            av1_s7ac_ptr32_table[slot].p32 = p32;
            av1_s7ac_ptr32_table[slot].val = val;
            return;
        }
    }
    {
        u32 slot = av1_s7ac_ptr32_cursor & (AV1_S7AC_PTR32_CAP - 1U);
        av1_s7ac_ptr32_cursor++;
        av1_s7ac_ptr32_table[slot].key = key;
        av1_s7ac_ptr32_table[slot].p32 = p32;
        av1_s7ac_ptr32_table[slot].val = val;
    }
}

static int av1_s7ac_ptr32_lookup(const void *base, s32 off, void **out_val, u32 *out_raw32) {
    const u8 *src = (const u8 *)base + (s64)off;
    uintptr_t key = (uintptr_t)src;
    u32 raw32 = 0U;
    u32 idx = (u32)((key >> 2) ^ (key >> 14)) & (AV1_S7AC_PTR32_CAP - 1U);
    u32 probe;
    memcpy(&raw32, src, sizeof(raw32));
    *out_raw32 = raw32;
    for (probe = 0U; probe < AV1_S7AC_PTR32_CAP; probe++) {
        u32 slot = (idx + probe) & (AV1_S7AC_PTR32_CAP - 1U);
        if (av1_s7ac_ptr32_table[slot].key == key) {
            if (av1_s7ac_ptr32_table[slot].p32 == raw32) {
                *out_val = (void *)(uintptr_t)av1_s7ac_ptr32_table[slot].val;
                return 1;
            }
            break;
        }
        if (av1_s7ac_ptr32_table[slot].key == 0U) {
            break;
        }
    }
    return 0;
}

void av1_s7ac_ptr32_write(void *base, s32 off, const void *val);
void *av1_s7ac_ptr32_read(const void *base, s32 off);
void *av1_s7ac_ptr_read(const void *base, s32 off);

void av1_s7ac_ptr32_write(void *base, s32 off, const void *val) {
    u8 *dst;
    u32 p32;
    if (base == NULL) {
        return;
    }
    dst = (u8 *)base + (s64)off;
    p32 = (u32)(uintptr_t)val;
    memcpy(dst, &p32, sizeof(p32));
    av1_s7ac_ptr32_put((uintptr_t)dst, p32, val);
}

void *av1_s7ac_ptr32_read(const void *base, s32 off) {
    void *v = NULL;
    u32 raw32 = 0U;
    if (base == NULL) {
        return NULL;
    }
    if (av1_s7ac_ptr32_lookup(base, off, &v, &raw32)) {
        return v;
    }
    return (void *)(uintptr_t)raw32;
}

void *av1_s7ac_ptr_read(const void *base, s32 off) {
    void *v = NULL;
    u32 raw32 = 0U;
    if (base == NULL) {
        return NULL;
    }
    if (av1_s7ac_ptr32_lookup(base, off, &v, &raw32)) {
        return v;
    }
    if (raw32 == 0U) {
        return NULL;
    }
    memcpy(&v, (const u8 *)base + (s64)off, sizeof(v));
    return v;
}

void av1_s7ac_00100240(void *a0) {
    (void)a0;
}
void av1_s7ac_0011db60(void) {
}
void av1_s7ac_001203b0(void *a0, void *a1, void *a2, b32 a3, b32 a4) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
}
s32 av1_s7ac_00122c08(void *a0, s32 a1, s32 a2) {
    (void)a0;
    (void)a1;
    (void)a2;
    return 0;
}
void av1_s7ac_00122c08_v(void) {
}
void av1_s7ac_0012e2b8(void *a0, void *a1) {
    (void)a0;
    (void)a1;
}
void *av1_s7ac_0014fc30(void *a0) {
    (void)a0;
    return NULL;
}
void *av1_s7ac_001513d8(void *a0, void *a1, u32 a2, s32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return NULL;
}
void *av1_s7ac_00151640(void *a0, s32 a1) {
    (void)a0;
    (void)a1;
    return NULL;
}
void *av1_s7ac_00151690(void *a0, s32 a1) {
    (void)a0;
    (void)a1;
    return NULL;
}
void av1_s7ac_001521e8(void *a0, void *a1) {
    (void)a0;
    (void)a1;
}
void av1_s7ac_001584a8(void *a0, void *a1, s32 a2, f32 f0) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)f0;
}
s32 av1_s7ac_001604e8(void *a0, void *a1, void *a2, s32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return 0;
}
void av1_s7ac_00182e08(void *a0) {
    (void)a0;
}
void av1_s7ac_00183548(void *a0, s32 a1, f32 f) {
    (void)a0;
    (void)a1;
    (void)f;
}
void av1_s7ac_001847e8(void *a0, s32 a1) {
    (void)a0;
    (void)a1;
}
s32 av1_s7ac_00187cc8(void *a0) {
    (void)a0;
    return 0;
}
void av1_s7ac_0018cc78(void *a0, u32 a1, s32 a2, s32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
}
void av1_s7ac_0018cdd8(void *a0, void *a1, void *a2) {
    (void)a0;
    (void)a1;
    (void)a2;
}
void *av1_s7ac_0018dfb0(void *a0, void *a1, void *a2, void *a3, s32 a4, f32 f0) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)f0;
    return NULL;
}
void *av1_s7ac_0018e160(void *a0, void *a1, void *a2) {
    (void)a0;
    (void)a1;
    (void)a2;
    return NULL;
}
void *av1_s7ac_0018e1c0(void *a0, void *a1, void *a2, void *a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return NULL;
}
void av1_s7ac_0018f860(void *a0, void *a1, void *a2, void *a3, void *a4) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
}
void av1_s7ac_00193c00(void *a0) {
    (void)a0;
}
void av1_s7ac_0019b9c8(void *a0) {
    (void)a0;
}
s32 av1_s7ac_0019ca90(void *a0, void *a1, f32 *a2, f32 *a3, f32 *a4) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    return 0;
}
u32 av1_s7ac_0019ef80(void *a0) {
    (void)a0;
    return 0;
}
void av1_s7ac_0019ef80_v(void) {
}
void av1_s7ac_0019ef88(void *a0) {
    (void)a0;
}
void av1_s7ac_001a04d0(void *a0) {
    (void)a0;
}
void av1_s7ac_001a07a8(void *a0) {
    (void)a0;
}
void av1_s7ac_001a07f8(void *a0) {
    (void)a0;
}
void av1_s7ac_001a0e98(void *a0) {
    (void)a0;
}
void av1_s7ac_001a0f78(void *a0) {
    (void)a0;
}
s32 av1_s7ac_001a4ca0(void *a0) {
    (void)a0;
    return 0;
}
void av1_s7ac_001a4ca0_v(void) {
}
void av1_s7ac_001ac838(void *a0, Av1S7U128 a1, void *a2) {
    (void)a0;
    (void)a1;
    (void)a2;
}
void av1_s7ac_001b28d0(void *a0, void *a1) {
    (void)a0;
    (void)a1;
}
void av1_s7ac_001b28e0(void *a0, void *a1) {
    (void)a0;
    (void)a1;
}
void av1_s7ac_001b3fc0(void *a0) {
    (void)a0;
}
s32 av1_s7ac_001b4a68(void *a0, void *a1, f32 f0, f32 f1, f32 f2) {
    (void)a0;
    (void)a1;
    (void)f0;
    (void)f1;
    (void)f2;
    return 0;
}
void av1_s7ac_001b5000(void *a0, void *a1, f32 f1) {
    (void)a0;
    (void)a1;
    (void)f1;
}
void av1_s7ac_001b50a0(void *a0) {
    (void)a0;
}
void av1_s7ac_001b9458(void *a0, void *a1) {
    (void)a0;
    (void)a1;
}
void av1_s7ac_001b97d0(void *a0) {
    (void)a0;
}
void av1_s7ac_001b9cb0(void *a0, f32 f) {
    (void)a0;
    (void)f;
}
void av1_s7ac_001ba828(u8 *a0, s32 a1) {
    (void)a0;
    (void)a1;
}
f32 av1_s7ac_001be1b8(void *a0, void *a1) {
    (void)a0;
    (void)a1;
    return 0.0f;
}
void av1_s7ac_001be1d8(void *a0, void *a1, s32 a2, s32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
}
s32 av1_s7ac_001be230(void *a0, void *a1, s32 a2) {
    (void)a0;
    (void)a1;
    (void)a2;
    return 0;
}
void av1_s7ac_001c02a8(void *a0, void *a1, s32 a2, f32 f0) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)f0;
}
void av1_s7ac_001c19a0(void *a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
}
void av1_s7ac_001c21a8(void *a0, s32 a1) {
    (void)a0;
    (void)a1;
}
void av1_s7ac_001c2620(void *a0, void *a1, f32 a2) {
    (void)a0;
    (void)a1;
    (void)a2;
}
s32 av1_s7ac_001c2978(void *a0) {
    (void)a0;
    return 0;
}
void av1_s7ac_001c2a50(void *a0, s32 *a1, s32 *a2) {
    (void)a0;
    (void)a1;
    (void)a2;
}
void av1_s7ac_001c2bf8(void *a0, s32 a1) {
    (void)a0;
    (void)a1;
}
void av1_s7ac_001c34d0(void *a0) {
    (void)a0;
}
s32 av1_s7ac_001c3dc0(void *a0, s32 a1) {
    (void)a0;
    (void)a1;
    return 0;
}
void av1_s7ac_001c4750(void *a0, s32 a1, s32 a2, s32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
}
void av1_s7ac_001c57b0(void *a0, s32 a1) {
    (void)a0;
    (void)a1;
}
void av1_s7ac_001c5ec0(void *a0) {
    (void)a0;
}
void av1_s7ac_001c7128(void *a0, s32 a1) {
    (void)a0;
    (void)a1;
}
void av1_s7ac_001c93f0(void *a0, s32 a1) {
    (void)a0;
    (void)a1;
}
void av1_s7ac_001caac0(void *a0) {
    (void)a0;
}
s32 av1_s7ac_001d2de8(void *a0) {
    (void)a0;
    return 0;
}
void av1_s7ac_001d30b8(void *a0) {
    (void)a0;
}
void av1_s7ac_001d4e70(void *a0) {
    (void)a0;
}
void av1_s7ac_001d6770(void *a0) {
    (void)a0;
}
void av1_s7ac_001dc628(void *a0) {
    (void)a0;
}
void av1_s7ac_001e5b30(void *a0, s32 a1) {
    (void)a0;
    (void)a1;
}
void av1_s7ac_001e5fb0(void *a0) {
    (void)a0;
}
void av1_s7ac_001e62a8(void *a0) {
    (void)a0;
}
void av1_s7ac_001eb0c0(void *a0, f32 f) {
    (void)a0;
    (void)f;
}
void av1_s7ac_001eb498(void *a0) {
    (void)a0;
}
s32 av1_s7ac_001f19c0(void *a0) {
    (void)a0;
    return 0;
}
void av1_s7ac_001f2098(void *a0) {
    (void)a0;
}
void av1_s7ac_001f22e8(void *a0) {
    (void)a0;
}
void av1_s7ac_001f2348_3f(void *a0, f32 f0, f32 f1, f32 f2) {
    (void)a0;
    (void)f0;
    (void)f1;
    (void)f2;
}
void av1_s7ac_001f4060(void *a0, void *a1) {
    (void)a0;
    (void)a1;
}
void av1_s7ac_001f40b0(void *a0, void *a1) {
    (void)a0;
    (void)a1;
}
void av1_s7ac_001f5710(void *a0) {
    (void)a0;
}
void av1_s7ac_001f5a50(void *a0) {
    (void)a0;
}
void av1_s7ac_001f6818(void *a0) {
    (void)a0;
}
void av1_s7ac_001f8650(void *a0, s32 a1) {
    (void)a0;
    (void)a1;
}
void av1_s7ac_001fc760(void *a0) {
    (void)a0;
}
void av1_s7ac_001fc7a0(void *a0) {
    (void)a0;
}
void av1_s7ac_001fdfe0(void *a0) {
    (void)a0;
}
void av1_s7ac_00200138(void *a0, s32 a1) {
    (void)a0;
    (void)a1;
}
void av1_s7ac_002059f0(void) {
}
s32 av1_s7ac_00207848(void *a0) {
    (void)a0;
    return 0;
}
void av1_s7ac_00207af8(void *a0, s32 a1) {
    (void)a0;
    (void)a1;
}
void av1_s7ac_002083b8(void *a0) {
    (void)a0;
}
void av1_s7ac_0020e380(void *a0, s32 a1) {
    (void)a0;
    (void)a1;
}
u8 *av1_s7ac_0020e9c8(void *a0) {
    (void)a0;
    return NULL;
}
void av1_s7ac_002174f0(void *a0, void *a1) {
    (void)a0;
    (void)a1;
}
void av1_s7ac_0021d098(void *a0) {
    (void)a0;
}
void *av1_s7ac_0021d158(s32 a0) {
    (void)a0;
    return NULL;
}
void *av1_s7ac_0021d208(s32 a0) {
    (void)a0;
    return NULL;
}
void av1_s7ac_0021d2b8(void *a0) {
    (void)a0;
}
void av1_s7ac_0021d348(void *a0) {
    (void)a0;
}
void *av1_s7ac_0021f688(void (*a0)(void), s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    return NULL;
}
void av1_s7ac_0021fd58(s32 a0, s32 a1) {
    (void)a0;
    (void)a1;
}
void *av1_s7ac_00226b30(void *a0, s32 a1) {
    (void)a0;
    (void)a1;
    return NULL;
}
void *av1_s7ac_00226b80(void *a0, s32 a1) {
    (void)a0;
    (void)a1;
    return NULL;
}
void av1_s7ac_002271f8(void *a0, f32 a1) {
    (void)a0;
    (void)a1;
}
void av1_s7ac_00227370(u32 a0, f32 f0, f32 f1, f32 f2) {
    (void)a0;
    (void)f0;
    (void)f1;
    (void)f2;
}
void av1_s7ac_00252e90(void *a0, u16 a1) {
    (void)a0;
    (void)a1;
}
void av1_s7ac_00287fe0(void *a0, void *a1, f32 f0, f32 f1) {
    (void)a0;
    (void)a1;
    (void)f0;
    (void)f1;
}
void av1_s7ac_00287fe0_out(void *a0, void **a1, f32 f0, f32 f1) {
    (void)a0;
    (void)a1;
    (void)f0;
    (void)f1;
}
void av1_s7ac_002880b0(void *a0, void *a1, s32 a2, s32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
}
void av1_s7ac_00288208(void *a0, void *a1, void **a2, f32 f0, f32 f1) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)f0;
    (void)f1;
}
void av1_s7ac_00288230(void *a0, Av1S7U128 a1, s32 a2) {
    (void)a0;
    (void)a1;
    (void)a2;
}
s32 av1_s7ac_00288340(void *a0) {
    (void)a0;
    return 0;
}
void av1_s7ac_002883d0(void *a0, f32 f0) {
    (void)a0;
    (void)f0;
}
void *av1_s7ac_00288480(void *a0) {
    (void)a0;
    return NULL;
}
void av1_s7ac_002889b0(void *a0) {
    (void)a0;
}
void av1_s7ac_0028b240(void *a0) {
    (void)a0;
}
void av1_s7ac_0028e3b0(void *a0) {
    (void)a0;
}
void av1_s7ac_0028eed8(void *a0, s32 a1) {
    (void)a0;
    (void)a1;
}
void *av1_s7ac_00298c70(void *a0, void *a1) {
    (void)a0;
    (void)a1;
    return NULL;
}
void av1_s7ac_0029cf08(void *a0) {
    (void)a0;
}
void av1_s7ac_002a2f48(void *a0, void *a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, f32 f0, f32 f1, f32 f2, f32 f3, s32 s8) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    (void)f0;
    (void)f1;
    (void)f2;
    (void)f3;
    (void)s8;
}
void *av1_s7ac_002a8610(void *a0, void *a1, void *a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    (void)a8;
    return NULL;
}
void av1_s7ac_002a8b38(void *a0) {
    (void)a0;
}
void av1_s7ac_002a8ba0(void *a0) {
    (void)a0;
}
void av1_s7ac_002aa0b8(void *a0) {
    (void)a0;
}
void av1_s7ac_002ae948(void *a0, s32 a1) {
    (void)a0;
    (void)a1;
}
void av1_s7ac_002b7bf8(void *a0) {
    (void)a0;
}
void av1_s7ac_002b7c70(void *a0, s32 a1) {
    (void)a0;
    (void)a1;
}
void av1_s7ac_002b8610(void *a0, s32 a1) {
    (void)a0;
    (void)a1;
}
void *av1_s7ac_002b8c28(void *a0) {
    (void)a0;
    return NULL;
}
void av1_s7ac_002bdf98(void *a0, void *a1, void *a2) {
    (void)a0;
    (void)a1;
    (void)a2;
}
void av1_s7ac_002bdf98_i(void *a0, void *a1, s32 a2) {
    (void)a0;
    (void)a1;
    (void)a2;
}
void av1_s7ac_002bdfe0(void *a0, void *a1, f32 f) {
    (void)a0;
    (void)a1;
    (void)f;
}
void *av1_s7ac_002be098(void *a0, void *a1) {
    (void)a0;
    (void)a1;
    return NULL;
}
f32 av1_s7ac_002be0f8(void *a0, void *a1) {
    (void)a0;
    (void)a1;
    return 0.0f;
}
void *av1_s7ac_002be150(void *a0, void *a1, u8 *a2) {
    (void)a0;
    (void)a1;
    (void)a2;
    return NULL;
}
void av1_s7ac_002be390(void *a0, s32 a1, void *a2, void *a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
}
void av1_s7ac_002be3e0(void *a0, s32 a1, void *a2, f32 f0) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)f0;
}
s32 av1_s7ac_002be8c8(void *a0, s32 a1) {
    (void)a0;
    (void)a1;
    return 0;
}
void av1_s7ac_002c03d0(void *a0) {
    (void)a0;
}
void av1_s7ac_002c2fd8(void *a0, s32 a1) {
    (void)a0;
    (void)a1;
}
void av1_s7ac_002c3028(void *a0, s32 a1, f32 a2, s32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
}
void av1_s7ac_002c31d8(void *a0, s32 a1, u32 a2, f32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
}
void av1_s7ac_002c3688(void *a0, s32 a1) {
    (void)a0;
    (void)a1;
}
void av1_s7ac_002c3920(void *a0, s32 a1, void *a2, void *a3, s32 a4) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
}
void av1_s7ac_002c4d70(void *a0, void *a1) {
    (void)a0;
    (void)a1;
}
void *av1_s7ac_002d2be0(void) {
    return NULL;
}
void *av1_s7ac_002d2d98(void *a0, void *a1) {
    (void)a0;
    (void)a1;
    return NULL;
}
void *av1_s7ac_002d2fc8(void *a0, void *a1, void *a2) {
    (void)a0;
    (void)a1;
    (void)a2;
    return NULL;
}
void av1_s7ac_002db908(void *a0) {
    (void)a0;
}
void av1_s7ac_002db940(void *a0) {
    (void)a0;
}
void av1_s7ac_002dccf0(void *a0, s32 a1, s32 a2, s32 a3, s32 a4) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
}
void av1_s7ac_002dcd88(void *a0, void *a1, u8 *a2) {
    (void)a0;
    (void)a1;
    (void)a2;
}
u8 *av1_s7ac_002dcdb8(void *a0, u32 a1) {
    (void)a0;
    (void)a1;
    return NULL;
}
void av1_s7ac_002dd0b8(void *a0, u32 a1, s32 a2) {
    (void)a0;
    (void)a1;
    (void)a2;
}
Av1S7U128 av1_s7ac_002dd198(void *a0, u32 a1) {
    (void)a0;
    (void)a1;
    Av1S7U128 z = {0ULL, 0ULL};
    return z;
}
Av1S7U128 av1_s7ac_002dd218(void *a0, u32 a1) {
    (void)a0;
    (void)a1;
    Av1S7U128 z = {0ULL, 0ULL};
    return z;
}
void av1_s7ac_002ee030(void *a0, void *a1) {
    (void)a0;
    (void)a1;
}
void av1_s7ac_002eea88(void *a0, s32 a1) {
    (void)a0;
    (void)a1;
}
void av1_s7ac_002eff58(void *a0) {
    (void)a0;
}
void av1_s7ac_002fece0(void *a0) {
    (void)a0;
}
s32 av1_s7ac_002fed30(void *a0) {
    (void)a0;
    return 0;
}
void av1_s7ac_0030b660(void) {
}
void *av1_s7ac_0030b660_p(void *a0, void *a1, s32 a2) {
    (void)a0;
    (void)a1;
    (void)a2;
    return NULL;
}
void av1_s7ac_0030b688(void *a0, s32 a1) {
    (void)a0;
    (void)a1;
}
void av1_s7ac_0030ba40(void *a0) {
    (void)a0;
}
void av1_s7ac_0030ba48(void *a0, void *a1) {
    (void)a0;
    (void)a1;
}
void *av1_s7ac_0030ba50(void *a0, void *a1, void *a2) {
    (void)a0;
    (void)a1;
    (void)a2;
    return NULL;
}
void av1_s7ac_0030d438(void *a0, void *a1, s32 a2) {
    (void)a0;
    (void)a1;
    (void)a2;
}
void av1_s7ac_00323bf0(void *a0) {
    (void)a0;
}
void av1_s7ac_00324cb8(void *a0, void *a1) {
    (void)a0;
    (void)a1;
}
void av1_s7ac_0032ba48(void *a0, void *a1, void *a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
}
void av1_s7ac_0032ee80(void *a0) {
    (void)a0;
}
void av1_s7ac_0032f068(void *a0, s32 a1) {
    (void)a0;
    (void)a1;
}
void av1_s7ac_0033f4a0(void *a0, s32 a1) {
    (void)a0;
    (void)a1;
}
void av1_s7ac_0033f990(void *a0) {
    (void)a0;
}
void av1_s7ac_00340e98(void *a0) {
    (void)a0;
}
void av1_s7ac_00340f10(void *a0) {
    (void)a0;
}
void av1_s7ac_00343ab0(void *a0, s32 a1) {
    (void)a0;
    (void)a1;
}
void av1_s7ac_00380e38(void *a0, s32 a1, s32 a2) {
    (void)a0;
    (void)a1;
    (void)a2;
}
s32 av1_s7ac_00385298(const char *a0, const char *a1) {
    (void)a0;
    (void)a1;
    return 0;
}
s32 av1_s7ac_a_002be150_i(void *a0, void *a1, u8 *a2) {
    (void)a0;
    (void)a1;
    (void)a2;
    return 0;
}
void av1_s7ac_c_00288480_v(void *a0) {
    (void)a0;
}
f32 av1_s7ac_c_002be0f8_pi(void *a0, s32 a1) {
    (void)a0;
    (void)a1;
    return 0.0f;
}
s32 av1_s7ac_c_002be150_pi(void *a0, s32 a1, u8 *a2) {
    (void)a0;
    (void)a1;
    (void)a2;
    return 0;
}
void *av1_s7ac_c_002d2fc8_ppi(void *a0, void *a1, s32 a2) {
    (void)a0;
    (void)a1;
    (void)a2;
    return NULL;
}
void av1_s7ac_c_00380e38_iu(void *a0, s32 a1, u32 a2) {
    (void)a0;
    (void)a1;
    (void)a2;
}
void av1_s7ac_fn_0018d2e8(void) {
}
u8 av1_s7ac_g_00423ff8[4096] = {0};
u8 av1_s7ac_g_004240d8[4096] = {0};
u8 av1_s7ac_g_00425360[4096] = {0};
u8 av1_s7ac_g_00425460[4096] = {0};
u32 av1_s7ac_g_0042820c = 0;
void *av1_s7ac_g_0042ad84 = NULL;
s32 av1_s7ac_g_0042c820 = 0;
s32 av1_s7ac_g_0042c824 = 0;
s32 av1_s7ac_g_0042c860 = 0;
s32 av1_s7ac_g_0042c864 = 0;
u8 av1_s7ac_g_0042c980[4096] = {0};
u8 av1_s7ac_g_0042cf10[4096] = {0};
void *av1_s7ac_g_004338cc = NULL;
u8 av1_s7ac_g_004442a8[4096] = {0};
u8 av1_s7ac_g_00444350[4096] = {0};
Av1S7U128 av1_s7ac_g_700023c0 = {0ULL, 0ULL};
Av1S7ActS48 av1_s7ac_gt_003f9db0[64] = {{ {0} }};
u8 av1_s7ac_str_003fb770[4096] = {0};
u8 av1_s7ac_str_003fb8a0[4096] = {0};
u8 av1_s7ac_str_003fbf58[4096] = {0};
u8 av1_s7ac_str_003fbf80[4096] = {0};
u8 av1_s7ac_str_003fbf98[4096] = {0};
u8 av1_s7ac_str_003fbfb0[4096] = {0};
u8 av1_s7ac_str_00421d50[4096] = {0};
u8 av1_s7ac_str_004226f0[4096] = {0};
u8 av1_s7ac_str_00425808[4096] = {0};
u8 av1_s7ac_str_00425970[4096] = {0};
u8 av1_s7ac_str_00425a30[4096] = {0};
u8 av1_s7ac_str_00425a40[4096] = {0};
u8 av1_s7ac_str_00425a50[4096] = {0};
u8 av1_s7ac_str_00425a60[4096] = {0};
u8 av1_s7ac_str_00425a70[4096] = {0};
u8 av1_s7ac_str_00425a80[4096] = {0};
u8 av1_s7ac_str_00426178[4096] = {0};
u8 av1_s7ac_vt_004001c0[4096] = {0};
u8 av1_s7ac_vt_004001e0[4096] = {0};
u8 av1_s7ac_vt_00400288[4096] = {0};
u8 av1_s7ac_vt_00400df8[4096] = {0};
u8 av1_s7ac_vt_00401380[4096] = {0};
u8 av1_s7ac_vt_004013a8[4096] = {0};
u8 av1_s7ac_vt_004013c8[4096] = {0};
u8 av1_s7ac_vt_00401470[4096] = {0};
u8 av1_s7ac_vt_004017d8[4096] = {0};
u8 av1_s7ac_vt_00402fe0[4096] = {0};
u8 av1_s7ac_vt_004030d0[4096] = {0};
u8 av1_s7ac_vt_004030f0[4096] = {0};
u8 av1_s7ac_vt_00403450[4096] = {0};
u8 av1_s7ac_vt_00403570[4096] = {0};
u8 av1_s7ac_vt_00403b38[4096] = {0};
u8 av1_s7ac_vt_00403cd8[4096] = {0};
u8 av1_s7ac_vt_00404108[4096] = {0};
u8 av1_s7ac_vt_00404360[4096] = {0};
u8 av1_s7ac_vt_004043a0[4096] = {0};
u8 av1_s7ac_vt_00408da8[4096] = {0};
u8 av1_s7ac_vt_00408eb0[4096] = {0};
u8 av1_s7ac_vt_0040ab30[4096] = {0};
u8 av1_s7ac_vt_0040d028[4096] = {0};
u8 av1_s7ac_vt_0040d0b8[4096] = {0};

#endif
