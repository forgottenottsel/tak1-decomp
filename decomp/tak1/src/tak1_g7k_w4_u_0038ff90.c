#include "ps2_types.h"

extern u8 av1_g_0045d980[];
extern void av1_fn_0038b730(void);
extern s32 av1_fn_0038b820(void *a0, s32 a1);
extern void av1_fn_0038b860(u32 a0, u32 a1);
extern u32 av1_fn_0038b870(u32 a0);
extern void av1_fn_0038d900(void *a0, s32 a1);

struct SifCmdHeader {
    u64 psize : 8;
    u64 dsize : 24;
    u32 dest;
    u32 cid;
    u32 opt;
    s32 len;
    s32 mode;
    u8 name[0x50];
};

struct SifDmaTransfer {
    void *src;
    u32 dest;
    s32 size;
    s32 attr;
};

#define g_hdr ((struct SifCmdHeader *)av1_g_0045d980)

s32 func_0038FF90(const char *name, s32 mode) {
    struct SifDmaTransfer dma;
    u32 dest;
    s32 i;

    av1_fn_0038b730();
    dest = av1_fn_0038b870(0x80000000U);
    g_hdr->mode = mode;
    for (i = 0; name[i] != '\0'; i++) {
        g_hdr->name[i] = name[i];
    }
    g_hdr->len = i;
    g_hdr->dest = 0;
    g_hdr->cid = 0x80000003U;
    g_hdr->dsize = 0;
    g_hdr->psize = 0x68;
    dma.src = g_hdr;
    dma.dest = dest;
    dma.size = 0x68;
    dma.attr = 0x44;
    av1_fn_0038d900(g_hdr, 0x68);
    av1_fn_0038b860(4, 0x40000);
    if (av1_fn_0038b820(&dma, 1) != 0) {
        av1_fn_0038b860(4, 0x10000);
        av1_fn_0038b860(4, 0x20000);
        av1_fn_0038b860(0x80000002U, 0);
        av1_fn_0038b860(0x80000000U, 0);
        return 1;
    }
    return 0;
}
