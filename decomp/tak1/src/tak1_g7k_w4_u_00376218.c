#include "ps2_types.h"

extern void av1_fn_00376060(u32 val);
extern void av1_fn_003760c8(u32 val);

#define REG_IPU_CMD              (*(volatile u32 *)0x10002000)
#define REG_IPU_CTRL             (*(volatile s32 *)0x10002010)
#define REG_DMAC_3_IPU_FROM_MADR (*(volatile u32 *)0x1000b010)
#define REG_DMAC_3_IPU_FROM_QWC  (*(volatile u32 *)0x1000b020)
#define REG_DMAC_4_IPU_TO_MADR   (*(volatile u32 *)0x1000b410)
#define REG_DMAC_4_IPU_TO_QWC    (*(volatile u32 *)0x1000b420)
#define REG_DMAC_4_IPU_TO_TADR   (*(volatile u32 *)0x1000b430)

struct IpuReq {
    u32 madr_to;
    u32 tadr_to;
    u32 qwc_to;
    u32 chcr_to;
    u32 madr_from;
    u32 qwc_from;
    u32 chcr_from;
    u32 cmd;
};

void func_00376218(struct IpuReq *a0) {
    u32 cmd_val = a0->cmd;
    u32 ipu_cmd = cmd_val & 0x7f;
    u32 vdec = (cmd_val >> 16) & 3;
    u32 fdec = (cmd_val >> 8) & 0xf;
    u32 extra = vdec + fdec;
    u32 madr = a0->madr_to - (extra << 4);
    u32 qwc = a0->qwc_to + extra;

    if (a0->madr_from != 0 && a0->qwc_from != 0) {
        REG_DMAC_3_IPU_FROM_MADR = a0->madr_from;
        REG_DMAC_3_IPU_FROM_QWC = a0->qwc_from;
        av1_fn_00376060(a0->chcr_from | 0x100);
    }
    while (REG_IPU_CTRL < 0) {
    }
    REG_IPU_CMD = ipu_cmd;
    while (REG_IPU_CTRL < 0) {
    }
    if (madr != 0 && qwc != 0) {
        REG_DMAC_4_IPU_TO_MADR = madr;
        REG_DMAC_4_IPU_TO_TADR = a0->tadr_to;
        REG_DMAC_4_IPU_TO_QWC = qwc;
        av1_fn_003760c8(a0->chcr_to | 0x100);
    }
}
