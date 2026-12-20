/* Derived from GCC cp/exception.cc (__start_cp_handler) (GCC 2.95 C++ runtime, built into libgcc.a), reconstructed from the retail binary.
 * Altered source version: not the original GCC source.
 * Copyright (C) Free Software Foundation, Inc.
 * SPDX-License-Identifier: GPL-2.0-or-later WITH GCC-exception-2.0
 * See THIRD_PARTY_NOTICES.md, LICENSES/GPL-2.0-or-later.txt and LICENSES/GCC-exception-2.0.txt. */
#include "ps2_types.h"
#if defined(__mips__)
#define av1_s72ph_c_00212b58_p0 av1_s72ph_c_00212b58_p0_00212b58
#endif

#if defined(__mips__)
#define AV1_RD_PTR32(b, o)    (*(u8 *const *)((const u8 *)(b) + (o)))
#define AV1_RD_S16(b, o)      (*(const s16 *)((const u8 *)(b) + (o)))
#define AV1_RD_S32(b, o)      (*(const s32 *)((const u8 *)(b) + (o)))
#define AV1_RD_U32(b, o)      (*(const u32 *)((const u8 *)(b) + (o)))
#define AV1_RD_U16(b, o)      (*(const u16 *)((const u8 *)(b) + (o)))
#define AV1_RD_U8(b, o)       (*(const u8 *)((const u8 *)(b) + (o)))
#define AV1_WR_U8(b, o, v)    (*(u8 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_S32(b, o, v)   (*(s32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_PTR32(b, o, v) (*(const void **)((u8 *)(b) + (o)) = (v))
#else
#include <string.h>
extern void av1_s72ph_ptr32_write(void *base, s32 off, const void *val);
extern void *av1_s72ph_ptr32_read(const void *base, s32 off);
static inline s16 av1_s72ph_mno_rd_s16(const void *b, s32 o) { s16 v = 0; if (b == NULL) { return 0; } memcpy(&v, (const u8 *)b + (s64)o, sizeof(v)); return v; }
static inline s32 av1_s72ph_mno_rd_s32(const void *b, s32 o) { s32 v = 0; if (b == NULL) { return 0; } memcpy(&v, (const u8 *)b + (s64)o, sizeof(v)); return v; }
static inline u16 av1_s72ph_mno_rd_u16(const void *b, s32 o) { u16 v = 0; if (b == NULL) { return 0U; } memcpy(&v, (const u8 *)b + (s64)o, sizeof(v)); return v; }
static inline u8  av1_s72ph_mno_rd_u8(const void *b, s32 o)  { if (b == NULL) { return 0U; } return *((const u8 *)b + (s64)o); }
static inline void av1_s72ph_mno_wr_u8(void *b, s32 o, u8 v) { if (b == NULL) { return; } *((u8 *)b + (s64)o) = v; }
static inline void av1_s72ph_mno_wr_s32(void *b, s32 o, s32 v) { if (b == NULL) { return; } memcpy((u8 *)b + (s64)o, &v, sizeof(v)); }
#define AV1_RD_PTR32(b, o)    ((u8 *)av1_s72ph_ptr32_read((b), (o)))
#define AV1_RD_S16(b, o)      av1_s72ph_mno_rd_s16((b), (o))
#define AV1_RD_S32(b, o)      av1_s72ph_mno_rd_s32((b), (o))
#define AV1_RD_U16(b, o)      av1_s72ph_mno_rd_u16((b), (o))
#define AV1_RD_U8(b, o)       av1_s72ph_mno_rd_u8((b), (o))
#define AV1_WR_U8(b, o, v)    av1_s72ph_mno_wr_u8((b), (o), (v))
#define AV1_WR_S32(b, o, v)   av1_s72ph_mno_wr_s32((b), (o), (v))
#define AV1_WR_PTR32(b, o, v) av1_s72ph_ptr32_write((b), (o), (v))
#endif
extern void *av1_s72ph_c_00212b58_p0(void);
/* 0x00214740 (56B) */
void *av1_s72ph_00214740(void) {
#if defined(__mips__)
    void *obj = *(void **)av1_s72ph_c_00212b58_p0();
    *(s32 *)((u8 *)obj + 0x14) = 1;
    *(s64 *)((u8 *)obj + 0x20) += 1;
    return obj;
#else
    void *slot = av1_s72ph_c_00212b58_p0();
    u8 *obj;
    s64 cur = 0;
    if (slot == NULL) {
        return NULL;
    }
    memcpy(&obj, slot, sizeof(obj));
    if (obj == NULL) {
        return NULL;
    }
    AV1_WR_S32(obj, 0x14, 1);
    memcpy(&cur, obj + 0x20, sizeof(cur));
    cur += 1;
    memcpy(obj + 0x20, &cur, sizeof(cur));
    return obj;
#endif
}
