#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 7.3 HUD / UI (-G0 -mno-split-addresses -fno-common). */

#if defined(__mips__)
#define AV1_WR_S32(b, o, v)   (*(s32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_PTR32(b, o, v) (*(const void **)((u8 *)(b) + (o)) = (v))
#else
#include <stdint.h>
#include <string.h>
extern void av1_s73wh_ptr32_write(void *base, s32 off, const void *val);
static inline void av1_s73wh_hmno_wr_s32(void *b, s32 o, s32 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
#define AV1_WR_S32(b, o, v)   av1_s73wh_hmno_wr_s32((b), (o), (v))
#define AV1_WR_PTR32(b, o, v) av1_s73wh_ptr32_write((b), (o), (v))
#endif

extern void *av1_s73wh_g_0042cf24;
extern void *av1_s73wh_c_0021ca78(s32 size, s32 align, s32 flags);

/* 0x00331060 (84 B) */
void av1_s73wh_00331060(void) {
    u8 *blk = (u8 *)av1_s73wh_c_0021ca78(0x1388, 0x10, 0);
    u8 *prev = (u8 *)av1_s73wh_g_0042cf24;
    AV1_WR_S32(blk, 0, 0x1388);
    AV1_WR_S32(blk, 4, 0xc);
    AV1_WR_PTR32(blk, 8, NULL);
    if (prev != NULL) {
        AV1_WR_PTR32(prev, 8, blk);
    }
    av1_s73wh_g_0042cf24 = blk;
}
