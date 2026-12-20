#include "ps2_types.h"

#if defined(__mips__)
__extension__ typedef unsigned int qword_32b990 __attribute__((mode(TI)));
#else
typedef OpenTakVec4 qword_32b990;
#endif

struct Pkt_32b990 {
    s32 f00;
    s32 f04;
    u8 *f08;
    qword_32b990 *f0c;
    qword_32b990 *f10;
    s32 f14;
    qword_32b990 *f18;
};

extern u8 av1_s9w14s5_g_004442a8[];
extern void av1_s9w14s5_fn_002c3920(u8 *a0, s32 a1, void *a2, s32 a3, u8 *t0);
extern void av1_s9w14s5_fn_002c3a80(u8 *obj, s32 a1, s32 a2, u8 *a3, s32 t0);

s32 av1_s9w14s5_0032b990(u8 *arg0, s32 arg1, s32 arg2, qword_32b990 arg3, qword_32b990 arg4, qword_32b990 arg5, s32 arg6) {
    if (*(s32 *)(*(u8 **)(arg0 + 0xa4) + 0xfc) != 0) {
        struct Pkt_32b990 pkt;
        pkt.f00 = arg2;
        pkt.f04 = arg6;
        pkt.f08 = arg0;
        pkt.f14 = *(s32 *)(*(u8 **)(arg0 + 0xa4) + 0x78);
        pkt.f0c = &arg3;
        pkt.f10 = &arg5;
        pkt.f18 = &arg4;
        av1_s9w14s5_fn_002c3920(av1_s9w14s5_g_004442a8, 0x2000f, &pkt, arg1, arg0 + 0x200);
    }
    av1_s9w14s5_fn_002c3a80(av1_s9w14s5_g_004442a8, 0x30041, 0, arg0, arg1);
    return 1;
}
