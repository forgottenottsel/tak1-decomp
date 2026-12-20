#include "ps2_types.h"
#include <string.h>

/* Host-only link shims for symbols referenced by the Sprint 7.3 drafts
 * (tak1_s73_*.c). Excluded from units.json; never compiled for PS2. */

#if !defined(__mips__)

u8 av1_s73ac_g_0042c8e0[64];
u8 av1_s73ac_g_0042c900[64];
u8 av1_s73ac_g_0042c930[64];
void * av1_s73as_0021d158(u32 size) { (void)size; void * r_; memset(&r_, 0, sizeof(r_)); return r_; }
void av1_s73as_0037ac00(void) {}
void * av1_s73as_00389fc0(void *a0, s32 a1) { (void)a0; (void)a1; void * r_; memset(&r_, 0, sizeof(r_)); return r_; }
s32 av1_s73as_0038b350(void) { s32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
s32 av1_s73as_0038e288(const u8 *p) { (void)p; s32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
void av1_s73gc_001404b8(u8 * p0) { (void)p0; }
s32 av1_s73gc_c_001524d8_ip(void * p0) { (void)p0; s32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
u8 * av1_s73gc_gp_00421628;
void av1_s73ph_c_00380c84_vppi(void * p0, const void * p1, s32 p2) { (void)p0; (void)p1; (void)p2; }
void av1_s73rn_c_00217798_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void * av1_s73rn_c_002178f0_pp(void *p) { (void)p; void * r_; memset(&r_, 0, sizeof(r_)); return r_; }
void av1_s73rn_c_00217960_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s73rn_c_00217a18_vppp(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; }
void av1_s73rn_c_0021af68_vpi(void *p, s32 v) { (void)p; (void)v; }
void av1_s73rn_c_0021b238_vpi(void *p, s32 v) { (void)p; (void)v; }
void av1_s73rn_c_0021ccd8_vpu(void *p, u32 sz) { (void)p; (void)sz; }
void * av1_s73rn_c_0021d158_pi(s32 sz) { (void)sz; void * r_; memset(&r_, 0, sizeof(r_)); return r_; }
void av1_s73rn_c_0021d348_vp(void *p) { (void)p; }
void av1_s73rn_c_0021f030_vpi(void *p, s32 v) { (void)p; (void)v; }
void av1_s73rn_c_0021f078_vppii(void *a0, void *a1, s32 a2, s32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
void av1_s73rn_c_0021f1c8_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void * av1_s73rn_c_0021f320_pp(void *p) { (void)p; void * r_; memset(&r_, 0, sizeof(r_)); return r_; }
void av1_s73rn_c_0021f390_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s73rn_c_00220980_vi(s32 a0) { (void)a0; }
void av1_s73rn_c_00220ae0_vi(s32 a0) { (void)a0; }
void av1_s73rn_c_0022bbe8_v8(void *a0, void *a1, void *a2, void *a3, u32 a4, void *a5, void *a6, void *a7) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; (void)a7; }
void av1_s73rn_c_0024d578_viii(s32 a0, s32 a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s73rn_c_0024d7e0_vii(s32 a0, s32 a1) { (void)a0; (void)a1; }
void av1_s73rn_c_00250410_vp(void *p) { (void)p; }
u16 av1_s73rn_c_00253cd0_upu(void *p, u16 v) { (void)p; (void)v; u16 r_; memset(&r_, 0, sizeof(r_)); return r_; }
void av1_s73rn_c_00253cf0_vp(void *p) { (void)p; }
void * av1_s73rn_c_002541a0_pu(u32 a0) { (void)a0; void * r_; memset(&r_, 0, sizeof(r_)); return r_; }
u32 av1_s73rn_c_00254670_u(void) { u32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
void av1_s73rn_c_00254ec0_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s73rn_c_00257e10_vp(void *p) { (void)p; }
void av1_s73rn_c_00257e78_vp(void *p) { (void)p; }
s32 av1_s73rn_c_0025ac28_iui(u32 a0, s32 a1) { (void)a0; (void)a1; s32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
void av1_s73rn_c_0025cc00_vuu(u32 a, u32 b) { (void)a; (void)b; }
void av1_s73rn_c_0025cc40_vuu(u32 a, u32 b) { (void)a; (void)b; }
void av1_s73rn_c_0025d288_vpi(void *p, s32 v) { (void)p; (void)v; }
void av1_s73rn_c_0025d340_vp(void *p) { (void)p; }
void av1_s73rn_c_0025d350_vp(void *p) { (void)p; }
void av1_s73rn_c_00281300_vp(void *p) { (void)p; }
void * av1_s73rn_c_002866f8_pp(void *p) { (void)p; void * r_; memset(&r_, 0, sizeof(r_)); return r_; }
void av1_s73rn_c_00286720_vpi(void *p, s32 v) { (void)p; (void)v; }
s32 av1_s73rn_c_00286830_i4(void *p, void *a1, void *a2, void *a3) { (void)p; (void)a1; (void)a2; (void)a3; s32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
void av1_s73rn_c_00286ab0_vp(void *p) { (void)p; }
void av1_s73rn_c_00286bd8_vppi(void *a0, const char *s, s32 n) { (void)a0; (void)s; (void)n; }
void av1_s73rn_c_002873f0_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
s32 av1_s73rn_c_00287410_ipp(void *a0, void *a1) { (void)a0; (void)a1; s32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
s32 av1_s73rn_c_00288208_ipifffp(void *a0, s32 mode, f32 f12, f32 f13, void *a2) { (void)a0; (void)mode; (void)f12; (void)f13; (void)a2; s32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
void * av1_s73rn_c_002884f0_pp(void *p) { (void)p; void * r_; memset(&r_, 0, sizeof(r_)); return r_; }
void av1_s73rn_c_00289478_vp(void *p) { (void)p; }
void av1_s73rn_c_0028a440_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s73rn_c_0028aae8_vv(void) {}
void av1_s73rn_c_0028ab40_v5(void *a0, void *a1, void *a2, void *a3, void *a4) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; }
void av1_s73rn_c_0028b400_vv(void) {}
void av1_s73rn_c_0028b628_v8(void *a0, u32 a1, void *a2, u32 a3, s32 t0, s32 t1, s32 t2, s32 t3) { (void)a0; (void)a1; (void)a2; (void)a3; (void)t0; (void)t1; (void)t2; (void)t3; }
void av1_s73rn_c_0028b9a8_vp(void *p) { (void)p; }
void av1_s73rn_c_0028b9d0_vp(void *p) { (void)p; }
s32 av1_s73rn_c_0028bac8_ip(void *p) { (void)p; s32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
s32 av1_s73rn_c_0028bc20_i8(void *a0, u32 a1, void *a2, void *a3, void *a4, void *a5, void *a6, void *a7) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; (void)a7; s32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
void * av1_s73rn_c_0028bc20_p8(void *a0, u32 a1, void *a2, void *a3, void *t0, void *t1, void *t2, void *t3) { (void)a0; (void)a1; (void)a2; (void)a3; (void)t0; (void)t1; (void)t2; (void)t3; void * r_; memset(&r_, 0, sizeof(r_)); return r_; }
s32 av1_s73rn_c_0028bca0_iv(void) { s32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
s32 av1_s73rn_c_0028be20_ipp(void *a0, void *a1) { (void)a0; (void)a1; s32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
void * av1_s73rn_c_0028c110_ppp(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; void * r_; memset(&r_, 0, sizeof(r_)); return r_; }
s32 av1_s73rn_c_0028c420_ipp(void *a0, void *a1) { (void)a0; (void)a1; s32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
void * av1_s73rn_c_0028c4e0_p4(void *a0, void *a1, void *a2, void *a3) { (void)a0; (void)a1; (void)a2; (void)a3; void * r_; memset(&r_, 0, sizeof(r_)); return r_; }
void * av1_s73rn_c_0028d5c0_i4(s32 a0, const char *s, void *a2, s32 a3) { (void)a0; (void)s; (void)a2; (void)a3; void * r_; memset(&r_, 0, sizeof(r_)); return r_; }
void av1_s73rn_c_0028d708_vppp(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; }
void av1_s73rn_c_0028d940_vpi(void *p, s32 v) { (void)p; (void)v; }
void av1_s73rn_c_0028db08_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s73rn_c_0028df88_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s73rn_c_0028e390_vp(void *p) { (void)p; }
void av1_s73rn_c_0028e3a0_vp(void *p) { (void)p; }
void av1_s73rn_c_002912a0_vp(void *p) { (void)p; }
void av1_s73rn_c_00292a90_vp4(void *a0, void *a1, void *a2, ...) { (void)a0; (void)a1; (void)a2; }
void av1_s73rn_c_00297138_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s73rn_c_00297228_vp(void *p) { (void)p; }
void av1_s73rn_c_00297df0_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s73rn_c_00298cc0_vp(void *p) { (void)p; }
void av1_s73rn_c_00298d60_ipp(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s73rn_c_0029d018_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
u32 av1_s73rn_c_0029d810_u(void) { u32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
s32 av1_s73rn_c_0029d8a0_iu(u32 x) { (void)x; s32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
void av1_s73rn_c_0029ff90_vp(void *p) { (void)p; }
void av1_s73rn_c_0029ffd0_vp(void *p) { (void)p; }
void av1_s73rn_c_002a08b0_vv(void) {}
void av1_s73rn_c_002a0990_vp(void *p) { (void)p; }
void av1_s73rn_c_002a0a68_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s73rn_c_002a0cf8_vv(void) {}
void av1_s73rn_c_002a1468_vp(void *p) { (void)p; }
u8 * av1_s73rn_c_002a1658_pppi(void *a0, const char *a1, s32 a2) { (void)a0; (void)a1; (void)a2; u8 * r_; memset(&r_, 0, sizeof(r_)); return r_; }
s32 av1_s73rn_c_002a16d8_ipi(void *a0, s32 a1) { (void)a0; (void)a1; s32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
s32 av1_s73rn_c_002a2768_ippp(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; s32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
s32 av1_s73rn_c_002a27b8_ippp(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; s32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
s32 av1_s73rn_c_002a27e0_ippp(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; s32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
s32 av1_s73rn_c_002a2980_ip(void *p) { (void)p; s32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
void * av1_s73rn_c_002a43f8_ppp(void *a0, void *a1) { (void)a0; (void)a1; void * r_; memset(&r_, 0, sizeof(r_)); return r_; }
u32 av1_s73rn_c_002a4438_u(void) { u32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
s32 av1_s73rn_c_002a44c8_iu(u32 id) { (void)id; s32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
s32 av1_s73rn_c_002a86f0_i9(void *a0, void *a1, void *a2, void *a3, void *t0, void *t1, void *t2, void *t3, u32 s0, s32 s1) { (void)a0; (void)a1; (void)a2; (void)a3; (void)t0; (void)t1; (void)t2; (void)t3; (void)s0; (void)s1; s32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
s32 av1_s73rn_c_002a8b38_ip(void *p) { (void)p; s32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
s32 av1_s73rn_c_002a8ba0_ip(void *p) { (void)p; s32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
s32 av1_s73rn_c_002a8c98_iu(u32 id) { (void)id; s32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
void av1_s73rn_c_002a8d58_vp(void *p) { (void)p; }
void av1_s73rn_c_002a8da8_vp(void *p) { (void)p; }
void av1_s73rn_c_002aabd0_vp(void *p) { (void)p; }
void av1_s73rn_c_002aac90_vp(void *p) { (void)p; }
void av1_s73rn_c_002ac190_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s73rn_c_002adda0_vp(void *p) { (void)p; }
void * av1_s73rn_c_002ae118_pp(void *p) { (void)p; void * r_; memset(&r_, 0, sizeof(r_)); return r_; }
u32 av1_s73rn_c_002ae318_upp(void *a0, void *a1) { (void)a0; (void)a1; u32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
void av1_s73rn_c_002ae3e8_vpup(void *a0, u32 a1, void *a2) { (void)a0; (void)a1; (void)a2; }
void av1_s73rn_c_002ae788_vppu(void *a0, void *a1, u32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s73rn_c_002ae948_vpi(void *p, s32 v) { (void)p; (void)v; }
void * av1_s73rn_c_002aedc0_pp(void *p) { (void)p; void * r_; memset(&r_, 0, sizeof(r_)); return r_; }
void av1_s73rn_c_002b04a0_vppf(void *a0, void *a1, f32 f) { (void)a0; (void)a1; (void)f; }
void av1_s73rn_c_002b1480_vpi(void *p, s32 idx) { (void)p; (void)idx; }
void av1_s73rn_c_002b2e78_vv(void) {}
void av1_s73rn_c_002b33d0_vv(void) {}
void av1_s73rn_c_002b44f0_vp(void *p) { (void)p; }
void av1_s73rn_c_002b4798_v4f(void *a0, void *a1, void *a2, void *a3, f32 f) { (void)a0; (void)a1; (void)a2; (void)a3; (void)f; }
void av1_s73rn_c_002b5280_vpi(void *p, s32 v) { (void)p; (void)v; }
void av1_s73rn_c_002b7c70_vpi(void *p, s32 v) { (void)p; (void)v; }
void av1_s73rn_c_002b80e0_vp(void *p) { (void)p; }
void av1_s73rn_c_002c36f8_vp(void *p) { (void)p; }
void av1_s73rn_c_002c3710_vpi(void *p, s32 v) { (void)p; (void)v; }
void av1_s73rn_c_002c3bc0_vp(void *p) { (void)p; }
void av1_s73rn_c_002c3c78_vpi(void *p, s32 v) { (void)p; (void)v; }
char * av1_s73rn_c_002c4a70_pppp(void *buf, void *a0, void *a1, const char *ext) { (void)buf; (void)a0; (void)a1; (void)ext; char * r_; memset(&r_, 0, sizeof(r_)); return r_; }
void av1_s73rn_c_002c5170_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void * av1_s73rn_c_002c59d0_pppi_r(void *a0, const char *s, s32 n) { (void)a0; (void)s; (void)n; void * r_; memset(&r_, 0, sizeof(r_)); return r_; }
void av1_s73rn_c_002c5a80_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s73rn_c_002c5a90_vp(void *p) { (void)p; }
void av1_s73rn_c_002c5b28_vppp(void *a0, const char *a1, void *a2) { (void)a0; (void)a1; (void)a2; }
void av1_s73rn_c_002c5e30_vpi(void *p, s32 v) { (void)p; (void)v; }
void * av1_s73rn_c_002c7188_ppp(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; void * r_; memset(&r_, 0, sizeof(r_)); return r_; }
void av1_s73rn_c_002c8df0_vppi(void *a0, void *a1, s32 v) { (void)a0; (void)a1; (void)v; }
void av1_s73rn_c_002c8df0_vppp(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; }
void av1_s73rn_c_002cba18_vp(void *p) { (void)p; }
void av1_s73rn_c_002cbf80_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s73rn_c_002cc270_vppi(void *a0, void *a1, s32 v) { (void)a0; (void)a1; (void)v; }
s32 av1_s73rn_c_002cd8e8_ii(s32 a0) { (void)a0; s32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
void av1_s73rn_c_002cd9b8_vp(void *p) { (void)p; }
void av1_s73rn_c_002cda38_vppi(void *a0, void *a1, void *a2, s32 v) { (void)a0; (void)a1; (void)a2; (void)v; }
void av1_s73rn_c_00350990_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s73rn_c_00355698_vpi(void *a0, s32 v) { (void)a0; (void)v; }
f32 av1_s73rn_c_0037cbc8_ff(f32 x) { (void)x; f32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
s32 av1_s73rn_c_00380bf0_ippu(const void *a, const void *b, u32 n) { (void)a; (void)b; (void)n; s32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
void * av1_s73rn_c_00380c84_pppu(void *dst, const void *src, u32 n) { (void)dst; (void)src; (void)n; void * r_; memset(&r_, 0, sizeof(r_)); return r_; }
void av1_s73rn_c_00380ef8_ppp(char *dst, const char *src) { (void)dst; (void)src; }
char * av1_s73rn_c_0038102c_ppi(const char *s, s32 c) { (void)s; (void)c; char * r_; memset(&r_, 0, sizeof(r_)); return r_; }
s32 av1_s73rn_c_003811d0_ipp(const char *a, const char *b) { (void)a; (void)b; s32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
void av1_s73rn_c_0038131c_ppp(char *dst, const char *src) { (void)dst; (void)src; }
char * av1_s73rn_c_00381908_pppu(char *dst, const char *src, u32 n) { (void)dst; (void)src; (void)n; char * r_; memset(&r_, 0, sizeof(r_)); return r_; }
s32 av1_s73rn_c_003821d0_fmt(char *dst, const char *fmt, ...) { (void)dst; (void)fmt; s32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
s32 av1_s73rn_c_00385298_ipp(const char *a, const char *b) { (void)a; (void)b; s32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
char * av1_s73rn_c_00385460_ppi(const char *s, s32 c) { (void)s; (void)c; char * r_; memset(&r_, 0, sizeof(r_)); return r_; }
void av1_s73rn_c_0038b6e0_vi(s32 mode) { (void)mode; }
void av1_s73rn_c_00396cb8_vp(void *p) { (void)p; }
u8 av1_s73rn_g_004291a8[64];
u8 av1_s73rn_g_00429c00[64];
u8 av1_s73rn_g_0042a028[64];
u8 av1_s73rn_g_0042cdb0[64];
u8 av1_s73rn_g_0042cddc[64];
u8 av1_s73rn_g_00440c8c[64];
u8 av1_s73rn_g_00440f30[64];
u8 av1_s73rn_g_004410b0[64];
u8 av1_s73rn_g_004410f8[64];
u8 av1_s73rn_g_00441148[64];
u8 av1_s73rn_g_0044117c[64];
u8 av1_s73rn_g_00441188[64];
u8 av1_s73rn_g_00441214[64];
u8 av1_s73rn_g_0044121c[64];
u8 av1_s73rn_g_004412a8[64];
u8 av1_s73rn_g_004412dc[64];
u8 av1_s73rn_g_00441338[64];
u8 av1_s73rn_g_00441368[64];
u8 av1_s73rn_g_004413a8[64];
u8 av1_s73rn_g_00441550[64];
u8 av1_s73rn_g_00444290[64];
u8 av1_s73rn_g_00444350[64];
u8 av1_s73rn_g_00444360[64];
u8 av1_s73rn_gp_0042cde0[8];
u8 av1_s73rn_gp_0042cdf0[8];
u8 av1_s73rn_ro_003e5b60[64];
u8 av1_s73rn_ro_003e6f80[64];
u8 av1_s73rn_ro_003e6f98[64];
u8 av1_s73rn_ro_003e6fb0[64];
u8 av1_s73rn_ro_00411c60[64];
u8 av1_s73rn_ro_00412058[64];
const f32 av1_s73rn_ro_0042b864 = 0;
const char av1_s73rn_str_00429678[64] = {0};
const char av1_s73rn_str_00429680[64] = {0};
const char av1_s73rn_str_00429a40[64] = {0};
const char av1_s73rn_str_00429f60[64] = {0};
const char av1_s73rn_str_00429f68[64] = {0};
const char av1_s73rn_str_00429f88[64] = {0};
const char av1_s73rn_str_00429fb0[64] = {0};
const char av1_s73rn_str_00429fb8[64] = {0};
const char av1_s73rn_str_0042a0a0[64] = {0};
const char av1_s73rn_str_0042a0b8[64] = {0};
u8 av1_s73rn_vt_00410240[64];
u8 av1_s73rn_vt_0041ff90[64];
f32 av1_s73wh_c_00214640(void *p) { (void)p; f32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
void * av1_s73wh_c_0021d208(s32 size) { (void)size; void * r_; memset(&r_, 0, sizeof(r_)); return r_; }
void av1_s73wh_c_0021d2b8(void *p) { (void)p; }
s32 av1_s73wh_c_002893c0(void *p, s32 a1, s32 a2) { (void)p; (void)a1; (void)a2; s32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
void av1_s73wh_c_002b2da0(void *p) { (void)p; }
void av1_s73wh_c_002b8758(void *a0, void *a1, s32 a2, s32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
u8 * av1_s73wh_c_002be150(void *self, void *ctx, u8 *out_flag) { (void)self; (void)ctx; (void)out_flag; u8 * r_; memset(&r_, 0, sizeof(r_)); return r_; }
void av1_s73wh_c_002be3e0(void *a0, s32 a1, void *a2, f32 f0) { (void)a0; (void)a1; (void)a2; (void)f0; }
f32 av1_s73wh_c_002be570(void *a0, s32 a1, void *a2) { (void)a0; (void)a1; (void)a2; f32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
s32 av1_s73wh_c_002be678(void *self, void *ctx, void *p2) { (void)self; (void)ctx; (void)p2; s32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
void av1_s73wh_c_002c26f0(void *a0, void *a1, void *a2, s32 a3, void *a4, void *a5, void *a6) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; }
void av1_s73wh_c_002c2860(void *a0, void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s73wh_c_002c3920_i(void *g, u32 a1, s32 a2, void *a3, void *a4) { (void)g; (void)a1; (void)a2; (void)a3; (void)a4; }
void av1_s73wh_c_002c3920_p(void *g, u32 a1, void *a2, void *a3, void *a4) { (void)g; (void)a1; (void)a2; (void)a3; (void)a4; }
s32 av1_s73wh_c_002c4f20(void *g, void *p, s32 a2) { (void)g; (void)p; (void)a2; s32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
void * av1_s73wh_c_002c4f20_p(void *g, void *p, s32 a2) { (void)g; (void)p; (void)a2; void * r_; memset(&r_, 0, sizeof(r_)); return r_; }
s32 av1_s73wh_c_002d29e0(void *a0, void *a1) { (void)a0; (void)a1; s32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
f32 av1_s73wh_c_002d4e88(void *p, f32 f) { (void)p; (void)f; f32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
s32 av1_s73wh_c_002d5018(void *a0, f32 f) { (void)a0; (void)f; s32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
void * av1_s73wh_c_002da138(void *a0, s32 a1, s32 a2) { (void)a0; (void)a1; (void)a2; void * r_; memset(&r_, 0, sizeof(r_)); return r_; }
void av1_s73wh_c_002db828(void) {}
s32 av1_s73wh_c_002dc148(void *p) { (void)p; s32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
void av1_s73wh_c_002dd0b8(void *p, s32 a1, s32 a2) { (void)p; (void)a1; (void)a2; }
void av1_s73wh_c_002dd7f8(void *p) { (void)p; }
void av1_s73wh_c_002de9a8(void *p) { (void)p; }
void av1_s73wh_c_002e5b70(void *self, void *node) { (void)self; (void)node; }
void av1_s73wh_c_002e64f8(void *p, void *a1) { (void)p; (void)a1; }
void av1_s73wh_c_002e9bb8(void *p) { (void)p; }
void av1_s73wh_c_002e9c68(void *p, void *sub, s32 a2) { (void)p; (void)sub; (void)a2; }
s32 av1_s73wh_c_002eeab8(void *p) { (void)p; s32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
s32 av1_s73wh_c_002ef418(void *p, void *a1) { (void)p; (void)a1; s32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
void av1_s73wh_c_002f7840(void *p, void *sub) { (void)p; (void)sub; }
s32 av1_s73wh_c_002fed30(void *p) { (void)p; s32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
void av1_s73wh_c_003050f0(void *p, void *a1) { (void)p; (void)a1; }
s32 av1_s73wh_c_003118b0(void *p, f32 a, f32 b) { (void)p; (void)a; (void)b; s32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
s32 av1_s73wh_c_00311910(void *p, f32 a, f32 b) { (void)p; (void)a; (void)b; s32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
s32 av1_s73wh_c_00312278(void *p, f32 a, f32 b) { (void)p; (void)a; (void)b; s32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
s32 av1_s73wh_c_00317d80(void *p, f32 a, f32 b) { (void)p; (void)a; (void)b; s32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
f32 av1_s73wh_c_00319e20(void *p, f32 a, f32 b, f32 c) { (void)p; (void)a; (void)b; (void)c; f32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
s32 av1_s73wh_c_00320a70(void *p) { (void)p; s32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
void av1_s73wh_c_00323db8(void *p) { (void)p; }
void av1_s73wh_c_0032a688(void *p, f32 f) { (void)p; (void)f; }
void av1_s73wh_c_0032d418(void *p) { (void)p; }
s32 av1_s73wh_c_00331600(s32 x) { (void)x; s32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
void av1_s73wh_c_00334238(void *p, s32 a1) { (void)p; (void)a1; }
void av1_s73wh_c_00334750(void *p, f32 a, f32 b) { (void)p; (void)a; (void)b; }
void av1_s73wh_c_00334838(void *p, f32 a, f32 b) { (void)p; (void)a; (void)b; }
void av1_s73wh_c_00334b58(void *p, s32 a) { (void)p; (void)a; }
void av1_s73wh_c_00334b78(void *p, s32 a) { (void)p; (void)a; }
void av1_s73wh_c_00334bb8(void *p, s32 a) { (void)p; (void)a; }
s32 av1_s73wh_c_00335168(void) { s32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
void av1_s73wh_c_003355d8(void *p) { (void)p; }
void av1_s73wh_c_00336fd8(void *p, void *a1, void *a2) { (void)p; (void)a1; (void)a2; }
void av1_s73wh_c_00337540(void *p, void *p1) { (void)p; (void)p1; }
void av1_s73wh_c_003395c0(void *p, void *p1) { (void)p; (void)p1; }
void av1_s73wh_c_0033f238(void *p) { (void)p; }
void av1_s73wh_c_0033f4a0(void *p, s32 a) { (void)p; (void)a; }
void av1_s73wh_c_0033f5a8(void *p, void *p1) { (void)p; (void)p1; }
void av1_s73wh_c_00340fb0(void *p, s32 a1, u8 a2, s8 a3, s8 a4) { (void)p; (void)a1; (void)a2; (void)a3; (void)a4; }
void av1_s73wh_c_00340fc8(void *p, s32 a1) { (void)p; (void)a1; }
u8 * av1_s73wh_c_00342c80(void *p) { (void)p; u8 * r_; memset(&r_, 0, sizeof(r_)); return r_; }
void av1_s73wh_c_00343108(void *dst, const char *s) { (void)dst; (void)s; }
void av1_s73wh_c_00343ab0(void *p, s32 a) { (void)p; (void)a; }
void av1_s73wh_c_00346140(void *p, s32 a) { (void)p; (void)a; }
void av1_s73wh_c_003463d8(void *p) { (void)p; }
void av1_s73wh_c_003643c0(void *p, s32 a) { (void)p; (void)a; }
void av1_s73wh_c_0036ce00(void *p) { (void)p; }
f32 av1_s73wh_c_0037cdc8(f32 y, f32 x) { (void)y; (void)x; f32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
f32 av1_s73wh_c_0037d440(f32 a, f32 b) { (void)a; (void)b; f32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
void av1_s73wh_c_00380ef8(void *dst, const void *src) { (void)dst; (void)src; }
void av1_s73wh_c_003821d0(void *dst, const void *fmt, ...) { (void)dst; (void)fmt; }
void * av1_s73wh_c_00383178(void *p) { (void)p; void * r_; memset(&r_, 0, sizeof(r_)); return r_; }
s32 av1_s73wh_c_003831b8(void *p) { (void)p; s32 r_; memset(&r_, 0, sizeof(r_)); return r_; }
u8 av1_s73wh_g_004442a8[64];
u8 av1_s73wh_g_00444350[64];
const char av1_s73wh_str_0042af30[64] = {0};
const char av1_s73wh_str_0042af38[64] = {0};
const char av1_s73wh_str_0042af40[64] = {0};
const char av1_s73wh_str_0042af50[64] = {0};
const char av1_s73wh_str_0042af60[64] = {0};
const u8 av1_s73wh_vt_00408da8[64] = {0};
const u8 av1_s73wh_vt_004140c0[64] = {0};
const u8 av1_s73wh_vt_004142d8[64] = {0};
const u8 av1_s73wh_vt_00414358[64] = {0};
const u8 av1_s73wh_vt_004149e0[64] = {0};
const u8 av1_s73wh_vt_00417598[64] = {0};
const u8 av1_s73wh_vt_00418150[64] = {0};

#endif
