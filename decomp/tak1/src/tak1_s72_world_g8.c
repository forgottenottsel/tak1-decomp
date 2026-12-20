#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 7.2 World / Stage (-G8 -fno-common). */

#if defined(__mips__)
#define AV1_RD_PTR(b, o)      (*(u8 *const *)((const u8 *)(b) + (o)))
#define AV1_WR_U32(b, o, v)   (*(u32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_PTR32(b, o, v) (*(const void **)((u8 *)(b) + (o)) = (v))
#define AV1_PTR_ADD(b, o)     ((u8 *)(b) + (o))
#else
#include <stdint.h>
#include <string.h>
extern void av1_s72wh_ptr32_write(void *base, s32 off, const void *val);
extern u8 *av1_s72wh_ptr32_read(const void *base, s32 off);
static inline u8 *av1_s72wh_g8_ptr_add(u8 *b, s32 o) { return (b != NULL) ? (b + o) : NULL; }
static inline void av1_s72wh_g8_wr_u32(void *b, s32 o, u32 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
#define AV1_RD_PTR(b, o)      av1_s72wh_ptr32_read((b), (o))
#define AV1_WR_U32(b, o, v)   av1_s72wh_g8_wr_u32((b), (o), (v))
#define AV1_WR_PTR32(b, o, v) av1_s72wh_ptr32_write((b), (o), (v))
#define AV1_PTR_ADD(b, o)     av1_s72wh_g8_ptr_add((b), (o))
#endif

extern void *av1_s72wh_g_0042ae8c;
extern void *av1_s72wh_g_0042b988;

extern s32 av1_s72wh_c_002c6370(void *p, s32 a1, s32 a2);
extern void av1_s72wh_c_002f5558(void *p, s32 a1);
extern void *av1_s72wh_c_0034b0c8(void *p, void *q);
extern void av1_s72wh_c_0034b260(void *p, void *q, s32 flag);
extern void av1_s72wh_c_00350030(void *p, void *a, void *b);
extern void av1_s72wh_c_00350050(void *p, void *a);
extern void av1_s72wh_c_00350990(void *p, void *a);

/* 0x002de940 (100 B) */
void av1_s72wh_002de940(u8 *self, u8 *obj) {
    u8 *p;
    AV1_WR_PTR32(self, 0, obj);
    p = AV1_PTR_ADD(AV1_RD_PTR(obj, 0xa4), 0xd0);
    if (AV1_RD_PTR(self, 4) == NULL) {
        AV1_WR_PTR32(self, 4, av1_s72wh_c_0034b0c8(av1_s72wh_g_0042b988, p));
    }
    av1_s72wh_c_00350030(AV1_RD_PTR(self, 4), AV1_PTR_ADD(AV1_RD_PTR(self, 0), 0x50), AV1_PTR_ADD(AV1_RD_PTR(self, 0), 0x40));
    av1_s72wh_c_00350050(AV1_RD_PTR(self, 4), AV1_PTR_ADD(AV1_RD_PTR(self, 0), 0x80));
}

/* 0x002de9a8 (72 B) */
void av1_s72wh_002de9a8(u8 *self) {
    av1_s72wh_c_00350990(AV1_RD_PTR(self, 4), AV1_PTR_ADD(self, 8));
    if (AV1_RD_PTR(self, 4) != NULL) {
        av1_s72wh_c_0034b260(av1_s72wh_g_0042b988, AV1_RD_PTR(self, 4), 1);
    }
    AV1_WR_U32(self, 4, 0);
    AV1_WR_U32(self, 0, 0);
}

/* 0x002e7740 (68 B) */
void av1_s72wh_002e7740(u8 *self, s32 a1) {
    s32 id = av1_s72wh_c_002c6370(av1_s72wh_g_0042ae8c, a1, -1);
    av1_s72wh_c_002f5558(self, (id > -1) ? id : 0);
}
