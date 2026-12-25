#include "ps2_types.h"

extern s32 av1_fn_0038d758(u32 a0, void *a1, s32 a2, s32 a3, s32 t0, s32 t1);
extern u8 av1_g_0045c180[];
extern s32 av1_fn_0038b460(void *a0);
extern void av1_fn_0038b470(s32 a0);
extern void av1_fn_0038b4a0(s32 a0);
extern u8 *av1_fn_0038db78(void *a0);
extern void av1_fn_0038dc20(void *p);

struct SemaParam {
    s32 currentCount;
    s32 maxCount;
    s32 initCount;
    s32 numWaitThreads;
    u32 attr;
    u32 option;
};

struct RpcClient {
    u8 *pkt;
    s32 id;
    s32 sema;
    s32 pad0c;
    s32 f10;
    s32 pad14[4];
    s32 f24;
};

s32 func_0038DEC8(struct RpcClient *cd, s32 a1, u32 a2) {
    u8 *pkt;
    struct SemaParam sema;

    cd->f10 = 0;
    cd->f24 = 0;
    pkt = av1_fn_0038db78(av1_g_0045c180);
    if (pkt == 0) {
        return -1;
    }
    cd->pkt = pkt;
    cd->id = *(s32 *)(pkt + 0x18);
    *(s32 *)(pkt + 0x20) = a1;
    *(u8 **)(pkt + 0x14) = pkt;
    *(struct RpcClient **)(pkt + 0x1c) = cd;
    if ((a2 & 1) == 0) {
        sema.maxCount = 1;
        sema.initCount = 0;
        cd->sema = av1_fn_0038b460(&sema);
        if (cd->sema < 0) {
            av1_fn_0038dc20(pkt);
            return -3;
        }
        if (av1_fn_0038d758(0x80000009U, pkt, 0x40, 0, 0, 0) == 0) {
            av1_fn_0038dc20(pkt);
            av1_fn_0038b470(cd->sema);
            return -2;
        }
        av1_fn_0038b4a0(cd->sema);
        av1_fn_0038b470(cd->sema);
    } else {
        cd->sema = -1;
        if (av1_fn_0038d758(0x80000009U, pkt, 0x40, 0, 0, 0) == 0) {
            av1_fn_0038dc20(pkt);
            return -2;
        }
    }
    return 0;
}
