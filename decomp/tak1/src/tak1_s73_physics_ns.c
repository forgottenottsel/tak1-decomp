#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 7.3 Engine & Physics (-O2 -G0 -fno-common -fno-schedule-insns -snas). */

#if defined(__mips__)
#define AV1_RD_S32(b, o) (*(const s32 *)((const u8 *)(b) + (o)))
#else
#include <stdint.h>
#include <string.h>
#if defined(__GNUC__) || defined(__clang__)
#define AV1_S73PH_NS_UNUSED __attribute__((unused))
#else
#define AV1_S73PH_NS_UNUSED
#endif
static inline AV1_S73PH_NS_UNUSED s32 av1_s73ph_ns_rd_s32(const void *b, s32 o) {
    s32 v = 0;
    if (b == NULL) { return 0; }
    memcpy(&v, (const u8 *)b + (s64)o, sizeof(v));
    return v;
}
#define AV1_RD_S32(b, o) av1_s73ph_ns_rd_s32((b), (o))
#endif

extern void av1_s73ph_c_0023e978_vp(void *);

/* 0x002468a8 (40B) */
void av1_s73ph_002468a8(void *self) {
    if (AV1_RD_S32(self, 0) == 2) {
        av1_s73ph_c_0023e978_vp(self);
    }
}
