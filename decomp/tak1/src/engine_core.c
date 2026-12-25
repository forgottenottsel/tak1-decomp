#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* Byte-matched Tak 1 (SLUS-20519) multi-block & relocated engine/SDK functions. */

/* --- Hardware MMIO abstraction (PS2 MIPS direct register vs host clean-room shim) --- */
#if defined(__mips__)
#define AV1_IPU_CTRL_REG (*(volatile u32 *)0x10002010U)
#define AV1_IPU_BP_REG   (*(volatile u32 *)0x10002020U)
#else
extern volatile u32 av1_host_ipu_ctrl;
extern volatile u32 av1_host_ipu_bp;
#define AV1_IPU_CTRL_REG av1_host_ipu_ctrl
#define AV1_IPU_BP_REG   av1_host_ipu_bp
#endif

/* --- Renderer3 tint helpers (0x002a0298, 0x00397cf0) --- */
extern u8 av1_r3_tint_dirty_00441354[16];
extern f32 av1_r3_tint_scale_00441350[4];

void av1_r3_clear_tint_dirty_002A0298(void) {
    av1_r3_tint_dirty_00441354[0] = 0U;
}

void av1_r3_get_tint_00397CF0(u8 *out_dirty, f32 *out_scale) {
    if (out_dirty != NULL) {
        *out_dirty = av1_r3_tint_dirty_00441354[0];
    }
    if (out_scale != NULL) {
        *out_scale = av1_r3_tint_scale_00441350[0];
    }
}

/* --- Avalanche vtable slot release (0x0011ecc8) --- */
typedef struct Av1VtableSlot {
    s16 delta;
    s16 pad2;
    s32 fn;
} Av1VtableSlot;

typedef struct Av1VtableObj {
    u8 pad0[0x1a0];
    s32 vptr; /* const u8 * */
} Av1VtableObj;

extern Av1VtableObj *av1_slot_0_00421524;
extern Av1VtableObj *av1_slot_1_00421528;
extern Av1VtableObj *av1_slot_2_0042152C;
extern Av1VtableObj *av1_slot_3_00421530;
extern Av1VtableObj *av1_slot_4_00421534;
extern Av1VtableObj *av1_slot_5_00421538;

void av1_slots_release_0011ECC8(void) {
    const Av1VtableSlot *vt;
    if (av1_slot_0_00421524 != NULL) {
        vt = (const Av1VtableSlot *)(((const u8 *)PS2_PTR(av1_slot_0_00421524->vptr)) + 8);
        PS2_CALLFN(void, (void *self, s32 arg), vt->fn)((u8 *)av1_slot_0_00421524 + vt->delta, 3);
    }
    if (av1_slot_1_00421528 != NULL) {
        vt = (const Av1VtableSlot *)(((const u8 *)PS2_PTR(av1_slot_1_00421528->vptr)) + 8);
        PS2_CALLFN(void, (void *self, s32 arg), vt->fn)((u8 *)av1_slot_1_00421528 + vt->delta, 3);
    }
    if (av1_slot_2_0042152C != NULL) {
        vt = (const Av1VtableSlot *)(((const u8 *)PS2_PTR(av1_slot_2_0042152C->vptr)) + 8);
        PS2_CALLFN(void, (void *self, s32 arg), vt->fn)((u8 *)av1_slot_2_0042152C + vt->delta, 3);
    }
    if (av1_slot_5_00421538 != NULL) {
        vt = (const Av1VtableSlot *)(((const u8 *)PS2_PTR(av1_slot_5_00421538->vptr)) + 8);
        PS2_CALLFN(void, (void *self, s32 arg), vt->fn)((u8 *)av1_slot_5_00421538 + vt->delta, 3);
    }
    if (av1_slot_3_00421530 != NULL) {
        vt = (const Av1VtableSlot *)(((const u8 *)PS2_PTR(av1_slot_3_00421530->vptr)) + 8);
        PS2_CALLFN(void, (void *self, s32 arg), vt->fn)((u8 *)av1_slot_3_00421530 + vt->delta, 3);
    }
    if (av1_slot_4_00421534 != NULL) {
        vt = (const Av1VtableSlot *)(((const u8 *)PS2_PTR(av1_slot_4_00421534->vptr)) + 8);
        PS2_CALLFN(void, (void *self, s32 arg), vt->fn)((u8 *)av1_slot_4_00421534 + vt->delta, 3);
    }
    av1_slot_0_00421524 = NULL;
    av1_slot_1_00421528 = NULL;
    av1_slot_2_0042152C = NULL;
    av1_slot_5_00421538 = NULL;
    av1_slot_3_00421530 = NULL;
    av1_slot_4_00421534 = NULL;
}

/* --- PS2 GS texture dimension/PSM decoder (0x0025c9a0) --- */
typedef struct Av1TexEntry {
    u8 pad0[0x20];
    u64 flags;
    u8 pad28[0x58];
} Av1TexEntry;

extern Av1TexEntry *av1_tex_table_00428B10;

u32 av1_gfx_decode_psm_bpp_0025C9A0(u16 id) {
    switch (av1_tex_table_00428B10[id].flags & 0x3c0000000ULL) {
        case 0x000000000ULL: return 1U;
        case 0x040000000ULL: return 2U;
        case 0x080000000ULL: return 4U;
        case 0x0c0000000ULL: return 8U;
        case 0x100000000ULL: return 16U;
        case 0x140000000ULL: return 32U;
        case 0x180000000ULL: return 64U;
        case 0x1c0000000ULL: return 128U;
        case 0x200000000ULL: return 256U;
        case 0x240000000ULL: return 512U;
        case 0x280000000ULL: return 1024U;
        case 0x2c0000000ULL: return 2048U;
        case 0x300000000ULL: return 4096U;
        default: return 0U;
    }
}

/* --- MPEG / IPU subsystem (0x0036f010..0x00374d38) --- */
typedef struct Av1MpegInner {
    s32 f00;
    s32 f04;
    s32 f08;
    u8 pad0c[0x74];
    s32 f80;
    u8 pad84[0x28];
    s32 fac;
    u8 padb0[0x2c];
    s32 max_w;
    s32 max_h;
    s32 max_mbs;
    u8 pade8[0x10];
    s32 f0f8;
    u8 padfc[0x1c];
    s32 f118;
    s32 err;
    u8 pad120[0xc];
    s32 f12c;
    u8 pad130[0x14];
    s32 f144;
    s32 f148;
    s32 f14c;
    s32 f150;
    u8 pad154[0x20];
    s32 f174;
    u8 pad178[0x38];
    s32 f1b0;
    s32 f1b4;
    s32 f1b8;
    s32 f1bc;
    s32 f1c0;
    s32 f1c4;
    s32 f1c8;
    s32 f1cc;
    s32 f1d0;
    s32 f1d4;
    s32 f1d8;
    s32 f1dc;
    s32 f1e0;
    s32 f1e4;
    u8 pad1e8[0x670];
    s32 f858;
} Av1MpegInner;

typedef struct Av1MpegOuter {
    u8 pad0[0x8];
    s32 f08;
    u8 pad0c[0x34];
    s32 inner; /* Av1MpegInner * */
} Av1MpegOuter;

typedef struct Av1MpegDim {
    s32 pad0;
    s32 w;
    s32 h;
    s32 mb_w;
    s32 mb_h;
} Av1MpegDim;

extern const char av1_rodata_0041D7B8[32];
extern const char av1_rodata_0041DA98[40];
extern const char av1_rodata_0041DAC0[32];
extern const char av1_rodata_0041DC18[41];

extern void av1_sub_00375F40(void *ctx, s32 nbits);
extern s32 av1_sub_00375E88(void *ctx, s32 nbits);
extern void av1_sub_00370100(Av1MpegInner *inner);
extern void av1_sub_00370010(Av1MpegInner *inner);
extern void av1_mpeg_error_00370208(Av1MpegInner *ctx, const char *msg);
extern void av1_mpeg_warn_003701D0(Av1MpegInner *ctx, const char *fmt, u32 val);
extern s32 av1_mpeg_get_mb_addr_inc_00372B38(Av1MpegInner *ctx);
extern u32 av1_mpeg_show_bits_00373C50(Av1MpegInner *ctx, s32 bits);
extern void av1_mpeg_skip_bits_00373D58(Av1MpegInner *ctx, s32 bits);
extern s32 av1_mpeg_get_bits_00373E48(Av1MpegInner *ctx, s32 nbits);
extern void av1_mpeg_next_start_code_00373F98(Av1MpegInner *ctx);
extern s32 av1_mpeg_quant_matrix_ext_00374018(Av1MpegInner *ctx);
extern void av1_sub_00374570(Av1MpegInner *ctx);
extern void av1_mpeg_wait_ipu_00373980(Av1MpegInner *ctx);
extern void av1_sub_0036FA70(s32 handle);
extern void av1_mpeg_setup_mb_00375200(Av1MpegInner *s, void *a, s32 n);
extern void av1_mpeg_setup_mb2_00375310(Av1MpegInner *s, void *a, void *b, s32 n);
extern void av1_sprintf_003821D0(s8 *buf, const char *fmt, s32 w, s32 h);

s32 av1_mpeg_skip_ext_0036F010(void *ctx) {
    av1_sub_00375F40(ctx, 0x38);
    av1_sub_00375F40(ctx, 0x28);
    while (av1_sub_00375E88(ctx, 1) == 1) {
        av1_sub_00375F40(ctx, 0x18);
    }
    return 1;
}

void av1_mpeg_reset_outer_0036F950(Av1MpegOuter *outer) {
    Av1MpegInner *inner = (Av1MpegInner *)PS2_PTR(outer->inner);
    inner->f00 = 0;
    inner->f04 = 0;
    inner->f08 = 0;
    outer->f08 = 0;
    inner->fac = 0;
    inner->f80 = -1;
    av1_sub_00370100(inner);
    inner->f118 = 0;
    av1_sub_00370010(inner);
}

s32 av1_mpeg_pool_alloc_0036FB08(Av1MpegInner *ctx, s32 *pool, s32 size, u32 align) {
    u32 off = (u32)(((u32)(pool[2] + (s32)align - 1) / align) * align);
    if (off + (u32)size <= (u32)(pool[0] + pool[1])) {
        pool[2] = (s32)(off + (u32)size);
        return (s32)off;
    }
    av1_mpeg_error_00370208(ctx, av1_rodata_0041D7B8);
    return 0;
}

void av1_mpeg_gop_header_00370938(Av1MpegInner *ctx) {
    (void)av1_mpeg_get_bits_00373E48(ctx, 3);
    if (av1_mpeg_get_bits_00373E48(ctx, 1) != 0) {
        (void)av1_mpeg_get_bits_00373E48(ctx, 8);
        (void)av1_mpeg_get_bits_00373E48(ctx, 8);
        ctx->f144 = av1_mpeg_get_bits_00373E48(ctx, 8);
    }
    ctx->f148 = av1_mpeg_get_bits_00373E48(ctx, 0xe);
    (void)av1_mpeg_get_bits_00373E48(ctx, 1);
    ctx->f14c = av1_mpeg_get_bits_00373E48(ctx, 0xe);
}

u32 av1_dec_read_header_00372D50(Av1MpegInner *ctx, s32 unused_a1, s32 *out_a, s32 *out_b, s32 *out_arr) {
    u32 marker;
    s32 v2;
    s32 v3;
    (void)unused_a1;
    ctx->err = 0;
    av1_mpeg_next_start_code_00373F98(ctx);
    marker = av1_mpeg_show_bits_00373C50(ctx, 0x20);
    if (marker < 0x101U || marker >= 0x1b0U) {
        av1_mpeg_warn_003701D0(ctx, av1_rodata_0041DA98, marker);
        return 2U;
    }
    av1_mpeg_skip_bits_00373D58(ctx, 0x20);
    v2 = av1_mpeg_quant_matrix_ext_00374018(ctx);
    v3 = av1_mpeg_get_mb_addr_inc_00372B38(ctx);
    *out_b = v3;
    if (ctx->err != 0) {
        av1_mpeg_error_00370208(ctx, av1_rodata_0041DAC0);
        return 1U;
    }
    *out_a = (v2 * 0x80 + (s32)(marker & 0xffU) - 1) * ctx->f12c + v3 - 1;
    *out_b = 1;
    ctx->f1b0 = 1;
    out_arr[5] = 0;
    out_arr[4] = 0;
    out_arr[1] = 0;
    out_arr[0] = 0;
    out_arr[7] = 0;
    out_arr[6] = 0;
    out_arr[3] = 0;
    out_arr[2] = 0;
    return 0U;
}

void av1_mpeg_wait_ipu_00373980(Av1MpegInner *ctx) {
    s32 spin = 0;
    while ((AV1_IPU_CTRL_REG & 0x80004000U) == 0x80000000U) {
        if (spin++ > 5000) {
            av1_sub_0036FA70(ctx->f858);
            spin = 0;
        }
    }
}

void av1_mpeg_next_start_code_00373F98(Av1MpegInner *ctx) {
    u32 bp;
    av1_mpeg_wait_ipu_00373980(ctx);
    bp = AV1_IPU_BP_REG;
    if ((-(s32)(bp & 7U) & 7U) != 0U) {
        av1_mpeg_skip_bits_00373D58(ctx, (s32)(-(s32)(bp & 7U) & 7U));
    }
    while (av1_mpeg_show_bits_00373C50(ctx, 0x18) != 1U) {
        av1_mpeg_skip_bits_00373D58(ctx, 8);
    }
}

s32 av1_mpeg_quant_matrix_ext_00374018(Av1MpegInner *ctx) {
    ctx->f1b4 = av1_mpeg_get_bits_00373E48(ctx, 5);
    if (av1_mpeg_get_bits_00373E48(ctx, 1) != 0) {
        (void)av1_mpeg_get_bits_00373E48(ctx, 1);
        av1_mpeg_skip_bits_00373D58(ctx, 7);
        av1_sub_00374570(ctx);
    }
    return 0;
}

void av1_mpeg_finish_pic_003749F0(Av1MpegInner *s, s32 param_2, s32 param_3) {
    if (param_3 != 0) {
        if (s->f174 == 3) {
            void *a = (s->f150 == 3) ? PS2_PTR(s->f1c4) : PS2_PTR(s->f1b8);
            av1_mpeg_setup_mb_00375200(s, a, param_2 - 1);
        } else {
            void *a;
            void *b;
            if (s->f150 == 3) {
                a = PS2_PTR(s->f1d4);
                b = PS2_PTR(s->f1e4);
            } else {
                a = PS2_PTR(s->f1c8);
                b = PS2_PTR(s->f1d8);
            }
            av1_mpeg_setup_mb2_00375310(s, a, b, param_2 - 1);
        }
    }
    if (s->f0f8 == 1) {
        s->f0f8 = 2;
    }
}

s32 av1_mpeg_check_bounds_00374D38(Av1MpegInner *ctx, const Av1MpegDim *dim) {
    s8 msg[256];
    s32 ok;
    if (ctx->max_h != 0) {
        ok = (ctx->max_w >= dim->w && ctx->max_h >= dim->h);
    } else {
        ok = !(ctx->max_mbs < dim->mb_w * dim->mb_h);
    }
    if (!ok) {
        av1_sprintf_003821D0(msg, av1_rodata_0041DC18, dim->w, dim->h);
        av1_mpeg_error_00370208(ctx, (const char *)msg);
    }
    return ok;
}
