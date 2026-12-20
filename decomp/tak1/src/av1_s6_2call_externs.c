#include "ps2_types.h"

/* Host extern shims for tak1_s6_2call_mno.c and tak1_s6_2call_g8.c. */

#if defined(__mips__)
typedef unsigned int av1_s6c2_u128 __attribute__((mode(TI)));
#else
typedef struct { u64 lo, hi; } av1_s6c2_u128;
#endif

void av1_s6c2_c_0010fd48_vp(void * a0) { (void)a0; }
void * av1_s6c2_c_001238f8_pip(s32 a0, void * a1) { (void)a0; (void)a1; return NULL; }
void av1_s6c2_c_00136c90_vii(s32 a0, s32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_00136e80_vii(s32 a0, s32 a1) { (void)a0; (void)a1; }
void * av1_s6c2_c_00136f00_pi(s32 a0) { (void)a0; return NULL; }
void av1_s6c2_c_00137c18_viif(s32 a0, s32 a1, f32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s6c2_c_0013d530_vii(s32 a0, s32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_00140e18_vi(s32 a0) { (void)a0; }
void av1_s6c2_c_00140e80_vi(s32 a0) { (void)a0; }
void av1_s6c2_c_00144800_vpp(void * a0, void * a1) { (void)a0; (void)a1; }
void av1_s6c2_c_00148640_vp(void * a0) { (void)a0; }
void av1_s6c2_c_0014b258_vpqqi(void * a0, av1_s6c2_u128 a1, av1_s6c2_u128 a2, s32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
void * av1_s6c2_c_0014b448_p0(void) { return NULL; }
void av1_s6c2_c_0014bd10_vpp(void * a0, void * a1) { (void)a0; (void)a1; }
void * av1_s6c2_c_0014f6d0_p0(void) { return NULL; }
void * av1_s6c2_c_0014f6d8_pp(void * a0) { (void)a0; return NULL; }
void av1_s6c2_c_00151438_vppii(void * a0, void * a1, s32 a2, s32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
void av1_s6c2_c_001515b0_vpp(void * a0, void * a1) { (void)a0; (void)a1; }
void av1_s6c2_c_00151640_vpp(void * a0, void * a1) { (void)a0; (void)a1; }
void * av1_s6c2_c_00151690_pii(s32 a0, s32 a1) { (void)a0; (void)a1; return NULL; }
void * av1_s6c2_c_00151690_ppi(void * a0, s32 a1) { (void)a0; (void)a1; return NULL; }
void * av1_s6c2_c_00152438_p0(void) { return NULL; }
void * av1_s6c2_c_001578a0_p0(void) { return NULL; }
void av1_s6c2_c_00158400_vip(s32 a0, void * a1) { (void)a0; (void)a1; }
void av1_s6c2_c_00158420_vip(s32 a0, void * a1) { (void)a0; (void)a1; }
void av1_s6c2_c_00158448_vii(s32 a0, s32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_00158538_vii(s32 a0, s32 a1) { (void)a0; (void)a1; }
void * av1_s6c2_c_00158570_p0(void) { return NULL; }
void * av1_s6c2_c_00158578_pp(void * a0) { (void)a0; return NULL; }
void av1_s6c2_c_0015a010_vip(s32 a0, void * a1) { (void)a0; (void)a1; }
void * av1_s6c2_c_0015a0d0_p0(void) { return NULL; }
void av1_s6c2_c_001847e8_vpp(void * a0, void * a1) { (void)a0; (void)a1; }
void av1_s6c2_c_00186498_vp(void * a0) { (void)a0; }
void * av1_s6c2_c_0018c748_p0(void) { return NULL; }
void * av1_s6c2_c_0018cca8_p0(void) { return NULL; }
void av1_s6c2_c_0018fa58_vp(void * a0) { (void)a0; }
void av1_s6c2_c_00190088_vp(void * a0) { (void)a0; }
void * av1_s6c2_c_00190678_p0(void) { return NULL; }
void * av1_s6c2_c_001939d0_pp(void * a0) { (void)a0; return NULL; }
void av1_s6c2_c_0019d868_vp(void * a0) { (void)a0; }
void av1_s6c2_c_0019e6f8_vpi(void * a0, s32 a1) { (void)a0; (void)a1; }
void * av1_s6c2_c_0019ef80_p0(void) { return NULL; }
void av1_s6c2_c_0019fd00_vpf(void * a0, f32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_001a48e8_vp(void * a0) { (void)a0; }
void av1_s6c2_c_001a49f0_vpf(void * a0, f32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_001a4d80_vp(void * a0) { (void)a0; }
void av1_s6c2_c_001ae080_vp(void * a0) { (void)a0; }
void av1_s6c2_c_001b0fb8_vpp(void * a0, void * a1) { (void)a0; (void)a1; }
void av1_s6c2_c_001b0ff8_v0(void) {  }
void av1_s6c2_c_001b1000_vpp(void * a0, void * a1) { (void)a0; (void)a1; }
void av1_s6c2_c_001b1340_vp(void * a0) { (void)a0; }
void av1_s6c2_c_001b3588_vpi(void * a0, s32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_001b3750_vp(void * a0) { (void)a0; }
void av1_s6c2_c_001b9550_vppfff(void * a0, void * a1, f32 a2, f32 a3, f32 a4) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; }
void av1_s6c2_c_001be168_viii(s32 a0, s32 a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s6c2_c_001be1d8_vipii(s32 a0, void * a1, s32 a2, s32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
void av1_s6c2_c_001be308_vpi(void * a0, s32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_001be468_vpi(void * a0, s32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_001bea38_vpf(void * a0, f32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_001bf388_vpi(void * a0, s32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_001bf4e8_vpip(void * a0, s32 a1, void * a2) { (void)a0; (void)a1; (void)a2; }
void av1_s6c2_c_001bf640_vpi(void * a0, s32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_001c19a0_viiiiii(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; }
void av1_s6c2_c_001c2630_vp(void * a0) { (void)a0; }
void av1_s6c2_c_001c43d8_vii(s32 a0, s32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_001c4750_viiii(s32 a0, s32 a1, s32 a2, s32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
void av1_s6c2_c_001c4750_vpppi(void * a0, void * a1, void * a2, s32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
void av1_s6c2_c_001c4ad8_vpppi(void * a0, void * a1, void * a2, s32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
void av1_s6c2_c_001c6060_vp(void * a0) { (void)a0; }
void av1_s6c2_c_001c70a0_vpi(void * a0, s32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_001c7128_vpi(void * a0, s32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_001cee08_vpp(void * a0, void * a1) { (void)a0; (void)a1; }
void av1_s6c2_c_001cee70_vpp(void * a0, void * a1) { (void)a0; (void)a1; }
void av1_s6c2_c_001d2e08_vppp(void * a0, void * a1, void * a2) { (void)a0; (void)a1; (void)a2; }
void av1_s6c2_c_001d3248_vp(void * a0) { (void)a0; }
void av1_s6c2_c_001d6418_vp(void * a0) { (void)a0; }
void av1_s6c2_c_001d8408_vppp(void * a0, void * a1, void * a2) { (void)a0; (void)a1; (void)a2; }
void av1_s6c2_c_001dbed8_vp(void * a0) { (void)a0; }
void av1_s6c2_c_001e1640_vi(s32 a0) { (void)a0; }
void * av1_s6c2_c_001f1420_p0(void) { return NULL; }
void * av1_s6c2_c_001f1be0_pp(void * a0) { (void)a0; return NULL; }
void av1_s6c2_c_001f2348_vpfff(void * a0, f32 a1, f32 a2, f32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
f32 av1_s6c2_c_001f4278_fii(s32 a0, s32 a1) { (void)a0; (void)a1; return 0.0f; }
void av1_s6c2_c_001f9898_vii(s32 a0, s32 a1) { (void)a0; (void)a1; }
void * av1_s6c2_c_001fe190_piii(s32 a0, s32 a1, s32 a2) { (void)a0; (void)a1; (void)a2; return NULL; }
void * av1_s6c2_c_002126d0_pf(f32 a0) { (void)a0; return NULL; }
void * av1_s6c2_c_00212b58_p0(void) { return NULL; }
void av1_s6c2_c_00214640_vp(void * a0) { (void)a0; }
void * av1_s6c2_c_00214698_p0_nr(void) { return NULL; }
void av1_s6c2_c_00214698_v0_nr(void) {  }
void * av1_s6c2_c_00217e58_pppp(void * a0, void * a1, void * a2) { (void)a0; (void)a1; (void)a2; return NULL; }
void * av1_s6c2_c_0021ca78_piii(s32 a0, s32 a1, s32 a2) { (void)a0; (void)a1; (void)a2; return NULL; }
void av1_s6c2_c_0021d098_vi(s32 a0) { (void)a0; }
void av1_s6c2_c_0021d098_vp(void * a0) { (void)a0; }
void * av1_s6c2_c_0021d158_pi(s32 a0) { (void)a0; return NULL; }
void * av1_s6c2_c_0021d208_pp(void * a0) { (void)a0; return NULL; }
void av1_s6c2_c_0021d2b8_vi(s32 a0) { (void)a0; }
void av1_s6c2_c_0021d2b8_vp(void * a0) { (void)a0; }
void av1_s6c2_c_0021d348_vi(s32 a0) { (void)a0; }
void av1_s6c2_c_0021d348_vp(void * a0) { (void)a0; }
void av1_s6c2_c_0021f1c8_vpp(void * a0, void * a1) { (void)a0; (void)a1; }
void * av1_s6c2_c_0021f320_pp(void * a0) { (void)a0; return NULL; }
void av1_s6c2_c_0021f390_vpp(void * a0, void * a1) { (void)a0; (void)a1; }
void * av1_s6c2_c_0021f688_ppiiiiii(void * a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; return NULL; }
void av1_s6c2_c_00224a40_vpf(void * a0, f32 a1) { (void)a0; (void)a1; }
void * av1_s6c2_c_00226b80_pii(s32 a0, s32 a1) { (void)a0; (void)a1; return NULL; }
void av1_s6c2_c_002271f8_vif(s32 a0, f32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_0022bfb0_vppp(void * a0, void * a1, void * a2) { (void)a0; (void)a1; (void)a2; }
void * av1_s6c2_c_0022cf20_ppp(void * a0, void * a1) { (void)a0; (void)a1; return NULL; }
void * av1_s6c2_c_0022efe8_ppp(void * a0, void * a1) { (void)a0; (void)a1; return NULL; }
void av1_s6c2_c_00233cd0_vipi(s32 a0, void * a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s6c2_c_0024d540_v0(void) {  }
void av1_s6c2_c_0024d818_v0(void) {  }
void av1_s6c2_c_0024d890_v0(void) {  }
void av1_s6c2_c_00251538_vppp(void * a0, void * a1, void * a2) { (void)a0; (void)a1; (void)a2; }
void av1_s6c2_c_002515a0_vppf(void * a0, void * a1, f32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s6c2_c_002517a0_vppf(void * a0, void * a1, f32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s6c2_c_00251ab8_vpppf(void * a0, void * a1, void * a2, f32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
void av1_s6c2_c_002531c8_v0(void) {  }
void av1_s6c2_c_00253288_vi(s32 a0) { (void)a0; }
void av1_s6c2_c_00257e08_v0(void) {  }
void av1_s6c2_c_00258488_vpp(void * a0, void * a1) { (void)a0; (void)a1; }
void av1_s6c2_c_00258f30_vppi(void * a0, void * a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s6c2_c_0025abc8_vii(s32 a0, s32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_0025be68_vp(void * a0) { (void)a0; }
void av1_s6c2_c_0025d390_vii(s32 a0, s32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_00267d38_vii(s32 a0, s32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_00267d58_vii(s32 a0, s32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_0026c6a8_vp(void * a0) { (void)a0; }
void av1_s6c2_c_0026e178_vpp(void * a0, void * a1) { (void)a0; (void)a1; }
void av1_s6c2_c_0026e1f8_vpp(void * a0, void * a1) { (void)a0; (void)a1; }
void av1_s6c2_c_002712c0_vp(void * a0) { (void)a0; }
void av1_s6c2_c_00272c80_vfff(f32 a0, f32 a1, f32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s6c2_c_002735f0_vpf(void * a0, f32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_00275c48_vf(f32 a0) { (void)a0; }
void av1_s6c2_c_00275c50_vp(void * a0) { (void)a0; }
void av1_s6c2_c_00286568_vpp(void * a0, void * a1) { (void)a0; (void)a1; }
void av1_s6c2_c_00286720_vii(s32 a0, s32 a1) { (void)a0; (void)a1; }
void * av1_s6c2_c_002867a0_ppii(void * a0, s32 a1, s32 a2) { (void)a0; (void)a1; (void)a2; return NULL; }
void av1_s6c2_c_00286a30_vi(s32 a0) { (void)a0; }
void av1_s6c2_c_00286a30_vp(void * a0) { (void)a0; }
void av1_s6c2_c_00286dc0_vpp(void * a0, void * a1) { (void)a0; (void)a1; }
void av1_s6c2_c_00287190_vp(void * a0) { (void)a0; }
void av1_s6c2_c_00287330_vip(s32 a0, void * a1) { (void)a0; (void)a1; }
void av1_s6c2_c_00287370_vip(s32 a0, void * a1) { (void)a0; (void)a1; }
void av1_s6c2_c_00287dd0_vi(s32 a0) { (void)a0; }
void av1_s6c2_c_00288480_vp(void * a0) { (void)a0; }
void * av1_s6c2_c_002884f0_pp(void * a0) { (void)a0; return NULL; }
void av1_s6c2_c_00288628_vp(void * a0) { (void)a0; }
void av1_s6c2_c_00288660_vpi(void * a0, s32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_00288988_vp(void * a0) { (void)a0; }
void av1_s6c2_c_002889f0_vpipiiii(void * a0, s32 a1, void * a2, s32 a3, s32 a4, s32 a5, s32 a6) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; }
void av1_s6c2_c_002889f0_vpipipii(void * a0, s32 a1, void * a2, s32 a3, void * a4, s32 a5, s32 a6) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; }
void av1_s6c2_c_00288b30_vpipiii(void * a0, s32 a1, void * a2, s32 a3, s32 a4, s32 a5) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; }
void av1_s6c2_c_00288bb0_vii(s32 a0, s32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_00288be0_vi(s32 a0) { (void)a0; }
void av1_s6c2_c_0028a6d0_vpp(void * a0, void * a1) { (void)a0; (void)a1; }
void av1_s6c2_c_0028a6f0_vpp(void * a0, void * a1) { (void)a0; (void)a1; }
void av1_s6c2_c_0028a9a0_vpi(void * a0, s32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_0028aae8_vpi(void * a0, s32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_0028b240_vp(void * a0) { (void)a0; }
void av1_s6c2_c_0028b988_v0(void) {  }
void av1_s6c2_c_0028b998_v0(void) {  }
void * av1_s6c2_c_0028c110_ppii(void * a0, s32 a1, s32 a2) { (void)a0; (void)a1; (void)a2; return NULL; }
void av1_s6c2_c_0028cfa0_vpi(void * a0, s32 a1) { (void)a0; (void)a1; }
void * av1_s6c2_c_0028d5c0_pippi(s32 a0, void * a1, void * a2, s32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; return NULL; }
void * av1_s6c2_c_0028d828_pp(void * a0) { (void)a0; return NULL; }
void av1_s6c2_c_0028d940_vpi(void * a0, s32 a1) { (void)a0; (void)a1; }
void * av1_s6c2_c_0028e020_ppp(void * a0, void * a1) { (void)a0; (void)a1; return NULL; }
void av1_s6c2_c_0028e390_vp(void * a0) { (void)a0; }
void av1_s6c2_c_0028e3a0_vp(void * a0) { (void)a0; }
void av1_s6c2_c_0028e3b0_vp(void * a0) { (void)a0; }
void av1_s6c2_c_0028eed8_vpi(void * a0, s32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_00297838_vi(s32 a0) { (void)a0; }
void av1_s6c2_c_002979a0_vip(s32 a0, void * a1) { (void)a0; (void)a1; }
void av1_s6c2_c_00297d98_vp(void * a0) { (void)a0; }
void * av1_s6c2_c_00298290_pp(void * a0) { (void)a0; return NULL; }
void * av1_s6c2_c_00298bb0_pppp(void * a0, void * a1, void * a2) { (void)a0; (void)a1; (void)a2; return NULL; }
void * av1_s6c2_c_00298c70_pip(s32 a0, void * a1) { (void)a0; (void)a1; return NULL; }
void av1_s6c2_c_0029cf08_vp(void * a0) { (void)a0; }
void av1_s6c2_c_002a4520_vp(void * a0) { (void)a0; }
void av1_s6c2_c_002aa0b8_vp(void * a0) { (void)a0; }
void av1_s6c2_c_002acf70_vpi(void * a0, s32 a1) { (void)a0; (void)a1; }
void * av1_s6c2_c_002ad0c0_p0(void) { return NULL; }
void av1_s6c2_c_002b2c90_vi(s32 a0) { (void)a0; }
void av1_s6c2_c_002b2cd8_vi(s32 a0) { (void)a0; }
void av1_s6c2_c_002b2da0_vi(s32 a0) { (void)a0; }
void av1_s6c2_c_002b4e00_vp(void * a0) { (void)a0; }
void av1_s6c2_c_002b7bf8_vi(s32 a0) { (void)a0; }
void av1_s6c2_c_002b7bf8_vp(void * a0) { (void)a0; }
void av1_s6c2_c_002b7c70_vii(s32 a0, s32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_002b7cb8_vp(void * a0) { (void)a0; }
void av1_s6c2_c_002b7d08_vpi(void * a0, s32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_002b8838_vpii(void * a0, s32 a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s6c2_c_002b88a8_vpii(void * a0, s32 a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void * av1_s6c2_c_002b8ad0_ppi(void * a0, s32 a1) { (void)a0; (void)a1; return NULL; }
void av1_s6c2_c_002b8ca8_vppp(void * a0, void * a1, void * a2) { (void)a0; (void)a1; (void)a2; }
void av1_s6c2_c_002b94d8_vppp(void * a0, void * a1, void * a2) { (void)a0; (void)a1; (void)a2; }
void av1_s6c2_c_002b94f8_vppp(void * a0, void * a1, void * a2) { (void)a0; (void)a1; (void)a2; }
void av1_s6c2_c_002bdf98_vppi(void * a0, void * a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s6c2_c_002bdf98_vppp(void * a0, void * a1, void * a2) { (void)a0; (void)a1; (void)a2; }
void av1_s6c2_c_002bdfe0_vppf(void * a0, void * a1, f32 a2) { (void)a0; (void)a1; (void)a2; }
void * av1_s6c2_c_002be098_pip(s32 a0, void * a1) { (void)a0; (void)a1; return NULL; }
void * av1_s6c2_c_002be098_ppp(void * a0, void * a1) { (void)a0; (void)a1; return NULL; }
void av1_s6c2_c_002be098_vpp(void * a0, void * a1) { (void)a0; (void)a1; }
f32 av1_s6c2_c_002be0f8_fip(s32 a0, void * a1) { (void)a0; (void)a1; return 0.0f; }
f32 av1_s6c2_c_002be0f8_fpp(void * a0, void * a1) { (void)a0; (void)a1; return 0.0f; }
void av1_s6c2_c_002be0f8_vpp(void * a0, void * a1) { (void)a0; (void)a1; }
void * av1_s6c2_c_002be150_pppp(void * a0, void * a1, void * a2) { (void)a0; (void)a1; (void)a2; return NULL; }
void av1_s6c2_c_002be150_vppp(void * a0, void * a1, void * a2) { (void)a0; (void)a1; (void)a2; }
void av1_s6c2_c_002be1a8_vppp(void * a0, void * a1, void * a2) { (void)a0; (void)a1; (void)a2; }
void av1_s6c2_c_002be230_vppp(void * a0, void * a1, void * a2) { (void)a0; (void)a1; (void)a2; }
void av1_s6c2_c_002be2a0_vppp(void * a0, void * a1, void * a2) { (void)a0; (void)a1; (void)a2; }
void av1_s6c2_c_002be330_vppp(void * a0, void * a1, void * a2) { (void)a0; (void)a1; (void)a2; }
void * av1_s6c2_c_002beb60_pppip(void * a0, void * a1, s32 a2, void * a3) { (void)a0; (void)a1; (void)a2; (void)a3; return NULL; }
void av1_s6c2_c_002bf4d0_vppp(void * a0, void * a1, void * a2) { (void)a0; (void)a1; (void)a2; }
void av1_s6c2_c_002bf788_vp(void * a0) { (void)a0; }
void av1_s6c2_c_002bf918_vpp(void * a0, void * a1) { (void)a0; (void)a1; }
void * av1_s6c2_c_002bfd28_pii(s32 a0, s32 a1) { (void)a0; (void)a1; return NULL; }
void av1_s6c2_c_002bfd60_vi(s32 a0) { (void)a0; }
void * av1_s6c2_c_002c09a8_pipp(s32 a0, void * a1, void * a2) { (void)a0; (void)a1; (void)a2; return NULL; }
void av1_s6c2_c_002c1858_vif(s32 a0, f32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_002c1878_vif(s32 a0, f32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_002c3318_vp(void * a0) { (void)a0; }
f32 av1_s6c2_c_002c3378_ff(f32 a0) { (void)a0; return 0.0f; }
void av1_s6c2_c_002c3688_vpp(void * a0, void * a1) { (void)a0; (void)a1; }
void av1_s6c2_c_002c3920_vppiii(void * a0, void * a1, s32 a2, s32 a3, s32 a4) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; }
void av1_s6c2_c_002c4db0_vppi(void * a0, void * a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s6c2_c_002c5568_vpip(void * a0, s32 a1, void * a2) { (void)a0; (void)a1; (void)a2; }
void av1_s6c2_c_002c55c0_vpp(void * a0, void * a1) { (void)a0; (void)a1; }
void av1_s6c2_c_002c5ad0_vpp(void * a0, void * a1) { (void)a0; (void)a1; }
void * av1_s6c2_c_002c5ea0_ppi(void * a0, s32 a1) { (void)a0; (void)a1; return NULL; }
void av1_s6c2_c_002c60a0_vp(void * a0) { (void)a0; }
void av1_s6c2_c_002c65c0_vpp(void * a0, void * a1) { (void)a0; (void)a1; }
void av1_s6c2_c_002c6650_vp(void * a0) { (void)a0; }
void av1_s6c2_c_002c66b0_vpp(void * a0, void * a1) { (void)a0; (void)a1; }
void av1_s6c2_c_002c6d20_vp(void * a0) { (void)a0; }
void * av1_s6c2_c_002d1438_ppppppf(void * a0, void * a1, void * a2, void * a3, void * a4, f32 a5) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; return NULL; }
void * av1_s6c2_c_002d15b8_pppppif(void * a0, void * a1, void * a2, void * a3, s32 a4, f32 a5) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; return NULL; }
void * av1_s6c2_c_002d1c38_ppp(void * a0, void * a1) { (void)a0; (void)a1; return NULL; }
void av1_s6c2_c_002d1db0_vppp(void * a0, void * a1, void * a2) { (void)a0; (void)a1; (void)a2; }
f32 av1_s6c2_c_002d27d0_fi(s32 a0) { (void)a0; return 0.0f; }
void * av1_s6c2_c_002d2a80_pp(void * a0) { (void)a0; return NULL; }
void av1_s6c2_c_002d7548_vp(void * a0) { (void)a0; }
void av1_s6c2_c_002d7600_vpi(void * a0, s32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_002daf18_vp(void * a0) { (void)a0; }
void av1_s6c2_c_002db8b8_vi(s32 a0) { (void)a0; }
void av1_s6c2_c_002db9f8_vip(s32 a0, void * a1) { (void)a0; (void)a1; }
void av1_s6c2_c_002dc8b8_vpf(void * a0, f32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_002dccf0_viiiii(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; }
void av1_s6c2_c_002dcd88_vppp(void * a0, void * a1, void * a2) { (void)a0; (void)a1; (void)a2; }
void * av1_s6c2_c_002dcdb8_ppi(void * a0, s32 a1) { (void)a0; (void)a1; return NULL; }
void av1_s6c2_c_002dd0b8_vpii(void * a0, s32 a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
av1_s6c2_u128 av1_s6c2_c_002dd218_qpi(void * a0, s32 a1) { (void)a0; (void)a1; av1_s6c2_u128 z = { 0U, 0U }; return z; }
void * av1_s6c2_c_002ddef8_pp(void * a0) { (void)a0; return NULL; }
void av1_s6c2_c_002de4f8_vpip(void * a0, s32 a1, void * a2) { (void)a0; (void)a1; (void)a2; }
void * av1_s6c2_c_002ded38_pi(s32 a0) { (void)a0; return NULL; }
void av1_s6c2_c_002df5c0_vp(void * a0) { (void)a0; }
void av1_s6c2_c_002df600_vpp(void * a0, void * a1) { (void)a0; (void)a1; }
void av1_s6c2_c_002df690_vp(void * a0) { (void)a0; }
void av1_s6c2_c_002ee030_vpp(void * a0, void * a1) { (void)a0; (void)a1; }
void av1_s6c2_c_002ef368_vip(s32 a0, void * a1) { (void)a0; (void)a1; }
void av1_s6c2_c_002eff58_vp(void * a0) { (void)a0; }
void av1_s6c2_c_002eff90_vp(void * a0) { (void)a0; }
void * av1_s6c2_c_002effd8_p0(void) { return NULL; }
void * av1_s6c2_c_002effe0_pp(void * a0) { (void)a0; return NULL; }
void av1_s6c2_c_002f44b0_vp(void * a0) { (void)a0; }
void av1_s6c2_c_002f46f0_vp(void * a0) { (void)a0; }
void av1_s6c2_c_002f4aa8_vp(void * a0) { (void)a0; }
void * av1_s6c2_c_002fb570_p0(void) { return NULL; }
void * av1_s6c2_c_002fb578_pp(void * a0) { (void)a0; return NULL; }
void av1_s6c2_c_002fbaa8_vpi(void * a0, s32 a1) { (void)a0; (void)a1; }
void * av1_s6c2_c_0030baa0_pppp(void * a0, void * a1, void * a2) { (void)a0; (void)a1; (void)a2; return NULL; }
void * av1_s6c2_c_0030bb68_pp(void * a0) { (void)a0; return NULL; }
void av1_s6c2_c_0030d218_vii(s32 a0, s32 a1) { (void)a0; (void)a1; }
void * av1_s6c2_c_0030d3d0_pp(void * a0) { (void)a0; return NULL; }
void av1_s6c2_c_0030e208_vif(s32 a0, f32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_0030e4f8_vp(void * a0) { (void)a0; }
void av1_s6c2_c_0030f088_vpp(void * a0, void * a1) { (void)a0; (void)a1; }
void av1_s6c2_c_00311710_vif(s32 a0, f32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_00311848_vif(s32 a0, f32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_00311980_vpf(void * a0, f32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_00312278_vpff(void * a0, f32 a1, f32 a2) { (void)a0; (void)a1; (void)a2; }
void * av1_s6c2_c_0031e588_pp(void * a0) { (void)a0; return NULL; }
void * av1_s6c2_c_0031e5b0_pp(void * a0) { (void)a0; return NULL; }
void * av1_s6c2_c_0031ee90_pi(s32 a0) { (void)a0; return NULL; }
void av1_s6c2_c_00323d68_vpi(void * a0, s32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_00327f48_vif(s32 a0, f32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_00328098_vif(s32 a0, f32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_003281e8_vif(s32 a0, f32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_003290d8_vpfff(void * a0, f32 a1, f32 a2, f32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
void av1_s6c2_c_0032a688_vif(s32 a0, f32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_0032cd78_vpiif(void * a0, s32 a1, s32 a2, f32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
void av1_s6c2_c_0032d6e8_vp(void * a0) { (void)a0; }
void av1_s6c2_c_0032d7e0_vp(void * a0) { (void)a0; }
void av1_s6c2_c_0032f0a8_vif(s32 a0, f32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_0032f0d0_vp(void * a0) { (void)a0; }
void * av1_s6c2_c_0032f178_p0(void) { return NULL; }
void * av1_s6c2_c_0032f180_pp(void * a0) { (void)a0; return NULL; }
void av1_s6c2_c_0032f820_vp(void * a0) { (void)a0; }
void * av1_s6c2_c_00330460_ppp(void * a0, void * a1) { (void)a0; (void)a1; return NULL; }
void * av1_s6c2_c_00331230_ppp(void * a0, void * a1) { (void)a0; (void)a1; return NULL; }
void * av1_s6c2_c_00331358_ppp(void * a0, void * a1) { (void)a0; (void)a1; return NULL; }
void av1_s6c2_c_003342d0_vpi(void * a0, s32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_00334390_vp(void * a0) { (void)a0; }
void av1_s6c2_c_00334eb8_vp(void * a0) { (void)a0; }
void av1_s6c2_c_003350b8_vp(void * a0) { (void)a0; }
void av1_s6c2_c_003350d0_vpi(void * a0, s32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_00335588_vp(void * a0) { (void)a0; }
void av1_s6c2_c_00335660_vppppp(void * a0, void * a1, void * a2, void * a3, void * a4) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; }
void av1_s6c2_c_00336818_vp(void * a0) { (void)a0; }
void av1_s6c2_c_00337630_vp(void * a0) { (void)a0; }
void av1_s6c2_c_00338a98_vp(void * a0) { (void)a0; }
void av1_s6c2_c_00339598_vp(void * a0) { (void)a0; }
void av1_s6c2_c_00339840_vp(void * a0) { (void)a0; }
void av1_s6c2_c_0033f4a0_vpp(void * a0, void * a1) { (void)a0; (void)a1; }
void av1_s6c2_c_0033f5a8_vpp(void * a0, void * a1) { (void)a0; (void)a1; }
void av1_s6c2_c_0033f680_vp(void * a0) { (void)a0; }
void av1_s6c2_c_0033f8b8_vp(void * a0) { (void)a0; }
void av1_s6c2_c_003402e0_vpff(void * a0, f32 a1, f32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s6c2_c_00340e98_vp(void * a0) { (void)a0; }
void av1_s6c2_c_00340f10_vp(void * a0) { (void)a0; }
void av1_s6c2_c_00343538_vp(void * a0) { (void)a0; }
void av1_s6c2_c_00345770_vpf(void * a0, f32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_003457c8_vpf(void * a0, f32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_00345c70_vp(void * a0) { (void)a0; }
void av1_s6c2_c_0034b9f8_vp(void * a0) { (void)a0; }
void av1_s6c2_c_0034bde8_vpp(void * a0, void * a1) { (void)a0; (void)a1; }
void av1_s6c2_c_0034c190_vpp(void * a0, void * a1) { (void)a0; (void)a1; }
f32 av1_s6c2_c_0034c250_fi(s32 a0) { (void)a0; return 0.0f; }
f32 av1_s6c2_c_0034c2c8_fi(s32 a0) { (void)a0; return 0.0f; }
void av1_s6c2_c_0034cb28_vp(void * a0) { (void)a0; }
void * av1_s6c2_c_0034de08_ppp(void * a0, void * a1) { (void)a0; (void)a1; return NULL; }
void av1_s6c2_c_0034e260_vpf(void * a0, f32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_0034e2a8_vif(s32 a0, f32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_0034e2e0_vii(s32 a0, s32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_0034f628_vii(s32 a0, s32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_0034fb78_vii(s32 a0, s32 a1) { (void)a0; (void)a1; }
void * av1_s6c2_c_0034ff80_p0(void) { return NULL; }
void * av1_s6c2_c_00350320_p0(void) { return NULL; }
void * av1_s6c2_c_003505f8_ppp(void * a0, void * a1) { (void)a0; (void)a1; return NULL; }
void * av1_s6c2_c_00350760_ppp(void * a0, void * a1) { (void)a0; (void)a1; return NULL; }
void av1_s6c2_c_003507d0_vppf(void * a0, void * a1, f32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s6c2_c_00350810_vppf(void * a0, void * a1, f32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s6c2_c_00350850_vppff(void * a0, void * a1, f32 a2, f32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
void * av1_s6c2_c_00350938_ppp(void * a0, void * a1) { (void)a0; (void)a1; return NULL; }
void * av1_s6c2_c_00350958_p0(void) { return NULL; }
void av1_s6c2_c_003509e0_vp(void * a0) { (void)a0; }
void * av1_s6c2_c_00350b38_ppp(void * a0, void * a1) { (void)a0; (void)a1; return NULL; }
void av1_s6c2_c_00350d68_vp(void * a0) { (void)a0; }
void av1_s6c2_c_003517c8_vi(s32 a0) { (void)a0; }
void av1_s6c2_c_00351810_vi(s32 a0) { (void)a0; }
void av1_s6c2_c_00352960_vpf(void * a0, f32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_00352ae0_vpq(void * a0, av1_s6c2_u128 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_00352af0_vpp(void * a0, void * a1) { (void)a0; (void)a1; }
void av1_s6c2_c_00352b10_vpq(void * a0, av1_s6c2_u128 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_00352b38_vpp(void * a0, void * a1) { (void)a0; (void)a1; }
void av1_s6c2_c_00352b70_vpf(void * a0, f32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_00352ba8_vpf(void * a0, f32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_00352be0_vpf(void * a0, f32 a1) { (void)a0; (void)a1; }
void * av1_s6c2_c_003535c0_pp(void * a0) { (void)a0; return NULL; }
void * av1_s6c2_c_003535e0_pp(void * a0) { (void)a0; return NULL; }
void av1_s6c2_c_003536f0_vp(void * a0) { (void)a0; }
void av1_s6c2_c_003537f0_vpf(void * a0, f32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_00353860_vpff(void * a0, f32 a1, f32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s6c2_c_003538b0_vpf(void * a0, f32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_003538e0_vii(s32 a0, s32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_003553c8_v0(void) {  }
void av1_s6c2_c_003555a8_v0(void) {  }
void av1_s6c2_c_00355698_vpi(void * a0, s32 a1) { (void)a0; (void)a1; }
void * av1_s6c2_c_003556e8_pp(void * a0) { (void)a0; return NULL; }
void av1_s6c2_c_00355a90_vp(void * a0) { (void)a0; }
void av1_s6c2_c_0035a2a0_vi(s32 a0) { (void)a0; }
void av1_s6c2_c_0035a440_vi(s32 a0) { (void)a0; }
void av1_s6c2_c_003626e8_vp(void * a0) { (void)a0; }
void av1_s6c2_c_00362bd0_vp(void * a0) { (void)a0; }
void * av1_s6c2_c_00362c08_ppp(void * a0, void * a1) { (void)a0; (void)a1; return NULL; }
void av1_s6c2_c_00362ca0_vpp(void * a0, void * a1) { (void)a0; (void)a1; }
void av1_s6c2_c_00363058_vp(void * a0) { (void)a0; }
void av1_s6c2_c_00363060_vpi(void * a0, s32 a1) { (void)a0; (void)a1; }
void av1_s6c2_c_00363670_vp(void * a0) { (void)a0; }
void * av1_s6c2_c_00376de8_ppii(void * a0, s32 a1, s32 a2) { (void)a0; (void)a1; (void)a2; return NULL; }
void * av1_s6c2_c_00377800_pp(void * a0) { (void)a0; return NULL; }
void av1_s6c2_c_00380c84_vpii(void * a0, s32 a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s6c2_c_00380ef8_vpp(void * a0, void * a1) { (void)a0; (void)a1; }
void * av1_s6c2_c_003811d0_pip(s32 a0, void * a1) { (void)a0; (void)a1; return NULL; }
void * av1_s6c2_c_003811d0_ppp(void * a0, void * a1) { (void)a0; (void)a1; return NULL; }
void av1_s6c2_c_0038131c_vpp(void * a0, void * a1) { (void)a0; (void)a1; }
void * av1_s6c2_c_00381438_pp(void * a0) { (void)a0; return NULL; }
void av1_s6c2_c_00383070_vppp(void * a0, void * a1, void * a2) { (void)a0; (void)a1; (void)a2; }
void * av1_s6c2_c_00383178_pi(s32 a0) { (void)a0; return NULL; }
void * av1_s6c2_c_003831b8_pi(s32 a0) { (void)a0; return NULL; }
void * av1_s6c2_c_00383240_pp(void * a0) { (void)a0; return NULL; }

u32 av1_s6c2_ext_00426fb8_u32 = 0;
u32 av1_s6c2_ext_0042820c_u32 = 0;
u32 av1_s6c2_ext_0042861c_u32 = 0;
u32 av1_s6c2_ext_0042a900_u32 = 0;
u32 av1_s6c2_ext_0042b988_u32 = 0;
u32 av1_s6c2_ext_0042cdbc_u32 = 0;
u32 av1_s6c2_ext_0042cdc0_u32 = 0;
u32 av1_s6c2_ext_0042ce30_u32 = 0;
u32 av1_s6c2_gp_004214c4_u32 = 0;
u32 av1_s6c2_gp_004214c8_u32 = 0;
u32 av1_s6c2_gp_00421628_u32 = 0;
u32 av1_s6c2_gp_00421f38_u32 = 0;
u32 av1_s6c2_gp_0042429c_u32 = 0;
u32 av1_s6c2_gp_004289dc_u32 = 0;
u32 av1_s6c2_gp_004289f8_u32 = 0;
u32 av1_s6c2_gp_00428b10_u32 = 0;
u32 av1_s6c2_gp_00428b14_u32 = 0;
u32 av1_s6c2_gp_00428b18_u32 = 0;
u32 av1_s6c2_gp_00428b1c_u32 = 0;
u32 av1_s6c2_gp_00429030_u32 = 0;
u32 av1_s6c2_gp_00429820_u32 = 0;
u32 av1_s6c2_gp_00429824_u32 = 0;
u8 av1_s6c2_gp_00429828_u8 = 0;
u8 av1_s6c2_gp_0042ce50_u8 = 0;
u8 av1_s6c2_gp_0042ce70_u8 = 0;
u8 av1_s6c2_gp_0042cfc0_u8 = 0;
u8 av1_s6c2_lui_0018d778_arr[16];
u8 av1_s6c2_lui_003f0ed0_arr[16];
u8 av1_s6c2_lui_003f0ef0_arr[16];
u8 av1_s6c2_lui_003fccc8_arr[16];
u8 av1_s6c2_lui_00401340_arr[16];
u8 av1_s6c2_lui_00403348_arr[16];
u8 av1_s6c2_lui_00403690_arr[16];
u8 av1_s6c2_lui_00403d58_arr[16];
u8 av1_s6c2_lui_00403e70_arr[16];
u8 av1_s6c2_lui_004042f0_arr[16];
u8 av1_s6c2_lui_00408580_arr[16];
u8 av1_s6c2_lui_00408eb0_arr[16];
u8 av1_s6c2_lui_00410f30_arr[16];
u8 av1_s6c2_lui_00411010_arr[16];
u8 av1_s6c2_lui_004116f8_arr[16];
u8 av1_s6c2_lui_004117a0_arr[16];
u8 av1_s6c2_lui_004117c8_arr[16];
u8 av1_s6c2_lui_00413398_arr[16];
u8 av1_s6c2_lui_00413440_arr[16];
u8 av1_s6c2_lui_00413ed8_arr[16];
u8 av1_s6c2_lui_00413f28_arr[16];
u8 av1_s6c2_lui_00414290_arr[16];
u8 av1_s6c2_lui_00414798_arr[16];
u8 av1_s6c2_lui_00414858_arr[16];
u8 av1_s6c2_lui_00416020_arr[16];
u8 av1_s6c2_lui_004180b0_arr[16];
u8 av1_s6c2_lui_00419698_arr[16];
u8 av1_s6c2_lui_00419770_arr[16];
u8 av1_s6c2_lui_004198b0_arr[16];
u8 av1_s6c2_lui_004199d0_arr[16];
u8 av1_s6c2_lui_00419fa8_arr[16];
u8 av1_s6c2_lui_0041a178_arr[16];
u8 av1_s6c2_lui_0041a1e0_arr[16];
u8 av1_s6c2_lui_0041a3e0_arr[16];
u8 av1_s6c2_lui_0041ce20_arr[16];
u8 av1_s6c2_lui_00422018_arr[16];
u8 av1_s6c2_lui_00423c68_arr[16];
u8 av1_s6c2_lui_00423ea8_arr[16];
u8 av1_s6c2_lui_00426430_arr[16];
u8 av1_s6c2_lui_00426520_arr[16];
u8 av1_s6c2_lui_0042b178_arr[16];
u8 av1_s6c2_lui_0042b188_arr[16];
u8 av1_s6c2_lui_0042cf10_arr[16];
u8 av1_s6c2_lui_004374b0_arr[256];
u8 av1_s6c2_lui_0043f9f0_arr[16];
u8 av1_s6c2_lui_004412b4_arr[32];
u8 av1_s6c2_lui_00441374_arr[32];
u8 av1_s6c2_lui_00441388_arr[16];
u8 av1_s6c2_lui_00441394_arr[32];
u8 av1_s6c2_lui_004413b4_arr[32];
u8 av1_s6c2_lui_004442a8_arr[16];
u8 av1_s6c2_lui_00444350_arr[16];
u8 av1_s6c2_lui_00444520_arr[16];
u8 av1_s6c2_lui_00447210_arr[16];
