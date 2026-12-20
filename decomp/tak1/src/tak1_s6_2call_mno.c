#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 6 2-Call Functions (-G0 -mno-split-addresses -fno-common). */

#if defined(__mips__)
typedef u32 av1_s6c2_uptr;
typedef unsigned int av1_s6c2_u128 __attribute__((mode(TI)));
#define av1_s6c2_zero128 ((av1_s6c2_u128)0)
#else
#include <stdint.h>
#include <string.h>
typedef uintptr_t av1_s6c2_uptr;
typedef struct { u64 lo, hi; } av1_s6c2_u128;
static const av1_s6c2_u128 av1_s6c2_zero128 = { 0U, 0U };
#endif

#if defined(__mips__)
#define AV1_S6C2_NORETURN __attribute__((noreturn))
#else
#define AV1_S6C2_NORETURN
#endif

extern void av1_s6c2_c_00144800_vpp(void *, void *);
extern void av1_s6c2_c_00148640_vp(void *);
extern void av1_s6c2_c_0014b258_vpqqi(void *, av1_s6c2_u128, av1_s6c2_u128, s32);
extern void * av1_s6c2_c_0014b448_p0(void);
extern void av1_s6c2_c_0014bd10_vpp(void *, void *);
extern void * av1_s6c2_c_0014f6d0_p0(void);
extern void * av1_s6c2_c_0014f6d8_pp(void *);
extern void av1_s6c2_c_00151438_vppii(void *, void *, s32, s32);
extern void av1_s6c2_c_001515b0_vpp(void *, void *);
extern void av1_s6c2_c_00151640_vpp(void *, void *);
extern void * av1_s6c2_c_00151690_pii(s32, s32);
extern void * av1_s6c2_c_00151690_ppi(void *, s32);
extern void * av1_s6c2_c_00152438_p0(void);
extern void * av1_s6c2_c_001578a0_p0(void);
extern void av1_s6c2_c_00158400_vip(s32, void *);
extern void av1_s6c2_c_00158420_vip(s32, void *);
extern void av1_s6c2_c_00158448_vii(s32, s32);
extern void av1_s6c2_c_00158538_vii(s32, s32);
extern void * av1_s6c2_c_00158570_p0(void);
extern void * av1_s6c2_c_00158578_pp(void *);
extern void av1_s6c2_c_0015a010_vip(s32, void *);
extern void * av1_s6c2_c_0015a0d0_p0(void);
extern void av1_s6c2_c_001847e8_vpp(void *, void *);
extern void av1_s6c2_c_00186498_vp(void *);
extern void * av1_s6c2_c_0018c748_p0(void);
extern void * av1_s6c2_c_0018cca8_p0(void);
extern void av1_s6c2_c_0018fa58_vp(void *);
extern void av1_s6c2_c_00190088_vp(void *);
extern void * av1_s6c2_c_00190678_p0(void);
extern void * av1_s6c2_c_001939d0_pp(void *);
extern void av1_s6c2_c_0019d868_vp(void *);
extern void av1_s6c2_c_0019e6f8_vpi(void *, s32);
extern void * av1_s6c2_c_0019ef80_p0(void);
extern void av1_s6c2_c_0019fd00_vpf(void *, f32);
extern void av1_s6c2_c_001a48e8_vp(void *);
extern void av1_s6c2_c_001a49f0_vpf(void *, f32);
extern void av1_s6c2_c_001a4d80_vp(void *);
extern void av1_s6c2_c_001ae080_vp(void *);
extern void av1_s6c2_c_001b1000_vpp(void *, void *);
extern void av1_s6c2_c_001b1340_vp(void *);
extern void av1_s6c2_c_001b3588_vpi(void *, s32);
extern void av1_s6c2_c_001b3750_vp(void *);
extern void av1_s6c2_c_001b9550_vppfff(void *, void *, f32, f32, f32);
extern void av1_s6c2_c_001be168_viii(s32, s32, s32);
extern void av1_s6c2_c_001be308_vpi(void *, s32);
extern void av1_s6c2_c_001be468_vpi(void *, s32);
extern void av1_s6c2_c_001bea38_vpf(void *, f32);
extern void av1_s6c2_c_001bf388_vpi(void *, s32);
extern void av1_s6c2_c_001bf4e8_vpip(void *, s32, void *);
extern void av1_s6c2_c_001bf640_vpi(void *, s32);
extern void av1_s6c2_c_001c2630_vp(void *);
extern void av1_s6c2_c_001c43d8_vii(s32, s32);
extern void av1_s6c2_c_001c4750_viiii(s32, s32, s32, s32);
extern void av1_s6c2_c_001c4750_vpppi(void *, void *, void *, s32);
extern void av1_s6c2_c_001c4ad8_vpppi(void *, void *, void *, s32);
extern void av1_s6c2_c_001c70a0_vpi(void *, s32);
extern void av1_s6c2_c_001c7128_vpi(void *, s32);
extern void av1_s6c2_c_001cee08_vpp(void *, void *);
extern void av1_s6c2_c_001cee70_vpp(void *, void *);
extern void av1_s6c2_c_001d2e08_vppp(void *, void *, void *);
extern void av1_s6c2_c_001d3248_vp(void *);
extern void av1_s6c2_c_001d6418_vp(void *);
extern void av1_s6c2_c_001e1640_vi(s32);
extern void * av1_s6c2_c_001f1420_p0(void);
extern void * av1_s6c2_c_001f1be0_pp(void *);
extern void av1_s6c2_c_001f2348_vpfff(void *, f32, f32, f32);
extern f32 av1_s6c2_c_001f4278_fii(s32, s32);
extern void av1_s6c2_c_001f9898_vii(s32, s32);
extern void * av1_s6c2_c_001fe190_piii(s32, s32, s32);
extern void * av1_s6c2_c_002126d0_pf(f32);
extern void * av1_s6c2_c_00212b58_p0(void);
extern void av1_s6c2_c_00214640_vp(void *);
extern void * av1_s6c2_c_00214698_p0_nr(void) AV1_S6C2_NORETURN;
extern void av1_s6c2_c_00214698_v0_nr(void) AV1_S6C2_NORETURN;
extern void * av1_s6c2_c_00217e58_pppp(void *, void *, void *);
extern void * av1_s6c2_c_0021ca78_piii(s32, s32, s32);
extern void av1_s6c2_c_0021d098_vi(s32);
extern void av1_s6c2_c_0021d098_vp(void *);
extern void * av1_s6c2_c_0021d158_pi(s32);
extern void * av1_s6c2_c_0021d208_pp(void *);
extern void av1_s6c2_c_0021d2b8_vi(s32);
extern void av1_s6c2_c_0021d2b8_vp(void *);
extern void av1_s6c2_c_0021d348_vi(s32);
extern void av1_s6c2_c_0021d348_vp(void *);
extern void av1_s6c2_c_00224a40_vpf(void *, f32);
extern void * av1_s6c2_c_00226b80_pii(s32, s32);
extern void av1_s6c2_c_002271f8_vif(s32, f32);
extern void av1_s6c2_c_0022bfb0_vppp(void *, void *, void *);
extern void * av1_s6c2_c_0022cf20_ppp(void *, void *);
extern void * av1_s6c2_c_0022efe8_ppp(void *, void *);
extern void av1_s6c2_c_00233cd0_vipi(s32, void *, s32);
extern void av1_s6c2_c_00251538_vppp(void *, void *, void *);
extern void av1_s6c2_c_002515a0_vppf(void *, void *, f32);
extern void av1_s6c2_c_002517a0_vppf(void *, void *, f32);
extern void av1_s6c2_c_00251ab8_vpppf(void *, void *, void *, f32);
extern void av1_s6c2_c_00258488_vpp(void *, void *);
extern void av1_s6c2_c_00258f30_vppi(void *, void *, s32);
extern void av1_s6c2_c_0025d390_vii(s32, s32);
extern void av1_s6c2_c_0026c6a8_vp(void *);
extern void av1_s6c2_c_0026e178_vpp(void *, void *);
extern void av1_s6c2_c_0026e1f8_vpp(void *, void *);
extern void av1_s6c2_c_002712c0_vp(void *);
extern void av1_s6c2_c_00272c80_vfff(f32, f32, f32);
extern void av1_s6c2_c_002735f0_vpf(void *, f32);
extern void av1_s6c2_c_00275c48_vf(f32);
extern void av1_s6c2_c_00275c50_vp(void *);
extern void av1_s6c2_c_00286568_vpp(void *, void *);
extern void av1_s6c2_c_00286720_vii(s32, s32);
extern void * av1_s6c2_c_002867a0_ppii(void *, s32, s32);
extern void av1_s6c2_c_00286a30_vi(s32);
extern void av1_s6c2_c_00286a30_vp(void *);
extern void av1_s6c2_c_00286dc0_vpp(void *, void *);
extern void av1_s6c2_c_00287190_vp(void *);
extern void av1_s6c2_c_00287330_vip(s32, void *);
extern void av1_s6c2_c_00287370_vip(s32, void *);
extern void av1_s6c2_c_00288480_vp(void *);
extern void * av1_s6c2_c_002884f0_pp(void *);
extern void av1_s6c2_c_00288988_vp(void *);
extern void av1_s6c2_c_002889f0_vpipiiii(void *, s32, void *, s32, s32, s32, s32);
extern void av1_s6c2_c_002889f0_vpipipii(void *, s32, void *, s32, void *, s32, s32);
extern void av1_s6c2_c_00288b30_vpipiii(void *, s32, void *, s32, s32, s32);
extern void av1_s6c2_c_00288bb0_vii(s32, s32);
extern void av1_s6c2_c_00288be0_vi(s32);
extern void av1_s6c2_c_0028a6d0_vpp(void *, void *);
extern void av1_s6c2_c_0028a6f0_vpp(void *, void *);
extern void av1_s6c2_c_0028a9a0_vpi(void *, s32);
extern void av1_s6c2_c_0028aae8_vpi(void *, s32);
extern void av1_s6c2_c_0028b240_vp(void *);
extern void av1_s6c2_c_0028b988_v0(void);
extern void av1_s6c2_c_0028b998_v0(void);
extern void * av1_s6c2_c_0028c110_ppii(void *, s32, s32);
extern void av1_s6c2_c_0028cfa0_vpi(void *, s32);
extern void * av1_s6c2_c_0028d5c0_pippi(s32, void *, void *, s32);
extern void * av1_s6c2_c_0028d828_pp(void *);
extern void av1_s6c2_c_0028d940_vpi(void *, s32);
extern void * av1_s6c2_c_0028e020_ppp(void *, void *);
extern void av1_s6c2_c_0028e390_vp(void *);
extern void av1_s6c2_c_0028e3a0_vp(void *);
extern void av1_s6c2_c_0028e3b0_vp(void *);
extern void av1_s6c2_c_0028eed8_vpi(void *, s32);
extern void av1_s6c2_c_00297838_vi(s32);
extern void av1_s6c2_c_002979a0_vip(s32, void *);
extern void * av1_s6c2_c_00298290_pp(void *);
extern void * av1_s6c2_c_00298bb0_pppp(void *, void *, void *);
extern void * av1_s6c2_c_00298c70_pip(s32, void *);
extern void av1_s6c2_c_0029cf08_vp(void *);
extern void av1_s6c2_c_002a4520_vp(void *);
extern void av1_s6c2_c_002aa0b8_vp(void *);
extern void * av1_s6c2_c_002ad0c0_p0(void);
extern void av1_s6c2_c_002b2c90_vi(s32);
extern void av1_s6c2_c_002b2cd8_vi(s32);
extern void av1_s6c2_c_002b2da0_vi(s32);
extern void av1_s6c2_c_002b4e00_vp(void *);
extern void av1_s6c2_c_002b7bf8_vi(s32);
extern void av1_s6c2_c_002b7bf8_vp(void *);
extern void av1_s6c2_c_002b7c70_vii(s32, s32);
extern void av1_s6c2_c_002b7cb8_vp(void *);
extern void av1_s6c2_c_002b7d08_vpi(void *, s32);
extern void av1_s6c2_c_002b8838_vpii(void *, s32, s32);
extern void av1_s6c2_c_002b88a8_vpii(void *, s32, s32);
extern void * av1_s6c2_c_002b8ad0_ppi(void *, s32);
extern void av1_s6c2_c_002b8ca8_vppp(void *, void *, void *);
extern void av1_s6c2_c_002b94d8_vppp(void *, void *, void *);
extern void av1_s6c2_c_002b94f8_vppp(void *, void *, void *);
extern void av1_s6c2_c_002bdf98_vppi(void *, void *, s32);
extern void av1_s6c2_c_002bdf98_vppp(void *, void *, void *);
extern void av1_s6c2_c_002bdfe0_vppf(void *, void *, f32);
extern void * av1_s6c2_c_002be098_pip(s32, void *);
extern void * av1_s6c2_c_002be098_ppp(void *, void *);
extern void av1_s6c2_c_002be098_vpp(void *, void *);
extern f32 av1_s6c2_c_002be0f8_fip(s32, void *);
extern f32 av1_s6c2_c_002be0f8_fpp(void *, void *);
extern void av1_s6c2_c_002be0f8_vpp(void *, void *);
extern void * av1_s6c2_c_002be150_pppp(void *, void *, void *);
extern void av1_s6c2_c_002be150_vppp(void *, void *, void *);
extern void av1_s6c2_c_002be1a8_vppp(void *, void *, void *);
extern void av1_s6c2_c_002be230_vppp(void *, void *, void *);
extern void av1_s6c2_c_002be2a0_vppp(void *, void *, void *);
extern void av1_s6c2_c_002be330_vppp(void *, void *, void *);
extern void * av1_s6c2_c_002beb60_pppip(void *, void *, s32, void *);
extern void av1_s6c2_c_002bf4d0_vppp(void *, void *, void *);
extern void av1_s6c2_c_002bf788_vp(void *);
extern void av1_s6c2_c_002bf918_vpp(void *, void *);
extern void * av1_s6c2_c_002bfd28_pii(s32, s32);
extern void av1_s6c2_c_002bfd60_vi(s32);
extern void * av1_s6c2_c_002c09a8_pipp(s32, void *, void *);
extern void av1_s6c2_c_002c1858_vif(s32, f32);
extern void av1_s6c2_c_002c1878_vif(s32, f32);
extern f32 av1_s6c2_c_002c3378_ff(f32);
extern void av1_s6c2_c_002c5568_vpip(void *, s32, void *);
extern void av1_s6c2_c_002c55c0_vpp(void *, void *);
extern void av1_s6c2_c_002c5ad0_vpp(void *, void *);
extern void * av1_s6c2_c_002c5ea0_ppi(void *, s32);
extern void av1_s6c2_c_002c6650_vp(void *);
extern void av1_s6c2_c_002c66b0_vpp(void *, void *);
extern void av1_s6c2_c_002c6d20_vp(void *);
extern void * av1_s6c2_c_002d1438_ppppppf(void *, void *, void *, void *, void *, f32);
extern void * av1_s6c2_c_002d15b8_pppppif(void *, void *, void *, void *, s32, f32);
extern void * av1_s6c2_c_002d1c38_ppp(void *, void *);
extern void av1_s6c2_c_002d1db0_vppp(void *, void *, void *);
extern f32 av1_s6c2_c_002d27d0_fi(s32);
extern void * av1_s6c2_c_002d2a80_pp(void *);
extern void av1_s6c2_c_002db8b8_vi(s32);
extern void av1_s6c2_c_002db9f8_vip(s32, void *);
extern void av1_s6c2_c_002dc8b8_vpf(void *, f32);
extern void av1_s6c2_c_002dccf0_viiiii(s32, s32, s32, s32, s32);
extern void * av1_s6c2_c_002dcdb8_ppi(void *, s32);
extern void av1_s6c2_c_002dd0b8_vpii(void *, s32, s32);
extern void * av1_s6c2_c_002ddef8_pp(void *);
extern void av1_s6c2_c_002de4f8_vpip(void *, s32, void *);
extern void * av1_s6c2_c_002ded38_pi(s32);
extern void av1_s6c2_c_002df690_vp(void *);
extern void av1_s6c2_c_002ef368_vip(s32, void *);
extern void av1_s6c2_c_002eff58_vp(void *);
extern void av1_s6c2_c_002eff90_vp(void *);
extern void * av1_s6c2_c_002effd8_p0(void);
extern void * av1_s6c2_c_002effe0_pp(void *);
extern void * av1_s6c2_c_002fb570_p0(void);
extern void * av1_s6c2_c_002fb578_pp(void *);
extern void av1_s6c2_c_0030d218_vii(s32, s32);
extern void * av1_s6c2_c_0030d3d0_pp(void *);
extern void av1_s6c2_c_0030e208_vif(s32, f32);
extern void av1_s6c2_c_0030e4f8_vp(void *);
extern void av1_s6c2_c_0030f088_vpp(void *, void *);
extern void av1_s6c2_c_00311710_vif(s32, f32);
extern void av1_s6c2_c_00311848_vif(s32, f32);
extern void av1_s6c2_c_00311980_vpf(void *, f32);
extern void av1_s6c2_c_00312278_vpff(void *, f32, f32);
extern void * av1_s6c2_c_0031e588_pp(void *);
extern void * av1_s6c2_c_0031e5b0_pp(void *);
extern void * av1_s6c2_c_0031ee90_pi(s32);
extern void av1_s6c2_c_00323d68_vpi(void *, s32);
extern void av1_s6c2_c_00327f48_vif(s32, f32);
extern void av1_s6c2_c_00328098_vif(s32, f32);
extern void av1_s6c2_c_003281e8_vif(s32, f32);
extern void av1_s6c2_c_003290d8_vpfff(void *, f32, f32, f32);
extern void av1_s6c2_c_0032a688_vif(s32, f32);
extern void av1_s6c2_c_0032cd78_vpiif(void *, s32, s32, f32);
extern void av1_s6c2_c_0032d6e8_vp(void *);
extern void av1_s6c2_c_0032d7e0_vp(void *);
extern void av1_s6c2_c_0032f0a8_vif(s32, f32);
extern void av1_s6c2_c_0032f0d0_vp(void *);
extern void * av1_s6c2_c_0032f178_p0(void);
extern void * av1_s6c2_c_0032f180_pp(void *);
extern void av1_s6c2_c_0032f820_vp(void *);
extern void * av1_s6c2_c_00330460_ppp(void *, void *);
extern void * av1_s6c2_c_00331230_ppp(void *, void *);
extern void * av1_s6c2_c_00331358_ppp(void *, void *);
extern void av1_s6c2_c_00334eb8_vp(void *);
extern void av1_s6c2_c_00335660_vppppp(void *, void *, void *, void *, void *);
extern void av1_s6c2_c_00336818_vp(void *);
extern void av1_s6c2_c_00337630_vp(void *);
extern void av1_s6c2_c_00338a98_vp(void *);
extern void av1_s6c2_c_00339598_vp(void *);
extern void av1_s6c2_c_0033f5a8_vpp(void *, void *);
extern void av1_s6c2_c_0033f680_vp(void *);
extern void av1_s6c2_c_0033f8b8_vp(void *);
extern void av1_s6c2_c_003402e0_vpff(void *, f32, f32);
extern void av1_s6c2_c_00340e98_vp(void *);
extern void av1_s6c2_c_00340f10_vp(void *);
extern void av1_s6c2_c_00345770_vpf(void *, f32);
extern void av1_s6c2_c_003457c8_vpf(void *, f32);
extern void av1_s6c2_c_0034b9f8_vp(void *);
extern void av1_s6c2_c_0034bde8_vpp(void *, void *);
extern void av1_s6c2_c_0034c190_vpp(void *, void *);
extern f32 av1_s6c2_c_0034c250_fi(s32);
extern f32 av1_s6c2_c_0034c2c8_fi(s32);
extern void * av1_s6c2_c_0034de08_ppp(void *, void *);
extern void av1_s6c2_c_0034e260_vpf(void *, f32);
extern void av1_s6c2_c_0034e2a8_vif(s32, f32);
extern void av1_s6c2_c_0034e2e0_vii(s32, s32);
extern void av1_s6c2_c_0034f628_vii(s32, s32);
extern void av1_s6c2_c_0034fb78_vii(s32, s32);
extern void * av1_s6c2_c_0034ff80_p0(void);
extern void * av1_s6c2_c_00350320_p0(void);
extern void * av1_s6c2_c_003505f8_ppp(void *, void *);
extern void * av1_s6c2_c_00350760_ppp(void *, void *);
extern void av1_s6c2_c_003507d0_vppf(void *, void *, f32);
extern void av1_s6c2_c_00350810_vppf(void *, void *, f32);
extern void av1_s6c2_c_00350850_vppff(void *, void *, f32, f32);
extern void * av1_s6c2_c_00350938_ppp(void *, void *);
extern void * av1_s6c2_c_00350958_p0(void);
extern void * av1_s6c2_c_00350b38_ppp(void *, void *);
extern void av1_s6c2_c_00352960_vpf(void *, f32);
extern void av1_s6c2_c_00352ae0_vpq(void *, av1_s6c2_u128);
extern void av1_s6c2_c_00352af0_vpp(void *, void *);
extern void av1_s6c2_c_00352b10_vpq(void *, av1_s6c2_u128);
extern void av1_s6c2_c_00352b38_vpp(void *, void *);
extern void av1_s6c2_c_00352b70_vpf(void *, f32);
extern void av1_s6c2_c_00352ba8_vpf(void *, f32);
extern void av1_s6c2_c_00352be0_vpf(void *, f32);
extern void * av1_s6c2_c_003535c0_pp(void *);
extern void * av1_s6c2_c_003535e0_pp(void *);
extern void av1_s6c2_c_003537f0_vpf(void *, f32);
extern void av1_s6c2_c_00353860_vpff(void *, f32, f32);
extern void av1_s6c2_c_003538b0_vpf(void *, f32);
extern void av1_s6c2_c_003538e0_vii(s32, s32);
extern void av1_s6c2_c_003553c8_v0(void);
extern void av1_s6c2_c_003555a8_v0(void);
extern void av1_s6c2_c_00355698_vpi(void *, s32);
extern void * av1_s6c2_c_003556e8_pp(void *);
extern void av1_s6c2_c_00355a90_vp(void *);
extern void av1_s6c2_c_0035a2a0_vi(s32);
extern void av1_s6c2_c_0035a440_vi(s32);
extern void av1_s6c2_c_003626e8_vp(void *);
extern void av1_s6c2_c_00362bd0_vp(void *);
extern void * av1_s6c2_c_00362c08_ppp(void *, void *);
extern void av1_s6c2_c_00362ca0_vpp(void *, void *);
extern void av1_s6c2_c_00363670_vp(void *);
extern void * av1_s6c2_c_00376de8_ppii(void *, s32, s32);
extern void * av1_s6c2_c_00377800_pp(void *);
extern void av1_s6c2_c_00380ef8_vpp(void *, void *);
extern void * av1_s6c2_c_003811d0_pip(s32, void *);
extern void av1_s6c2_c_0038131c_vpp(void *, void *);
extern void * av1_s6c2_c_00381438_pp(void *);
extern void av1_s6c2_c_00383070_vppp(void *, void *, void *);
extern void * av1_s6c2_c_00383178_pi(s32);
extern void * av1_s6c2_c_003831b8_pi(s32);
extern void * av1_s6c2_c_00383240_pp(void *);

extern u32 av1_s6c2_ext_00426fb8_u32;
extern u32 av1_s6c2_ext_0042820c_u32;
extern u32 av1_s6c2_ext_0042861c_u32;
extern u32 av1_s6c2_ext_0042a900_u32;
extern u32 av1_s6c2_ext_0042b988_u32;
extern u32 av1_s6c2_ext_0042cdbc_u32;
extern u32 av1_s6c2_ext_0042cdc0_u32;
extern u32 av1_s6c2_ext_0042ce30_u32;

void av1_s6c2_fn_0010db10(u8 * a0) {
    s32 phi_0010db38_r4;
    if ((*(s32 *)(a0 + 48)) == 0) {
        phi_0010db38_r4 = (*(s32 *)(a0 + 52));
        goto L_0010db38;
    }
    av1_s6c2_c_002b2da0_vi((*(s32 *)(a0 + 48)));
    phi_0010db38_r4 = (*(s32 *)(a0 + 52));
L_0010db38:;
    if (phi_0010db38_r4 == 0) {
        *(u32 *)(a0 + 52) = 0;
        goto L_0010db4c;
    }
    av1_s6c2_c_002b2da0_vi(phi_0010db38_r4);
    *(u32 *)(a0 + 52) = 0;
L_0010db4c:;
    *(u32 *)(a0 + 48) = 0;
}

void av1_s6c2_fn_0010e1c8(u8 * a0, u8 * a1) {
    if ((*(s32 *)a0) != 0) {
        av1_s6c2_c_002b2da0_vi((*(s32 *)a0));
    }
    if (((u32)(av1_s6c2_uptr)a1 & 1) != 0) {
        av1_s6c2_c_0021d2b8_vp(a0);
    }
}

void av1_s6c2_fn_0010e9a0(u8 * a0, u8 * a1) {
    if ((*(s32 *)a0) != 0) {
        if (a1 != NULL) {
            av1_s6c2_c_002b2c90_vi((*(s32 *)a0));
        } else {
            av1_s6c2_c_002b2cd8_vi((*(s32 *)a0));
        }
    }
}

void * av1_s6c2_fn_00122670(u8 * a0, u8 * a1) {
    u8 *r0;
    (void)a0;
    r0 = av1_s6c2_c_0028c110_ppii(a1, 0, 0);
    av1_s6c2_c_0028d940_vpi(r0, 1);
    return r0;
}

void av1_s6c2_fn_00127740(u8 * a0, u8 * a1) {
    *(u8 *)(a0 + 27333) = (u32)(av1_s6c2_uptr)a1;
    if (a1 != NULL) {
        av1_s6c2_c_00340e98_vp((a0 + (s32)16880));
    } else {
        av1_s6c2_c_00340f10_vp((a0 + (s32)16880));
    }
}

void av1_s6c2_fn_001277d0(u8 * a0, u8 * a1) {
    *(u8 *)(a0 + 27334) = (u32)(av1_s6c2_uptr)a1;
    if (a1 != NULL) {
        av1_s6c2_c_00340e98_vp((a0 + (s32)17392));
    } else {
        av1_s6c2_c_00340f10_vp((a0 + (s32)17392));
    }
}

void av1_s6c2_fn_0012e188(u8 * a0) {
    av1_s6c2_c_0033f8b8_vp((a0 + (s32)5616));
    av1_s6c2_c_0033f8b8_vp((a0 + (s32)6048));
}

void av1_s6c2_fn_00144778(u8 * a0) {
    u8 *r0;
    r0 = av1_s6c2_c_0021ca78_piii(272, 16, 0);
    if (r0 != NULL) {
        av1_s6c2_c_00144800_vpp(r0, a0);
    }
}

void av1_s6c2_fn_00148718(u8 * a0, av1_s6c2_u128 a1, av1_s6c2_u128 a2) {
    av1_s6c2_c_00148640_vp(a0);
    av1_s6c2_c_0014b258_vpqqi(a0, a1, a2, 0);
}

s32 av1_s6c2_fn_0014b450(u8 * a0) {
    u8 *r0;
    u8 *r1;
    r0 = av1_s6c2_c_0014b448_p0();
    r1 = av1_s6c2_c_0014f6d8_pp(a0);
    return ((u32)(av1_s6c2_uptr)r0 + (u32)(av1_s6c2_uptr)r1);
}

void av1_s6c2_fn_0014b868(u8 * a0) {
    u8 *r0;
    r0 = av1_s6c2_c_0021ca78_piii(96, 16, 0);
    if (r0 != NULL) {
        av1_s6c2_c_0014bd10_vpp(r0, a0);
    }
}

s32 av1_s6c2_fn_0014f6d8(u8 * a0) {
    u8 *r0;
    u8 *r1;
    r0 = av1_s6c2_c_0014f6d0_p0();
    r1 = av1_s6c2_c_002fb578_pp(a0);
    return ((u32)(av1_s6c2_uptr)r0 + (u32)(av1_s6c2_uptr)r1);
}

void av1_s6c2_fn_001513d8(u8 * a0, u8 * a1, u16 a2, u8 * a3) {
    if (((a2 & 65535) & 256) != 0) {
        av1_s6c2_c_002889f0_vpipipii(a0, (*(s32 *)(a0 + 44)), a1, (a2 & 65535), a3, 0, 1);
    } else {
        av1_s6c2_c_002889f0_vpipipii(a0, (*(s32 *)(a0 + 44)), a1, (a2 & 65535), a3, 0, 0);
    }
}

s32 av1_s6c2_fn_00152440(u8 * a0) {
    u8 *r0;
    u8 *r1;
    r0 = av1_s6c2_c_00152438_p0();
    r1 = av1_s6c2_c_0030d3d0_pp(a0);
    return ((u32)(av1_s6c2_uptr)r0 + (u32)(av1_s6c2_uptr)r1);
}

void av1_s6c2_fn_00153678(u8 * a0) {
    u8 * loc_0;
    loc_0 = (u8 *)(av1_s6c2_uptr)(*(s32 *)a0);
    if (loc_0 != NULL) {
        if ((*(s32 *)loc_0) != 0) {
            av1_s6c2_c_0021d2b8_vi((*(s32 *)loc_0));
        }
        av1_s6c2_c_0021d2b8_vp(loc_0);
        *(u32 *)a0 = 0;
    }
}

s32 av1_s6c2_fn_001578a8(u8 * a0) {
    u8 *r0;
    u8 *r1;
    r0 = av1_s6c2_c_001578a0_p0();
    r1 = av1_s6c2_c_0032f180_pp(a0);
    return ((u32)(av1_s6c2_uptr)r0 + (u32)(av1_s6c2_uptr)r1);
}

void av1_s6c2_fn_001584f8(u8 * a0) {
    u8 *r0;
    r0 = av1_s6c2_c_00151690_ppi((a0 + (s32)1616), 1);
    av1_s6c2_c_00151438_vppii(r0, a0, (*(s32 *)(a0 + 1876)), 0);
}

s32 av1_s6c2_fn_00158578(u8 * a0) {
    u8 *r0;
    u8 *r1;
    r0 = av1_s6c2_c_00158570_p0();
    r1 = av1_s6c2_c_0031e5b0_pp(a0);
    return ((u32)(av1_s6c2_uptr)r0 + (u32)(av1_s6c2_uptr)r1);
}

s32 av1_s6c2_fn_0015a0d8(u8 * a0) {
    u8 *r0;
    u8 *r1;
    r0 = av1_s6c2_c_0015a0d0_p0();
    r1 = av1_s6c2_c_0030d3d0_pp(a0);
    return ((u32)(av1_s6c2_uptr)r0 + (u32)(av1_s6c2_uptr)r1);
}

void av1_s6c2_fn_0015ff80(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_002bdfe0_vppf(a0, a1, (*(f32 *)(r0 + 900)));
}

void av1_s6c2_fn_001603d0(u8 * a0, u8 * a1) {
    u8 *r0;
    u8 *r1;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    r1 = av1_s6c2_c_002be098_ppp(a0, a1);
    *(u32 *)(r1 + 16524) = (u32)(av1_s6c2_uptr)r0;
}

void av1_s6c2_fn_00160420(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_001c70a0_vpi((r0 + (s32)15952), 1);
}

void av1_s6c2_fn_00160448(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_001c7128_vpi((r0 + (s32)15952), 1);
}

void av1_s6c2_fn_00160968(u8 * a0, u8 * a1) {
    u8 *r0;
    u8 *r1;
    s32 loc_0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    loc_0 = (r0 != 0);
    r1 = av1_s6c2_c_002be098_ppp(a0, a1);
    *(u8 *)r1 = (u8)loc_0;
}

void av1_s6c2_fn_00166850(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_00158400_vip((*(s32 *)(a0 + 200)), r0);
}

void av1_s6c2_fn_00166880(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_00158420_vip((*(s32 *)(a0 + 200)), r0);
}

void av1_s6c2_fn_001668b0(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_00158448_vii((*(s32 *)(a0 + 200)), (r0 != 0));
}

void av1_s6c2_fn_00167070(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_00151690_pii(((*(s32 *)(a0 + 200)) + 1616), 1);
    av1_s6c2_c_002bdf98_vppi(a0, a1, (r0 != 0));
}

void av1_s6c2_fn_001670c0(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_00158538_vii((*(s32 *)(a0 + 200)), (r0 != 0));
}

void av1_s6c2_fn_0016a3c8(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_0019d868_vp(r0);
}

void av1_s6c2_fn_0016b440(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_002dc8b8_vpf(r0, 0.0f);
}

void av1_s6c2_fn_0016b8a8(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    if (r0 != NULL) {
        av1_s6c2_c_0018fa58_vp(r0);
    }
}

void av1_s6c2_fn_0016b8d8(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    if (r0 != NULL) {
        av1_s6c2_c_00190088_vp(r0);
    }
}

void av1_s6c2_fn_0016c0c8(u8 * a0, u8 * a1) {
    av1_s6c2_u128 sp_buf[1];
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
#if defined(__mips__)
    *(u32 *)((u8 *)sp_buf) = (u32)(av1_s6c2_uptr)r0;
#else
    {
        u32 tmp_sp = (u32)(av1_s6c2_uptr)r0;
        memcpy(sp_buf, &tmp_sp, sizeof(tmp_sp));
    }
#endif
    if (r0 != NULL) {
        av1_s6c2_c_00288480_vp(((u8 *)sp_buf));
    }
}

void av1_s6c2_fn_0016c0f8(u8 * a0, u8 * a1) {
    av1_s6c2_u128 sp_buf[1];
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
#if defined(__mips__)
    *(u32 *)((u8 *)sp_buf) = (u32)(av1_s6c2_uptr)r0;
#else
    {
        u32 tmp_sp = (u32)(av1_s6c2_uptr)r0;
        memcpy(sp_buf, &tmp_sp, sizeof(tmp_sp));
    }
#endif
    if (r0 != NULL) {
        av1_s6c2_c_00288480_vp(((u8 *)sp_buf));
    }
}

void av1_s6c2_fn_0016cea0(void) {
    u8 *r0;
    r0 = av1_s6c2_c_00226b80_pii((av1_s6c2_ext_0042820c_u32 + 116), 10);
    av1_s6c2_c_001ae080_vp(r0);
}

void av1_s6c2_fn_0016ced0(u8 * a0, u8 * a1) {
    f32 r0;
    r0 = av1_s6c2_c_002be0f8_fpp(a0, a1);
    av1_s6c2_c_002271f8_vif(av1_s6c2_ext_0042820c_u32, r0);
}

void av1_s6c2_fn_0016cf28(void) {
    u8 *r0;
    r0 = av1_s6c2_c_00226b80_pii((av1_s6c2_ext_0042820c_u32 + 116), 13);
    av1_s6c2_c_001b3588_vpi(r0, 7);
    *(u8 *)(((u8 *)(av1_s6c2_uptr)av1_s6c2_ext_0042820c_u32) + 136) = (u8)0;
}

void av1_s6c2_fn_0016cf68(void) {
    u8 *r0;
    r0 = av1_s6c2_c_00226b80_pii((av1_s6c2_ext_0042820c_u32 + 116), 13);
    av1_s6c2_c_001b3750_vp(r0);
    *(u8 *)(((u8 *)(av1_s6c2_uptr)av1_s6c2_ext_0042820c_u32) + 136) = (u8)0;
}

void av1_s6c2_fn_0016dfe8(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_001c4750_viiii((*(s32 *)(r0 + 15944)), 6, 0, (*(s32 *)(((u8 *)(av1_s6c2_uptr)(((*(s32 *)(((u8 *)(av1_s6c2_uptr)(*(s32 *)(r0 + 15944))) + 816)) * 12) + (*(s32 *)(((u8 *)(av1_s6c2_uptr)(*(s32 *)(r0 + 15944))) + 784)))) + 8)));
}

void av1_s6c2_fn_0016ef70(u8 * a0, u8 * a1) {
    f32 r0;
    u8 *r1;
    r0 = av1_s6c2_c_002be0f8_fpp(a0, a1);
    r1 = av1_s6c2_c_002be098_ppp(a0, a1);
    *(f32 *)(r1 + 88) = r0;
}

void av1_s6c2_fn_0016f0e8(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_002bdfe0_vppf(a0, a1, (*(f32 *)(r0 + 88)));
}

void av1_s6c2_fn_0016f1c8(u8 * a0, u8 * a1) {
    u8 *r0;
    f32 r1;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    r1 = av1_s6c2_c_002be0f8_fpp(a0, a1);
    *(f32 *)(r0 + 96) = r1;
}

void av1_s6c2_fn_0016f218(u8 * a0, u8 * a1) {
    u8 *r0;
    f32 r1;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    r1 = av1_s6c2_c_002be0f8_fpp(a0, a1);
    *(f32 *)(r0 + 100) = r1;
}

void av1_s6c2_fn_0016f268(u8 * a0, u8 * a1) {
    u8 *r0;
    f32 r1;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    r1 = av1_s6c2_c_002be0f8_fpp(a0, a1);
    *(f32 *)(r0 + 88) = r1;
}

void av1_s6c2_fn_00174460(u8 * a0, u8 * a1) {
    f32 r0;
    r0 = av1_s6c2_c_002be0f8_fpp(a0, a1);
    av1_s6c2_c_0034e2a8_vif(av1_s6c2_ext_0042b988_u32, r0);
}

void av1_s6c2_fn_001761a0(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_0034e2e0_vii(av1_s6c2_ext_0042b988_u32, (r0 != 0));
}

void av1_s6c2_fn_001781c8(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    if ((s32)(av1_s6c2_uptr)r0 != -1) {
        av1_s6c2_c_0015a010_vip((*(s32 *)(a0 + 200)), r0);
    }
}

void av1_s6c2_fn_00178a28(u8 * a0, u8 * a1) {
    u8 *r0;
    f32 r1;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    r1 = av1_s6c2_c_002be0f8_fpp(a0, a1);
    *(f32 *)(r0 + 1388) = r1;
}

void av1_s6c2_fn_00178a78(u8 * a0, u8 * a1) {
    u8 *r0;
    f32 r1;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    r1 = av1_s6c2_c_002be0f8_fpp(a0, a1);
    *(f32 *)(r0 + 1384) = r1;
}

void av1_s6c2_fn_00179250(u8 * a0, u8 * a1) {
    u8 *r0;
    f32 r1;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    r1 = av1_s6c2_c_002be0f8_fpp(a0, a1);
    *(f32 *)(r0 + 1976) = r1;
}

void av1_s6c2_fn_001792a0(u8 * a0, u8 * a1) {
    u8 *r0;
    f32 r1;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    r1 = av1_s6c2_c_002be0f8_fpp(a0, a1);
    *(f32 *)(r0 + 1968) = r1;
}

void av1_s6c2_fn_001792f0(u8 * a0, u8 * a1) {
    u8 *r0;
    f32 r1;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    r1 = av1_s6c2_c_002be0f8_fpp(a0, a1);
    *(f32 *)(r0 + 1984) = r1;
}

void av1_s6c2_fn_00179340(u8 * a0, u8 * a1) {
    u8 *r0;
    f32 r1;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    r1 = av1_s6c2_c_002be0f8_fpp(a0, a1);
    *(f32 *)(r0 + 1972) = r1;
}

void av1_s6c2_fn_00179390(u8 * a0, u8 * a1) {
    u8 *r0;
    u8 *r1;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    r1 = av1_s6c2_c_002be098_ppp(a0, a1);
    *(u32 *)(r0 + 1988) = (u32)(av1_s6c2_uptr)r1;
}

void av1_s6c2_fn_0017ad90(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_002bdf98_vppi(a0, a1, (((s32)(*(s32 *)(((u8 *)(av1_s6c2_uptr)(*(s32 *)(r0 + 164))) + 260)) >> 2) & 1));
}

void av1_s6c2_fn_0017cef8(u8 * a0, u8 * a1) {
    u8 *r0;
    u8 *r1;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    r1 = av1_s6c2_c_002be098_ppp(a0, a1);
    *(u32 *)(r1 + 1464) = (*(s32 *)(r0 + 164));
}

void av1_s6c2_fn_0017e3c0(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002ad0c0_p0();
    av1_s6c2_c_002bdf98_vppp(a0, a1, r0);
}

void av1_s6c2_fn_0017edd8(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_002bdf98_vppi(a0, a1, (*(s32 *)(r0 + 4)));
}

void av1_s6c2_fn_00180170(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_002bdf98_vppi(a0, a1, ((u32)((*(s32 *)(r0 + 812)) ^ 6) < (u32)1));
}

void av1_s6c2_fn_001801b8(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_002bdf98_vppi(a0, a1, (((s32)(*(s32 *)(r0 + 660)) < (s32)3) ^ 1));
}

void av1_s6c2_fn_00180410(u8 * a0, u8 * a1) {
    u8 *r0;
    u8 * loc_0;
    loc_0 = (u8 *)(av1_s6c2_uptr)(*(s32 *)(a0 + 200));
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_001847e8_vpp(loc_0, r0);
}

void av1_s6c2_fn_00182010(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_001c2630_vp(r0);
}

void av1_s6c2_fn_00185e50(u8 * a0) {
    av1_s6c2_c_0030e4f8_vp(a0);
    if ((*(u8 *)(a0 + 646)) != 0) {
        av1_s6c2_c_00312278_vpff(a0, 0.20000000298023224f, -0.20000000298023224f);
    }
}

void av1_s6c2_fn_00186b70(u8 * a0) {
    av1_s6c2_c_003290d8_vpfff(a0, (*(f32 *)(a0 + 2144)), 0.5f, 0.0f);
    if ((*(f32 *)(a0 + 1996)) < (*(f32 *)(a0 + 1976))) {
        av1_s6c2_c_00186498_vp(a0);
    }
}

s32 av1_s6c2_fn_0018c750(u8 * a0) {
    u8 *r0;
    u8 *r1;
    r0 = av1_s6c2_c_0018c748_p0();
    r1 = av1_s6c2_c_00158578_pp(a0);
    return ((u32)(av1_s6c2_uptr)r0 + (u32)(av1_s6c2_uptr)r1);
}

s32 av1_s6c2_fn_0018ccb0(u8 * a0) {
    u8 *r0;
    u8 *r1;
    r0 = av1_s6c2_c_0018cca8_p0();
    r1 = av1_s6c2_c_002b8ad0_ppi((a0 + (s32)32), 3);
    return ((u32)(av1_s6c2_uptr)r0 + (u32)(av1_s6c2_uptr)r1);
}

void av1_s6c2_fn_0018d298(u8 * a0, f32 f0) {
    av1_s6c2_c_00275c50_vp(a0);
    av1_s6c2_c_00275c48_vf(f0);
}

s32 av1_s6c2_fn_00190680(u8 * a0) {
    u8 *r0;
    u8 *r1;
    r0 = av1_s6c2_c_00190678_p0();
    r1 = av1_s6c2_c_0031e5b0_pp(a0);
    return ((u32)(av1_s6c2_uptr)r0 + (u32)(av1_s6c2_uptr)r1);
}

void av1_s6c2_fn_001947e8(u8 * a0, u8 * a1) {
    u8 *r0;
    u8 *r1;
    r0 = av1_s6c2_c_0021d158_pi(12);
    r1 = av1_s6c2_c_001939d0_pp(r0);
    *(u32 *)(r1 + 4) = 0;
    *(u32 *)(r1 + 8) = (*(s32 *)(a0 + 8));
    *(u32 *)(a0 + 8) = (u32)(av1_s6c2_uptr)r1;
    *(u32 *)r1 = (u32)(av1_s6c2_uptr)a1;
    *(u32 *)(a0 + 24) = ((*(s32 *)(a0 + 24)) + 1);
}

void av1_s6c2_fn_0019e6a0(u8 * a0) {
    av1_s6c2_c_0019e6f8_vpi(a0, 0);
    if (((*(s32 *)(a0 + 1452)) & 2) == 0) {
        *(u32 *)(a0 + 1384) = 0;
        goto L_0019e6e4;
    }
    if ((*(u8 *)(a0 + 1442)) != 0) {
        *(u32 *)(a0 + 1384) = 0;
        goto L_0019e6e4;
    }
    av1_s6c2_c_002dc8b8_vpf(a0, 0.0f);
    *(u32 *)(a0 + 1384) = 0;
L_0019e6e4:;
}

s32 av1_s6c2_fn_0019ef88(u8 * a0) {
    u8 *r0;
    u8 *r1;
    r0 = av1_s6c2_c_0019ef80_p0();
    r1 = av1_s6c2_c_0030d3d0_pp(a0);
    return ((u32)(av1_s6c2_uptr)r0 + (u32)(av1_s6c2_uptr)r1);
}

void av1_s6c2_fn_0019faf8(u8 * a0, f32 f0) {
    av1_s6c2_c_0032d6e8_vp(a0);
    if ((*(u8 *)(a0 + 646)) != 0) {
        av1_s6c2_c_0019fd00_vpf(a0, f0);
    }
}

void av1_s6c2_fn_001a07a8(u8 * a0, u8 * a1) {
    av1_s6c2_u128 sp_buf[1];
    *(av1_s6c2_u128 *)((u8 *)sp_buf) = av1_s6c2_zero128;
    av1_s6c2_c_00288480_vp((a0 + (s32)1252));
    av1_s6c2_c_001b9550_vppfff(a1, ((u8 *)sp_buf), -1.0f, 0.0f, 0.0f);
}

void av1_s6c2_fn_001a3c68(u8 * a0) {
    u8 * loc_0;
    loc_0 = (a0 + (s32)1200);
    av1_s6c2_c_001a48e8_vp(loc_0);
    av1_s6c2_c_001a4d80_vp(loc_0);
}

void av1_s6c2_fn_001a3c98(u8 * a0, f32 f0) {
    u8 * loc_0;
    loc_0 = (a0 + (s32)1200);
    av1_s6c2_c_001a49f0_vpf(loc_0, f0);
    av1_s6c2_c_001a4d80_vp(loc_0);
}

void av1_s6c2_fn_001a42f0(u8 * a0) {
    if ((*(s32 *)(a0 + 148)) == 0) {
        *(u32 *)(a0 + 148) = 0;
        goto L_001a4318;
    }
    av1_s6c2_c_0021d348_vi((*(s32 *)(a0 + 148)));
    *(u32 *)(a0 + 148) = 0;
L_001a4318:;
    av1_s6c2_c_002df690_vp(a0);
}

void av1_s6c2_fn_001b0fb8(u8 * a0, u8 * a1) {
    av1_s6c2_c_001b1340_vp(a0);
    av1_s6c2_c_001b1000_vpp(a0, a1);
}

void av1_s6c2_fn_001b1d10(u8 * a0, u8 * a1) {
    if ((s32)(av1_s6c2_uptr)a1 != (*(u8 *)(a0 + 428))) {
        *(u8 *)(a0 + 428) = (u32)(av1_s6c2_uptr)a1;
        if (a1 != NULL) {
            av1_s6c2_c_00224a40_vpf(a0, 1.0f);
        } else {
            av1_s6c2_c_00224a40_vpf(a0, 0.5f);
        }
    }
}

void av1_s6c2_fn_001be280(u8 * a0, u8 * a1) {
    f32 r0;
    s32 loc_0;
    u8 * loc_1;
    r0 = av1_s6c2_c_002be0f8_fip((*(s32 *)(a0 + 164)), a1);
    loc_0 = ((u32)(av1_s6c2_uptr)a1 * 20);
    loc_1 = (u8 *)(av1_s6c2_uptr)(loc_0 + 264);
    av1_s6c2_c_002c1858_vif(((*(s32 *)(a0 + 164)) + (u32)(av1_s6c2_uptr)loc_1), r0);
}

void av1_s6c2_fn_001be2d0(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_pip((*(s32 *)(a0 + 164)), a1);
    av1_s6c2_c_001be308_vpi(a0, (r0 != 0));
}

void av1_s6c2_fn_001be3e8(u8 * a0, u8 * a1) {
    u8 *r0;
    u8 loc_0;
    loc_0 = (*(u8 *)(a0 + 17078));
    r0 = av1_s6c2_c_002be098_pip((*(s32 *)(a0 + 164)), a1);
    av1_s6c2_c_002dd0b8_vpii(a0, loc_0, (r0 != 0));
}

void av1_s6c2_fn_001be430(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_pip((*(s32 *)(a0 + 164)), a1);
    av1_s6c2_c_001be468_vpi(a0, (r0 != 0));
}

void av1_s6c2_fn_001befc0(u8 * a0, u8 * a1) {
    f32 r0;
    r0 = av1_s6c2_c_002be0f8_fip((*(s32 *)(a0 + 164)), a1);
    av1_s6c2_c_001bea38_vpf(a0, r0);
}

void av1_s6c2_fn_001bf350(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_pip((*(s32 *)(a0 + 164)), a1);
    av1_s6c2_c_001bf388_vpi(a0, (r0 != 0));
}

void av1_s6c2_fn_001bf4a0(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_pip((*(s32 *)(a0 + 164)), a1);
    av1_s6c2_c_001bf4e8_vpip(a0, (r0 != 0), a1);
}

void av1_s6c2_fn_001bf608(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_pip((*(s32 *)(a0 + 164)), a1);
    av1_s6c2_c_001bf640_vpi(a0, (r0 != 0));
}

void av1_s6c2_fn_001bf640(u8 * a0, u8 * a1) {
    if (a1 != NULL) {
        av1_s6c2_c_002b7bf8_vi((*(s32 *)(a0 + 16840)));
    } else {
        av1_s6c2_c_002b7c70_vii((*(s32 *)(a0 + 16840)), 0);
    }
}

void av1_s6c2_fn_001c0b90(u8 * a0, u8 * a1, u16 a2) {
    u8 *r0;
    s32 loc_0;
    loc_0 = (a2 & 65535);
    r0 = av1_s6c2_c_00298c70_pip((*(s32 *)(((u8 *)(av1_s6c2_uptr)(*(s32 *)(a0 + 164))) + 360)), a1);
    av1_s6c2_c_002889f0_vpipiiii(a0, (*(s32 *)(a0 + 164)), r0, loc_0, 0, 0, 0);
}

void av1_s6c2_fn_001c0bf0(u8 * a0, u8 * a1, u16 a2) {
    u8 *r0;
    s32 loc_0;
    loc_0 = (a2 & 65535);
    r0 = av1_s6c2_c_00298c70_pip((*(s32 *)(((u8 *)(av1_s6c2_uptr)(*(s32 *)(a0 + 164))) + 360)), a1);
    av1_s6c2_c_00288b30_vpipiii(a0, (*(s32 *)(a0 + 164)), r0, (loc_0 | 256), 0, 1);
}

void av1_s6c2_fn_001c0c48(u8 * a0, u8 * a1) {
    u8 *r0;
    u8 * loc_0;
    u8 * loc_1;
    if ((s32)(av1_s6c2_uptr)a1 < 0) {
        goto L_001c0c7c;
    }
    loc_0 = (u8 *)(av1_s6c2_uptr)(*(s32 *)(a0 + 164));
    loc_1 = (loc_0 + (s32)284);
    r0 = av1_s6c2_c_00298c70_pip((*(s32 *)(loc_0 + 360)), a1);
    if ((*(s32 *)(loc_1 + 12)) == (s32)(av1_s6c2_uptr)r0) {
L_001c0c7c:;
        av1_s6c2_c_00288be0_vi((*(s32 *)(a0 + 164)));
    }
}

void av1_s6c2_fn_001c4438(u8 * a0, u8 * a1, u8 * a2) {
    av1_s6c2_c_001c4750_vpppi(a0, a1, a2, 1);
    av1_s6c2_c_001c4ad8_vpppi(a0, a1, a2, 0);
}

void av1_s6c2_fn_001c7378(u8 * a0, u8 * a1, u8 * a2) {
    u8 * loc_0;
    loc_0 = (a0 + (s32)64);
    av1_s6c2_c_001515b0_vpp(loc_0, a1);
    av1_s6c2_c_00151640_vpp(loc_0, a1);
    *(u32 *)(a0 + 572) = (u32)(av1_s6c2_uptr)a2;
}

void av1_s6c2_fn_001cedc8(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_001fe190_piii(av1_s6c2_ext_00426fb8_u32, (*(s32 *)(a0 + 3924)), (*(u8 *)(a1 + 50)));
    av1_s6c2_c_001cee08_vpp(a0, r0);
}

void av1_s6c2_fn_001cee30(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_001fe190_piii(av1_s6c2_ext_00426fb8_u32, (*(s32 *)(a0 + 3924)), (*(u8 *)(a1 + 50)));
    av1_s6c2_c_001cee70_vpp(a0, r0);
}

void av1_s6c2_fn_001d2988(u8 * a0) {
    if ((*(f32 *)(a0 + 4072)) < 0.5f) {
        if ((*(u8 *)(a0 + 3920)) != 0) {
            av1_s6c2_c_001be168_viii((*(s32 *)a0), 1, 0);
        } else {
            av1_s6c2_c_001be168_viii((*(s32 *)a0), 0, 0);
        }
    }
}

void av1_s6c2_fn_001d3278(u8 * a0, u8 * a1, u8 * a2) {
    av1_s6c2_c_001d2e08_vppp((a0 + (s32)16), a1, a2);
    av1_s6c2_c_001d3248_vp(a0);
}

void av1_s6c2_fn_001d6338(u8 * a0) {
    if (((*(s32 *)(((u8 *)(av1_s6c2_uptr)(*(s32 *)(((u8 *)(av1_s6c2_uptr)(*(s32 *)a0)) + 15944))) + 800)) ^ 31) != 0) {
        av1_s6c2_c_001d6418_vp(a0);
    }
    av1_s6c2_c_001e1640_vi((*(s32 *)(a0 + 156)));
}

void av1_s6c2_fn_001e61d0(u8 * a0) {
    av1_s6c2_c_001c43d8_vii((*(s32 *)(((u8 *)(av1_s6c2_uptr)(*(s32 *)a0)) + 15944)), 0);
    av1_s6c2_c_001f9898_vii(((*(s32 *)a0) + 15312), 7);
}

s32 av1_s6c2_fn_001f1428(u8 * a0) {
    u8 *r0;
    u8 *r1;
    r0 = av1_s6c2_c_001f1420_p0();
    r1 = av1_s6c2_c_001f1be0_pp(a0);
    return ((u32)(av1_s6c2_uptr)r0 + (u32)(av1_s6c2_uptr)r1);
}

void av1_s6c2_fn_001f22e8(u8 * a0, f32 f0, f32 f1) {
    f32 r0;
    r0 = av1_s6c2_c_001f4278_fii(((*(s32 *)(a0 + 156)) + 232), (*(s32 *)(((u8 *)(av1_s6c2_uptr)(*(s32 *)(a0 + 156))) + 4084)));
    av1_s6c2_c_001f2348_vpfff(a0, f0, f1, r0);
}

void av1_s6c2_fn_00214778(u8 * a0) {
    u8 *r0;
    r0 = av1_s6c2_c_00383240_pp(a0);
    if (r0 == NULL) {
        av1_s6c2_c_00214698_v0_nr();
    }
}

void av1_s6c2_fn_00214988(void) {
    u8 *r0;
    u8 *r1;
    u8 * phi_002149ac_r2;
    r0 = av1_s6c2_c_00212b58_p0();
    if ((*(s32 *)r0) != 0) {
        phi_002149ac_r2 = (u8 *)(av1_s6c2_uptr)(*(s32 *)r0);
        goto L_002149ac;
    }
    r1 = av1_s6c2_c_00214698_p0_nr();
    phi_002149ac_r2 = r1;
L_002149ac:;
    *(u32 *)(phi_002149ac_r2 + 20) = 0;
}

void av1_s6c2_fn_00227888(u8 * a0, u8 * a1) {
    if ((*(s32 *)(a0 + 8)) != 0) {
        av1_s6c2_c_0021d348_vi((*(s32 *)(a0 + 8)));
    }
    *(u32 *)(a0 + 8) = 0;
    if (((u32)(av1_s6c2_uptr)a1 & 1) != 0) {
        av1_s6c2_c_0021d2b8_vp(a0);
    }
}

void * av1_s6c2_fn_0022ad28(u8 * a0, u8 * a1, u8 * a2) {
    u8 *r0;
    u8 *r1;
    u8 * phi_0022ad5c_r2;
    r0 = av1_s6c2_c_0022cf20_ppp(a0, a1);
    if (r0 != NULL) {
        r1 = av1_s6c2_c_0022efe8_ppp(r0, a2);
        phi_0022ad5c_r2 = r1;
    } else {
        phi_0022ad5c_r2 = (u8 *)(av1_s6c2_uptr)0;
    }
    return phi_0022ad5c_r2;
}

void av1_s6c2_fn_0022bfe8(u8 * a0, u8 * a1, u8 * a2, u8 * a3) {
    av1_s6c2_u128 sp_buf[64];
    if (av1_s6c2_ext_0042a900_u32 != 0) {
        av1_s6c2_c_00383070_vppp(((u8 *)sp_buf), a2, a3);
        av1_s6c2_c_0022bfb0_vppp(a0, a1, ((u8 *)sp_buf));
    }
}

void av1_s6c2_fn_00258438(u8 * a0, u8 * a1, u8 * a2, u8 * a3) {
    s32 loc_0;
    loc_0 = ((u32)(av1_s6c2_uptr)a3 & 65535);
    av1_s6c2_c_00258488_vpp(a0, a1);
    av1_s6c2_c_00258f30_vppi(a0, a2, loc_0);
}

void av1_s6c2_fn_0025d288(u8 * a0, u8 * a1) {
    if ((*(s32 *)a0) != 0) {
        av1_s6c2_c_0025d390_vii((*(s32 *)a0), 3);
    }
    if (((u32)(av1_s6c2_uptr)a1 & 1) != 0) {
        av1_s6c2_c_0021d2b8_vp(a0);
    }
}

void av1_s6c2_fn_0025d390(u8 * a0, u8 * a1) {
    s32 loc_0;
    av1_s6c2_c_0021d098_vi((*(s32 *)(a0 + 40)));
    loc_0 = ((u32)(av1_s6c2_uptr)a1 & 1);
    if (loc_0 != 0) {
        av1_s6c2_c_0021d2b8_vp(a0);
    }
}

void * av1_s6c2_fn_0025f808(u8 * a0, u8 * a1, u8 * a2, u8 * a3) {
    (void)a0;
    av1_s6c2_c_0038131c_vpp(a3, a1);
    av1_s6c2_c_00380ef8_vpp(a3, a2);
    return a3;
}

void av1_s6c2_fn_00268f28(u8 * a0, u8 * a1) {
    if ((*(s32 *)a0) != 0) {
        av1_s6c2_c_0021d098_vi((*(s32 *)a0));
    }
    if (((u32)(av1_s6c2_uptr)a1 & 1) != 0) {
        av1_s6c2_c_0021d2b8_vp(a0);
    }
}

void av1_s6c2_fn_0026c550(u8 * a0, u8 * a1) {
    s32 loc_0;
    av1_s6c2_c_0026c6a8_vp(a0);
    loc_0 = ((u32)(av1_s6c2_uptr)a1 & 1);
    if (loc_0 != 0) {
        av1_s6c2_c_0021d2b8_vp(a0);
    }
}

void av1_s6c2_fn_0026df48(u8 * a0, u8 * a1) {
    *(u8 *)(a1 + 25) = (u8)1;
    av1_s6c2_c_0026e1f8_vpp(a0, a1);
    av1_s6c2_c_0026e178_vpp(a0, a1);
}

void av1_s6c2_fn_00271018(u8 * a0, u8 * a1) {
    s32 loc_0;
    av1_s6c2_c_002712c0_vp(a0);
    loc_0 = ((u32)(av1_s6c2_uptr)a1 & 1);
    if (loc_0 != 0) {
        av1_s6c2_c_0021d2b8_vp(a0);
    }
}

void av1_s6c2_fn_00273fa8(u8 * a0, u8 * a1, f32 f0, f32 f1, f32 f2) {
    (void)a0;
    av1_s6c2_c_002735f0_vpf(a1, f2);
    av1_s6c2_c_00272c80_vfff(f2, f0, f1);
}

void av1_s6c2_fn_00277c88(u8 * a0) {
    av1_s6c2_c_0021d098_vi((*(s32 *)(a0 + 68)));
    av1_s6c2_c_0021d098_vi((*(s32 *)(a0 + 72)));
}

void av1_s6c2_fn_00282918(u8 * a0, u8 * a1) {
    if ((*(s32 *)(a0 + 20)) != 0) {
        av1_s6c2_c_0021d098_vi((*(s32 *)(a0 + 20)));
    }
    if (((u32)(av1_s6c2_uptr)a1 & 1) != 0) {
        av1_s6c2_c_0021d2b8_vp(a0);
    }
}

void av1_s6c2_fn_00282978(u8 * a0, u8 * a1) {
    if ((*(s32 *)(a0 + 20)) != 0) {
        av1_s6c2_c_0021d098_vi((*(s32 *)(a0 + 20)));
    }
    if (((u32)(av1_s6c2_uptr)a1 & 1) != 0) {
        av1_s6c2_c_0021d2b8_vp(a0);
    }
}

s32 av1_s6c2_fn_00285580(u8 * a0) {
    av1_s6c2_c_0028b240_vp(a0);
    av1_s6c2_c_0028e3b0_vp(a0);
    return 1;
}

void av1_s6c2_fn_002855b0(av1_s6c2_u128 a0, av1_s6c2_u128 a1, u8 * a2) {
    av1_s6c2_u128 sp_buf[3];
    *(av1_s6c2_u128 *)(((u8 *)sp_buf) + 16) = a0;
    *(av1_s6c2_u128 *)(((u8 *)sp_buf) + 32) = a1;
    av1_s6c2_c_00286568_vpp(a2, ((u8 *)sp_buf));
    av1_s6c2_c_00251538_vppp((((u8 *)sp_buf) + (s32)16), (((u8 *)sp_buf) + (s32)32), ((u8 *)sp_buf));
}

void av1_s6c2_fn_002855e8(av1_s6c2_u128 a0, u8 * a1, f32 f0) {
    av1_s6c2_u128 sp_buf[2];
    *(av1_s6c2_u128 *)(((u8 *)sp_buf) + 16) = a0;
    av1_s6c2_c_00286568_vpp(a1, ((u8 *)sp_buf));
    av1_s6c2_c_002515a0_vppf((((u8 *)sp_buf) + (s32)16), ((u8 *)sp_buf), f0);
}

void av1_s6c2_fn_00285628(av1_s6c2_u128 a0, u8 * a1, f32 f0) {
    av1_s6c2_u128 sp_buf[2];
    *(av1_s6c2_u128 *)(((u8 *)sp_buf) + 16) = a0;
    av1_s6c2_c_00286568_vpp(a1, ((u8 *)sp_buf));
    av1_s6c2_c_002517a0_vppf((((u8 *)sp_buf) + (s32)16), ((u8 *)sp_buf), f0);
}

void av1_s6c2_fn_00285d90(av1_s6c2_u128 a0, av1_s6c2_u128 a1, u8 * a2, f32 f0) {
    av1_s6c2_u128 sp_buf[3];
    *(av1_s6c2_u128 *)(((u8 *)sp_buf) + 16) = a0;
    *(av1_s6c2_u128 *)(((u8 *)sp_buf) + 32) = a1;
    av1_s6c2_c_00286568_vpp(a2, ((u8 *)sp_buf));
    av1_s6c2_c_00251ab8_vpppf((((u8 *)sp_buf) + (s32)16), (((u8 *)sp_buf) + (s32)32), ((u8 *)sp_buf), f0);
}

void av1_s6c2_fn_00286720(u8 * a0, u8 * a1) {
    s32 loc_0;
    av1_s6c2_c_00286a30_vp(a0);
    loc_0 = ((u32)(av1_s6c2_uptr)a1 & 1);
    if (loc_0 != 0) {
        av1_s6c2_c_0021d2b8_vp(a0);
    }
}

s32 av1_s6c2_fn_00286768(u8 * a0) {
    av1_s6c2_u128 sp_buf[8];
    u8 *r1;
    av1_s6c2_c_00286dc0_vpp(((u8 *)sp_buf), a0);
    r1 = av1_s6c2_c_0028c110_ppii(((u8 *)sp_buf), 0, 0);
    return (r1 != 0);
}

void av1_s6c2_fn_002870e8(u8 * a0, u8 * a1) {
    s32 loc_0;
    av1_s6c2_c_00287190_vp(a0);
    loc_0 = ((u32)(av1_s6c2_uptr)a1 & 1);
    if (loc_0 != 0) {
        av1_s6c2_c_0021d2b8_vp(a0);
    }
}

s32 av1_s6c2_fn_00287130(u8 * a0, u8 * a1, u8 * a2, u8 * a3) {
    u8 *r1;
    av1_s6c2_c_00287190_vp(a0);
    r1 = av1_s6c2_c_00217e58_pppp(a1, a2, a3);
    *(u32 *)a0 = (u32)(av1_s6c2_uptr)r1;
    return (r1 != 0);
}

void av1_s6c2_fn_002874b0(u8 * a0, u8 * a1) {
    if ((*(s32 *)a0) == 0) {
        av1_s6c2_c_00287370_vip((*(s32 *)(a0 + 4)), a1);
    } else {
        av1_s6c2_c_00287330_vip((*(s32 *)a0), a1);
    }
}

void * av1_s6c2_fn_00288340(u8 * a0) {
    u8 *r0;
    u8 *r1;
    u8 * phi_00288374_r2;
    r0 = av1_s6c2_c_002884f0_pp(a0);
    if (r0 != NULL) {
        r1 = av1_s6c2_c_00350938_ppp(r0, a0);
        phi_00288374_r2 = r1;
    } else {
        phi_00288374_r2 = (u8 *)(av1_s6c2_uptr)0;
    }
    return phi_00288374_r2;
}

s32 av1_s6c2_fn_00288380(u8 * a0, f32 f0) {
    u8 *r0;
    s32 phi_002883bc_r2;
    r0 = av1_s6c2_c_002884f0_pp(a0);
    if (r0 != NULL) {
        av1_s6c2_c_003507d0_vppf(r0, a0, f0);
        phi_002883bc_r2 = 1;
    } else {
        phi_002883bc_r2 = 0;
    }
    return phi_002883bc_r2;
}

s32 av1_s6c2_fn_002883d0(u8 * a0, f32 f0) {
    u8 *r0;
    s32 phi_0028840c_r2;
    r0 = av1_s6c2_c_002884f0_pp(a0);
    if (r0 != NULL) {
        av1_s6c2_c_00350810_vppf(r0, a0, f0);
        phi_0028840c_r2 = 1;
    } else {
        phi_0028840c_r2 = 0;
    }
    return phi_0028840c_r2;
}

s32 av1_s6c2_fn_00288420(u8 * a0, f32 f0, f32 f1) {
    u8 *r0;
    s32 phi_00288468_r2;
    r0 = av1_s6c2_c_002884f0_pp(a0);
    if (r0 != NULL) {
        av1_s6c2_c_00350850_vppff(r0, a0, f0, f1);
        phi_00288468_r2 = 1;
    } else {
        phi_00288468_r2 = 0;
    }
    return phi_00288468_r2;
}

void * av1_s6c2_fn_002884f0(u8 * a0) {
    u8 *r0;
    u8 *r1;
    u8 * phi_00288524_r2;
    if (a0 == NULL) {
        goto L_0028851c;
    }
    r0 = av1_s6c2_c_003556e8_pp(a0);
    if (r0 == NULL) {
        goto L_00288520;
    }
    r1 = av1_s6c2_c_003535c0_pp(r0);
    phi_00288524_r2 = r1;
    goto L_00288524;
L_0028851c:;
L_00288520:;
    phi_00288524_r2 = (u8 *)(av1_s6c2_uptr)0;
L_00288524:;
    return phi_00288524_r2;
}

void av1_s6c2_fn_002889b0(u8 * a0) {
    av1_s6c2_c_00288988_vp(a0);
    if (a0 != NULL) {
        av1_s6c2_c_0021d098_vp(a0);
    }
}

void av1_s6c2_fn_0028a710(u8 * a0, u8 * a1, u8 * a2) {
    av1_s6c2_c_0028aae8_vpi(a0, 0);
    av1_s6c2_c_0028a6d0_vpp(a1, a2);
}

void av1_s6c2_fn_0028a750(u8 * a0, u8 * a1, u8 * a2) {
    av1_s6c2_c_0028aae8_vpi(a0, 0);
    av1_s6c2_c_0028a6f0_vpp(a1, a2);
}

void av1_s6c2_fn_0028aae8(u8 * a0, u8 * a1) {
    av1_s6c2_c_0028a9a0_vpi(a0, 0);
    if (a1 != NULL) {
        av1_s6c2_c_0028a9a0_vpi(a1, 14);
    }
    av1_s6c2_ext_0042cdc0_u32 = (u32)(av1_s6c2_uptr)a1;
    av1_s6c2_ext_0042cdbc_u32 = (u32)(av1_s6c2_uptr)a0;
}

void * av1_s6c2_fn_0028b370(u8 * a0, u8 * a1, u16 a2, u8 * a3) {
    u8 *r0;
    u8 *r1;
    u8 * phi_0028b3b0_r2;
    r0 = av1_s6c2_c_0028d5c0_pippi((a2 & 65535), a3, a0, 0);
    if (r0 == NULL) {
        phi_0028b3b0_r2 = (u8 *)(av1_s6c2_uptr)0;
    } else {
        r1 = av1_s6c2_c_0028e020_ppp(r0, a1);
        phi_0028b3b0_r2 = r1;
    }
    return phi_0028b3b0_r2;
}

void av1_s6c2_fn_0028b508(void) {
    av1_s6c2_c_0028b988_v0();
    av1_s6c2_c_0028b998_v0();
}

void av1_s6c2_fn_002988b0(u8 * a0, u8 * a1) {
    u8 *r0;
    u8 *r1;
    r0 = av1_s6c2_c_0021d158_pi(12);
    r1 = av1_s6c2_c_00298290_pp(r0);
    *(u32 *)(r1 + 4) = 0;
    *(u32 *)(r1 + 8) = (*(s32 *)(a0 + 8));
    *(u32 *)(a0 + 8) = (u32)(av1_s6c2_uptr)r1;
    *(u32 *)r1 = (u32)(av1_s6c2_uptr)a1;
    *(u32 *)(a0 + 24) = ((*(s32 *)(a0 + 24)) + 1);
}

void * av1_s6c2_fn_00298b58(u8 * a0, u8 * a1, u8 * a2) {
    u8 *r0;
    u8 *r1;
    u8 * phi_00298ba0_r2;
    r0 = av1_s6c2_c_0028c110_ppii(a0, 0, 0);
    if (r0 != NULL) {
        r1 = av1_s6c2_c_00298bb0_pppp(r0, a1, a2);
        phi_00298ba0_r2 = r1;
    } else {
        phi_00298ba0_r2 = (u8 *)(av1_s6c2_uptr)0;
    }
    return phi_00298ba0_r2;
}

s32 av1_s6c2_fn_00299a80(u8 * a0) {
    u8 *r0;
    u8 *r1;
    r0 = av1_s6c2_c_00376de8_ppii((a0 + (s32)156), (*(s32 *)(a0 + 152)), 0);
    *(u16 *)(a0 + 108) = (u16)0;
    *(u32 *)(a0 + 104) = (u32)(av1_s6c2_uptr)r0;
    r1 = av1_s6c2_c_00377800_pp(r0);
    *(u32 *)(a0 + 112) = (u32)(av1_s6c2_uptr)r1;
    return 1;
}

void av1_s6c2_fn_002be390(u8 * a0, u8 * a1, u8 * a2, u8 * a3) {
    av1_s6c2_c_002bdf98_vppp(a0, a1, a3);
    av1_s6c2_c_002be1a8_vppp(a0, a1, a2);
}

void av1_s6c2_fn_002be3e0(u8 * a0, u8 * a1, u8 * a2, f32 f0) {
    av1_s6c2_c_002bdfe0_vppf(a0, a1, f0);
    av1_s6c2_c_002be1a8_vppp(a0, a1, a2);
}

void av1_s6c2_fn_002be4d0(u8 * a0, u8 * a1, u8 * a2, u8 * a3) {
    av1_s6c2_c_002bdf98_vppp(a0, a1, a3);
    av1_s6c2_c_002be230_vppp(a0, a1, a2);
}

void av1_s6c2_fn_002be530(u8 * a0, u8 * a1, u8 * a2) {
    av1_s6c2_c_002be2a0_vppp(a0, a1, a2);
    av1_s6c2_c_002be098_vpp(a0, a1);
}

void av1_s6c2_fn_002be570(u8 * a0, u8 * a1, u8 * a2) {
    av1_s6c2_c_002be2a0_vppp(a0, a1, a2);
    av1_s6c2_c_002be0f8_vpp(a0, a1);
}

void av1_s6c2_fn_002be5b0(u8 * a0, u8 * a1, u8 * a2, u8 * a3) {
    av1_s6c2_c_002be2a0_vppp(a0, a1, a2);
    av1_s6c2_c_002be150_vppp(a0, a1, a3);
}

void av1_s6c2_fn_002be600(u8 * a0, u8 * a1, u8 * a2) {
    av1_s6c2_c_002be330_vppp(a0, a1, a2);
    av1_s6c2_c_002be098_vpp(a0, a1);
}

void * av1_s6c2_fn_002bf6f8(u8 * a0, u8 * a1, u8 * a2, u16 a3, u8 * a4) {
    av1_s6c2_u128 sp_buf[3];
    u8 *r0;
    r0 = av1_s6c2_c_002beb60_pppip(((u8 *)sp_buf), a0, (a3 & 65535), a4);
    av1_s6c2_c_002bf4d0_vppp(a1, a2, ((u8 *)sp_buf));
    return r0;
}

void av1_s6c2_fn_002bf758(u8 * a0) {
    av1_s6c2_c_002bf788_vp(a0);
    av1_s6c2_c_002bfd60_vi((*(s32 *)(a0 + 208)));
}

void av1_s6c2_fn_002c10e0(u8 * a0) {
    av1_s6c2_c_0021d098_vi((*(s32 *)(a0 + 8)));
    av1_s6c2_c_0021d098_vp(a0);
}

void av1_s6c2_fn_002c33a8(u8 * a0) {
    f32 r0;
    u8 * loc_0;
    u8 * loc_1;
    if (a0 != NULL) {
        *(u8 *)(a0 + 12) = (u8)1;
        loc_0 = (u8 *)(av1_s6c2_uptr)av1_s6c2_ext_0042b988_u32;
        loc_1 = (loc_0 + (s32)200);
        *(f32 *)(a0 + 20) = (*(f32 *)(loc_1 + 72));
        r0 = av1_s6c2_c_002c3378_ff((*(f32 *)(a0 + 16)));
        av1_s6c2_c_0034e260_vpf(loc_1, r0);
    }
}

void av1_s6c2_fn_002c4888(u8 * a0, u8 * a1) {
    u8 *r0;
    (void)a0;
    r0 = av1_s6c2_c_0028d828_pp(a1);
    av1_s6c2_c_0028cfa0_vpi(r0, 0);
}

void av1_s6c2_fn_002c5520(u8 * a0, u8 * a1, u8 * a2) {
    av1_s6c2_c_002c5568_vpip(a0, 0, a1);
    av1_s6c2_c_002c55c0_vpp(a0, a2);
}

s32 av1_s6c2_fn_002c5ee0(u8 * a0, u8 * a1, u8 * a2) {
    u8 *r0;
    u8 *r1;
    s32 phi_002c5f1c_r2;
    if (((s32)(av1_s6c2_uptr)a2 < (s32)(av1_s6c2_uptr)a1) != 0) {
        r0 = av1_s6c2_c_002c5ea0_ppi(a0, ((u32)(av1_s6c2_uptr)a1 - (u32)(av1_s6c2_uptr)a2));
        phi_002c5f1c_r2 = ((u32)(av1_s6c2_uptr)a2 + (u32)(av1_s6c2_uptr)r0);
    } else {
        r1 = av1_s6c2_c_002c5ea0_ppi(a0, ((u32)(av1_s6c2_uptr)a2 - (u32)(av1_s6c2_uptr)a1));
        phi_002c5f1c_r2 = ((u32)(av1_s6c2_uptr)a1 + (u32)(av1_s6c2_uptr)r1);
    }
    return phi_002c5f1c_r2;
}

void av1_s6c2_fn_002c67e8(u8 * a0, u8 * a1) {
    av1_s6c2_c_002c6650_vp(a0);
    av1_s6c2_c_002c66b0_vpp(a0, a1);
}

void av1_s6c2_fn_002c6c90(u8 * a0, u8 * a1) {
    s32 loc_0;
    av1_s6c2_c_002c6d20_vp(a0);
    loc_0 = ((u32)(av1_s6c2_uptr)a1 & 1);
    if (loc_0 != 0) {
        av1_s6c2_c_0021d2b8_vp(a0);
    }
}

s32 av1_s6c2_fn_002c6cd8(u8 * a0, u8 * a1) {
    u8 *r1;
    av1_s6c2_c_002c6d20_vp(a0);
    r1 = av1_s6c2_c_002867a0_ppii(a1, 0, 1);
    *(u32 *)a0 = (u32)(av1_s6c2_uptr)r1;
    return (r1 != 0);
}

void av1_s6c2_fn_002c6d20(u8 * a0) {
    if ((*(s32 *)a0) != 0) {
        av1_s6c2_c_00286a30_vi((*(s32 *)a0));
        if ((*(s32 *)a0) == 0) {
            *(u32 *)a0 = 0;
            goto L_002c6d5c;
        }
        av1_s6c2_c_00286720_vii((*(s32 *)a0), 3);
        *(u32 *)a0 = 0;
L_002c6d5c:;
    }
}

void * av1_s6c2_fn_002d13f0(u8 * a0, u8 * a1, u8 * a2, u8 * a3, u8 * a4, u8 * a5, f32 f0) {
    u8 *r0;
    u8 *r1;
    u8 * phi_002d142c_r2;
    if (a4 == NULL) {
        goto L_002d1410;
    }
    if ((s32)(av1_s6c2_uptr)a4 == 1) {
        goto L_002d1420;
    }
    phi_002d142c_r2 = (u8 *)(av1_s6c2_uptr)0;
    goto L_002d142c;
L_002d1410:;
    r0 = av1_s6c2_c_002d1438_ppppppf(a0, a1, a2, a3, a5, f0);
    phi_002d142c_r2 = r0;
    goto L_002d142c;
L_002d1420:;
    r1 = av1_s6c2_c_002d15b8_pppppif(a0, a1, a2, a3, 0, f0);
    phi_002d142c_r2 = r1;
L_002d142c:;
    return phi_002d142c_r2;
}

s32 av1_s6c2_fn_002d1ef0(u8 * a0, u8 * a1, u8 * a2) {
    u8 *r0;
    s32 phi_002d1f38_r2;
    r0 = av1_s6c2_c_002d1c38_ppp(a0, a2);
    if (r0 == NULL) {
        phi_002d1f38_r2 = 0;
    } else {
        av1_s6c2_c_002d1db0_vppp(a0, a1, a2);
        phi_002d1f38_r2 = 1;
    }
    return phi_002d1f38_r2;
}

void av1_s6c2_fn_002d2bb0(void) {
    u8 *r0;
    u8 *r1;
    r0 = av1_s6c2_c_0021d158_pi(156);
    r1 = av1_s6c2_c_002d2a80_pp(r0);
    av1_s6c2_ext_0042ce30_u32 = (u32)(av1_s6c2_uptr)r1;
}

s32 av1_s6c2_fn_002d8cc8(u8 * a0, u8 * a1) {
    u8 *r0;
    s32 phi_002d8d08_r2;
    r0 = av1_s6c2_c_00381438_pp(a1);
    if (((u32)(av1_s6c2_uptr)r0 < (u32)31) != 0) {
        av1_s6c2_c_0038131c_vpp((a0 + (s32)59), a1);
        phi_002d8d08_r2 = 0;
    } else {
        phi_002d8d08_r2 = 11;
    }
    return phi_002d8d08_r2;
}

void av1_s6c2_fn_002dcc98(u8 * a0, u8 * a1) {
    u8 *r0;
    u8 * loc_0;
    u8 * loc_1;
    if ((s32)(av1_s6c2_uptr)a1 < 0) {
        goto L_002dcccc;
    }
    loc_0 = (u8 *)(av1_s6c2_uptr)(*(s32 *)(a0 + 164));
    loc_1 = (loc_0 + (s32)264);
    r0 = av1_s6c2_c_00298c70_pip((*(s32 *)(loc_0 + 360)), a1);
    if ((*(s32 *)(loc_1 + 12)) == (s32)(av1_s6c2_uptr)r0) {
L_002dcccc:;
        av1_s6c2_c_00288bb0_vii((*(s32 *)(a0 + 164)), 0);
    }
}

void * av1_s6c2_fn_002dcde0(u8 * a0, u8 * a1) {
    av1_s6c2_u128 sp_buf[1];
    u8 *r0;
    u8 *r1;
    u8 * phi_002dce2c_r2;
    *(u8 *)((u8 *)sp_buf) = (u8)0;
    r0 = av1_s6c2_c_002c09a8_pipp((*(s32 *)(((u8 *)(av1_s6c2_uptr)(*(s32 *)(a0 + 164))) + 12)), ((u8 *)sp_buf), a1);
    if (r0 != NULL) {
        r1 = av1_s6c2_c_002bfd28_pii((*(s32 *)(((u8 *)(av1_s6c2_uptr)(*(s32 *)(a0 + 164))) + 12)), (*(u8 *)((u8 *)sp_buf)));
        phi_002dce2c_r2 = r1;
    } else {
        phi_002dce2c_r2 = (u8 *)(av1_s6c2_uptr)0;
    }
    return phi_002dce2c_r2;
}

void av1_s6c2_fn_002dd0b8(u8 * a0, u8 * a1, u8 * a2) {
    u8 *r0;
    if (((u32)(av1_s6c2_uptr)a1 & 255) != 255) {
        r0 = av1_s6c2_c_002dcdb8_ppi(a0, ((u32)(av1_s6c2_uptr)a1 & 255));
        av1_s6c2_c_002bf918_vpp(r0, a2);
    }
}

void av1_s6c2_fn_002dde58(u8 * a0, u8 * a1) {
    if ((*(s32 *)(a0 + 188)) != 0) {
        av1_s6c2_c_002db9f8_vip((*(s32 *)(a0 + 188)), a1);
    }
    if ((*(s32 *)(a0 + 192)) != 0) {
        av1_s6c2_c_002979a0_vip((*(s32 *)(a0 + 192)), a1);
    }
}

void av1_s6c2_fn_002ddea8(u8 * a0) {
    s32 phi_002dded0_r4;
    if ((*(s32 *)(a0 + 188)) == 0) {
        phi_002dded0_r4 = (*(s32 *)(a0 + 192));
        goto L_002dded0;
    }
    av1_s6c2_c_002db8b8_vi((*(s32 *)(a0 + 188)));
    phi_002dded0_r4 = (*(s32 *)(a0 + 192));
L_002dded0:;
    if (phi_002dded0_r4 != 0) {
        av1_s6c2_c_00297838_vi(phi_002dded0_r4);
    }
}

void av1_s6c2_fn_002e7820(u8 * a0) {
    if ((*(s32 *)(a0 + 84)) == 0) {
        *(u32 *)(a0 + 84) = 0;
        goto L_002e7848;
    }
    av1_s6c2_c_0021d348_vi((*(s32 *)(a0 + 84)));
    *(u32 *)(a0 + 84) = 0;
L_002e7848:;
    av1_s6c2_c_002df690_vp(a0);
}

s32 av1_s6c2_fn_002effe0(u8 * a0) {
    u8 *r0;
    u8 *r1;
    r0 = av1_s6c2_c_002effd8_p0();
    r1 = av1_s6c2_c_002ddef8_pp(a0);
    return ((u32)(av1_s6c2_uptr)r0 + (u32)(av1_s6c2_uptr)r1);
}

void av1_s6c2_fn_002f8420(u8 * a0, u8 * a1) {
    if ((*(s32 *)(a0 + 52)) != 0) {
        av1_s6c2_c_0021d348_vi((*(s32 *)(a0 + 52)));
    }
    av1_s6c2_c_002c5ad0_vpp(a0, a1);
}

s32 av1_s6c2_fn_002fb578(u8 * a0) {
    u8 *r0;
    u8 *r1;
    r0 = av1_s6c2_c_002fb570_p0();
    r1 = av1_s6c2_c_002effe0_pp(a0);
    return ((u32)(av1_s6c2_uptr)r0 + (u32)(av1_s6c2_uptr)r1);
}

void av1_s6c2_fn_002fece0(u8 * a0) {
    *(u8 *)(((u8 *)(av1_s6c2_uptr)(*(s32 *)(a0 + 252))) + 4) = (u8)((*(u8 *)(((u8 *)(av1_s6c2_uptr)(*(s32 *)(a0 + 252))) + 4)) | 2);
    av1_s6c2_c_002b8838_vpii(a0, 3, 0);
    av1_s6c2_c_002b88a8_vpii(a0, 3, 1);
}

void av1_s6c2_fn_002ff240(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_002bdf98_vppp(a0, a1, (r0 + (s32)64));
}

void av1_s6c2_fn_002ff280(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_002bdf98_vppp(a0, a1, (r0 + (s32)128));
}

void av1_s6c2_fn_002ff4e8(u8 * a0, u8 * a1) {
    f32 r0;
    u8 * loc_0;
    loc_0 = (u8 *)(av1_s6c2_uptr)(*(s32 *)(a0 + 200));
    r0 = av1_s6c2_c_002be0f8_fpp(a0, a1);
    av1_s6c2_c_002c1858_vif(((*(s32 *)(loc_0 + 164)) + 264), r0);
}

void av1_s6c2_fn_002ff590(u8 * a0, u8 * a1) {
    f32 r0;
    r0 = av1_s6c2_c_002be0f8_fpp(a0, a1);
    av1_s6c2_c_002c1878_vif(((*(s32 *)(((u8 *)(av1_s6c2_uptr)(*(s32 *)(a0 + 200))) + 164)) + 284), r0);
}

void av1_s6c2_fn_002ff5c8(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_002dccf0_viiiii((*(s32 *)(a0 + 200)), ((u32)(av1_s6c2_uptr)r0 & 65535), 0, 0, 0);
}

void av1_s6c2_fn_002ff668(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_002dccf0_viiiii((*(s32 *)(a0 + 200)), ((u32)(av1_s6c2_uptr)r0 & 65535), 1, 0, 0);
}

void av1_s6c2_fn_002ffac8(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_002eff58_vp(r0);
}

void av1_s6c2_fn_002ffaf0(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_002eff90_vp(r0);
}

void av1_s6c2_fn_00301350(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    if (r0 != NULL) {
        av1_s6c2_c_002aa0b8_vp(r0);
    }
}

void av1_s6c2_fn_00301520(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_002a4520_vp(r0);
}

void av1_s6c2_fn_00301628(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    if (r0 != NULL) {
        av1_s6c2_c_002b4e00_vp(r0);
    }
}

void av1_s6c2_fn_00301a20(u8 * a0, u8 * a1) {
    u8 *r0;
    u8 *r1;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    r1 = av1_s6c2_c_002be098_ppp(a0, a1);
    *(u32 *)(r1 + 364) = ((*(s32 *)(r1 + 364)) | (u32)(av1_s6c2_uptr)r0);
}

void av1_s6c2_fn_00301dc0(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_002b7bf8_vp(r0);
}

void av1_s6c2_fn_00301e40(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_002b7cb8_vp(r0);
}

void av1_s6c2_fn_00301e68(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_002b7d08_vpi(r0, ((*(s32 *)(((u8 *)(av1_s6c2_uptr)(*(s32 *)(a0 + 200))) + 164)) + 140));
}

void av1_s6c2_fn_00302268(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_002b8ca8_vppp(a0, a1, r0);
}

void av1_s6c2_fn_00302338(u8 * a0, u8 * a1) {
    u8 *r0;
    u8 * loc_0;
    loc_0 = (u8 *)(av1_s6c2_uptr)(*(s32 *)(a0 + 200));
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_002de4f8_vpip(loc_0, (*(s32 *)(loc_0 + 164)), r0);
}

void av1_s6c2_fn_00302470(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    if (r0 != NULL) {
        av1_s6c2_c_0032cd78_vpiif(r0, 0, 255, 1.0f);
    }
}

void av1_s6c2_fn_003025d8(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_002bdfe0_vppf(a0, a1, ((*(f32 *)(((u8 *)(av1_s6c2_uptr)(*(s32 *)(r0 + 164))) + 108)) - (*(f32 *)(((u8 *)(av1_s6c2_uptr)(*(s32 *)(r0 + 164))) + 96))));
}

void av1_s6c2_fn_00302628(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_002bdfe0_vppf(a0, a1, ((*(f32 *)(((u8 *)(av1_s6c2_uptr)(*(s32 *)(r0 + 164))) + 112)) - (*(f32 *)(((u8 *)(av1_s6c2_uptr)(*(s32 *)(r0 + 164))) + 100))));
}

void av1_s6c2_fn_00302678(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_002bdfe0_vppf(a0, a1, ((*(f32 *)(((u8 *)(av1_s6c2_uptr)(*(s32 *)(r0 + 164))) + 116)) - (*(f32 *)(((u8 *)(av1_s6c2_uptr)(*(s32 *)(r0 + 164))) + 104))));
}

void av1_s6c2_fn_003026c8(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_00297838_vi((*(s32 *)(r0 + 192)));
}

void av1_s6c2_fn_003026f0(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_002ef368_vip((*(s32 *)(a0 + 200)), r0);
}

void av1_s6c2_fn_00302b40(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    if (r0 != NULL) {
        av1_s6c2_c_0029cf08_vp(r0);
    }
}

void av1_s6c2_fn_00303360(u8 * a0, u8 * a1) {
    f32 r0;
    r0 = av1_s6c2_c_002be0f8_fpp(a0, a1);
    av1_s6c2_c_00327f48_vif((*(s32 *)(a0 + 200)), r0);
}

void av1_s6c2_fn_00303390(u8 * a0, u8 * a1) {
    f32 r0;
    r0 = av1_s6c2_c_002be0f8_fpp(a0, a1);
    av1_s6c2_c_00328098_vif((*(s32 *)(a0 + 200)), r0);
}

void av1_s6c2_fn_003033c0(u8 * a0, u8 * a1) {
    f32 r0;
    r0 = av1_s6c2_c_002be0f8_fpp(a0, a1);
    av1_s6c2_c_003281e8_vif((*(s32 *)(a0 + 200)), r0);
}

void av1_s6c2_fn_00304480(u8 * a0, u8 * a1) {
    f32 r0;
    u8 *r1;
    r0 = av1_s6c2_c_002be0f8_fpp(a0, a1);
    r1 = av1_s6c2_c_002be098_ppp(a0, a1);
    *(f32 *)(r1 + 1124) = r0;
}

void av1_s6c2_fn_003044d0(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_0032f0d0_vp(r0);
}

void av1_s6c2_fn_003047a0(u8 * a0, u8 * a1) {
    u8 *r0;
    u8 *r1;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    r1 = av1_s6c2_c_002be098_ppp(a0, a1);
    *(u32 *)(r0 + 1160) = (u32)(av1_s6c2_uptr)r1;
}

void av1_s6c2_fn_00304848(u8 * a0, u8 * a1) {
    f32 r0;
    r0 = av1_s6c2_c_002be0f8_fpp(a0, a1);
    av1_s6c2_c_0032f0a8_vif((*(s32 *)(a0 + 200)), r0);
}

void av1_s6c2_fn_00304a30(u8 * a0, u8 * a1) {
    f32 r0;
    r0 = av1_s6c2_c_002be0f8_fpp(a0, a1);
    av1_s6c2_c_0032a688_vif((*(s32 *)(a0 + 200)), r0);
}

void av1_s6c2_fn_00305270(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_0032f820_vp(r0);
}

void av1_s6c2_fn_00305470(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_0028eed8_vpi(a0, (r0 != 0));
}

void av1_s6c2_fn_00306750(u8 * a0, u8 * a1) {
    f32 r0;
    r0 = av1_s6c2_c_002d27d0_fi((*(s32 *)(((u8 *)(av1_s6c2_uptr)(*(s32 *)(a0 + 200))) + 1188)));
    av1_s6c2_c_002bdfe0_vppf(a0, a1, r0);
}

void av1_s6c2_fn_003069d8(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_0030d218_vii((*(s32 *)(a0 + 200)), (r0 != 0));
}

void av1_s6c2_fn_00306d28(u8 * a0, u8 * a1) {
    f32 r0;
    r0 = av1_s6c2_c_002be0f8_fpp(a0, a1);
    av1_s6c2_c_00311710_vif((*(s32 *)(a0 + 200)), r0);
}

void av1_s6c2_fn_00306d58(u8 * a0, u8 * a1) {
    f32 r0;
    r0 = av1_s6c2_c_002be0f8_fpp(a0, a1);
    av1_s6c2_c_00311848_vif((*(s32 *)(a0 + 200)), r0);
}

void av1_s6c2_fn_00307468(u8 * a0, u8 * a1) {
    u8 *r0;
    u8 * loc_0;
    loc_0 = (u8 *)(av1_s6c2_uptr)(*(s32 *)(a0 + 200));
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_0030f088_vpp(loc_0, r0);
}

void av1_s6c2_fn_00307658(u8 * a0, u8 * a1) {
    u8 *r0;
    u8 *r1;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    r1 = av1_s6c2_c_002be098_ppp(a0, a1);
    *(u8 *)(r0 + 1385) = (u8)(r1 != 0);
}

void av1_s6c2_fn_00307778(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_002bdf98_vppi(a0, a1, (*(u8 *)(r0 + 1384)));
}

void av1_s6c2_fn_00307ad0(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_0031ee90_pi((*(s32 *)(((u8 *)(av1_s6c2_uptr)(*(s32 *)(a0 + 200))) + 1520)));
    av1_s6c2_c_002bdf98_vppp(a0, a1, r0);
}

void av1_s6c2_fn_00307d40(u8 * a0, u8 * a1) {
    f32 r0;
    r0 = av1_s6c2_c_002be0f8_fpp(a0, a1);
    av1_s6c2_c_0030e208_vif((*(s32 *)(a0 + 200)), r0);
}

void av1_s6c2_fn_00307d70(u8 * a0, u8 * a1) {
    f32 r0;
    u8 * loc_0;
    loc_0 = (u8 *)(av1_s6c2_uptr)(*(s32 *)(a0 + 200));
    r0 = av1_s6c2_c_002be0f8_fpp(a0, a1);
    av1_s6c2_c_00311980_vpf(loc_0, r0);
}

void av1_s6c2_fn_00308200(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_0028e390_vp(r0);
}

void av1_s6c2_fn_00308228(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_0028e3a0_vp(r0);
}

void av1_s6c2_fn_003087e0(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_00323d68_vpi(r0, ((*(s32 *)(a0 + 200)) + 64));
}

void av1_s6c2_fn_00308818(u8 * a0, u8 * a1) {
    u8 *r0;
    u8 *r1;
    s32 loc_0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    loc_0 = (r0 != 0);
    r1 = av1_s6c2_c_002be098_ppp(a0, a1);
    *(u8 *)(r1 + 1714) = (u8)loc_0;
}

void av1_s6c2_fn_00308d30(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002ded38_pi(((*(s32 *)(a0 + 200)) + 196));
    av1_s6c2_c_002bdf98_vppp(a0, a1, r0);
}

void av1_s6c2_fn_00308fb0(u8 * a0, u8 * a1) {
    av1_s6c2_u128 sp_buf[1];
    u8 *r0;
    r0 = av1_s6c2_c_002be150_pppp(a0, a1, ((u8 *)sp_buf));
    if ((*(u8 *)((u8 *)sp_buf)) != 0) {
        if (r0 != NULL) {
            av1_s6c2_c_0021d348_vp(r0);
        }
    }
}

void av1_s6c2_fn_003090b0(u8 * a0, u8 * a1) {
    av1_s6c2_u128 sp_buf[1];
    u8 *r0;
    r0 = av1_s6c2_c_002be150_pppp(a0, a1, ((u8 *)sp_buf));
    if ((*(u8 *)((u8 *)sp_buf)) != 0) {
        if (r0 != NULL) {
            av1_s6c2_c_0021d348_vp(r0);
        }
    }
}

void av1_s6c2_fn_003091b0(u8 * a0, u8 * a1) {
    av1_s6c2_u128 sp_buf[1];
    u8 *r0;
    r0 = av1_s6c2_c_002be150_pppp(a0, a1, ((u8 *)sp_buf));
    if ((*(u8 *)((u8 *)sp_buf)) != 0) {
        if (r0 != NULL) {
            av1_s6c2_c_0021d348_vp(r0);
        }
    }
}

void av1_s6c2_fn_003094c8(u8 * a0, u8 * a1) {
    u8 *r0;
    u8 * loc_0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    loc_0 = (a0 + (s32)((u32)(av1_s6c2_uptr)r0 << 2));
    av1_s6c2_c_002bdf98_vppi(a0, a1, (*(s16 *)(((u8 *)(av1_s6c2_uptr)(*(s32 *)(loc_0 + 240))) + 10)));
}

void av1_s6c2_fn_00309588(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_002bdf98_vppi(a0, a1, (*(s16 *)(((u8 *)(av1_s6c2_uptr)(*(s32 *)(((u8 *)(av1_s6c2_uptr)(*(s32 *)(r0 + 164))) + 240))) + 10)));
}

void av1_s6c2_fn_003095d0(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_002bdf98_vppi(a0, a1, (*(u8 *)(((u8 *)(av1_s6c2_uptr)(*(s32 *)(((u8 *)(av1_s6c2_uptr)(*(s32 *)(r0 + 164))) + 240))) + 10)));
}

void av1_s6c2_fn_00309618(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_002bdf98_vppi(a0, a1, ((*(s16 *)(((u8 *)(av1_s6c2_uptr)(*(s32 *)(((u8 *)(av1_s6c2_uptr)(*(s32 *)(r0 + 164))) + 240))) + 10)) & 65280));
}

void av1_s6c2_fn_00309dc0(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_002b94d8_vppp(a0, a1, r0);
}

void av1_s6c2_fn_00309e00(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_002b94f8_vppp(a0, a1, r0);
}

void av1_s6c2_fn_0030a710(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_002bdf98_vppp(a0, a1, (r0 + (s32)4));
}

void av1_s6c2_fn_0030a848(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_00233cd0_vipi(av1_s6c2_ext_0042861c_u32, r0, 1);
}

void av1_s6c2_fn_0030a878(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_00233cd0_vipi(av1_s6c2_ext_0042861c_u32, r0, 0);
}

s32 av1_s6c2_fn_0031e5b0(u8 * a0) {
    u8 *r0;
    u8 *r1;
    r0 = av1_s6c2_c_0031e588_pp(a0);
    r1 = av1_s6c2_c_0030d3d0_pp(a0);
    return ((u32)(av1_s6c2_uptr)r0 + (u32)(av1_s6c2_uptr)r1);
}

void av1_s6c2_fn_00324540(u8 * a0) {
    if ((*(s32 *)(a0 + 1720)) != 2) {
        av1_s6c2_c_0032d7e0_vp(a0);
        av1_s6c2_c_002bfd60_vi((*(s32 *)(((u8 *)(av1_s6c2_uptr)(*(s32 *)(a0 + 164))) + 12)));
    }
}

s32 av1_s6c2_fn_0032f180(u8 * a0) {
    u8 *r0;
    u8 *r1;
    r0 = av1_s6c2_c_0032f178_p0();
    r1 = av1_s6c2_c_002effe0_pp(a0);
    return ((u32)(av1_s6c2_uptr)r0 + (u32)(av1_s6c2_uptr)r1);
}

s32 av1_s6c2_fn_00330530(u8 * a0, u8 * a1, u8 * a2) {
    u8 *r0;
    u8 *r1;
    u8 * loc_0;
    u8 * loc_1;
    r0 = av1_s6c2_c_00330460_ppp(a0, a1);
    loc_0 = (r0 + (s32)2);
    loc_1 = (u8 *)(av1_s6c2_uptr)((u32)(av1_s6c2_uptr)a0 + (u32)(av1_s6c2_uptr)loc_0);
    r1 = av1_s6c2_c_00331230_ppp((a0 + (s32)1), r0);
    *(u32 *)a2 = (u32)(av1_s6c2_uptr)r1;
    return ((u32)(av1_s6c2_uptr)loc_1 - (u32)(av1_s6c2_uptr)a0);
}

void * av1_s6c2_fn_00331460(u8 * a0, u8 * a1) {
    u8 *r0;
    u8 *r1;
    u8 * phi_00331488_r2;
    r0 = av1_s6c2_c_00331358_ppp(a0, a1);
    if (r0 == NULL) {
        phi_00331488_r2 = (u8 *)(av1_s6c2_uptr)0;
    } else {
        r1 = av1_s6c2_c_003831b8_pi((*(s32 *)(r0 + 8)));
        phi_00331488_r2 = r1;
    }
    return phi_00331488_r2;
}

void av1_s6c2_fn_00334fa8(u8 * a0) {
    u8 *r1;
    u8 * loc_0;
    av1_s6c2_c_00334eb8_vp(a0);
    loc_0 = (u8 *)(av1_s6c2_uptr)(*(s32 *)(a0 + 48));
    if (loc_0 != NULL) {
        r1 = av1_s6c2_c_002126d0_pf((*(f32 *)a0));
        *(u32 *)loc_0 = (u32)(av1_s6c2_uptr)r1;
    }
}

void av1_s6c2_fn_0033d6f0(u8 * a0, f32 f0, f32 f1) {
    u8 * loc_0;
    loc_0 = (a0 + (s32)24832);
    av1_s6c2_c_00345770_vpf(loc_0, f0);
    av1_s6c2_c_003457c8_vpf(loc_0, f1);
}

void av1_s6c2_fn_0033d7f0(u8 * a0, u8 * a1, u8 * a2, u8 * a3) {
    u8 * loc_0;
    loc_0 = (a0 + (s32)25344);
    av1_s6c2_c_00335660_vppppp(loc_0, a1, a2, a3, a3);
    av1_s6c2_c_003402e0_vpff(loc_0, 0.5f, 0.5f);
}

void av1_s6c2_fn_0033d830(u8 * a0, f32 f0, f32 f1) {
    u8 * loc_0;
    loc_0 = (a0 + (s32)26224);
    av1_s6c2_c_00345770_vpf(loc_0, f0);
    av1_s6c2_c_003457c8_vpf(loc_0, f1);
}

void av1_s6c2_fn_0033f518(u8 * a0, u8 * a1) {
    av1_s6c2_c_0033f680_vp(a0);
    if (a1 != NULL) {
        av1_s6c2_c_0033f5a8_vpp(a1, a0);
    }
}

void av1_s6c2_fn_00343408(u8 * a0, u8 * a1) {
    u8 *r1;
    if ((*(s32 *)(a0 + 4)) != 0) {
        av1_s6c2_c_0021d348_vi((*(s32 *)(a0 + 4)));
    }
    r1 = av1_s6c2_c_0021d208_pp((a1 + (s32)1));
    *(u32 *)(a0 + 4) = (u32)(av1_s6c2_uptr)r1;
    if (r1 != NULL) {
        *(u8 *)((u8 *)(av1_s6c2_uptr)((u32)(av1_s6c2_uptr)r1 + (u32)(av1_s6c2_uptr)a1)) = (u8)0;
        *(u8 *)r1 = (u8)0;
    }
    *(u32 *)a0 = (u32)(av1_s6c2_uptr)a1;
}

void av1_s6c2_fn_00343730(u8 * a0) {
    u8 *r0;
    r0 = av1_s6c2_c_00383178_pi((*(s32 *)(a0 + 4)));
    av1_s6c2_c_00214640_vp(r0);
}

void av1_s6c2_fn_00348248(void) {
    u8 *r0;
    r0 = av1_s6c2_c_0021d158_pi(20);
    av1_s6c2_c_00339598_vp(r0);
}

void av1_s6c2_fn_00348280(void) {
    u8 *r0;
    r0 = av1_s6c2_c_0021d158_pi(192);
    av1_s6c2_c_00336818_vp(r0);
}

void av1_s6c2_fn_003482b8(void) {
    u8 *r0;
    r0 = av1_s6c2_c_0021d158_pi(1152);
    av1_s6c2_c_00337630_vp(r0);
}

void av1_s6c2_fn_003482f0(void) {
    u8 *r0;
    r0 = av1_s6c2_c_0021d158_pi(1232);
    av1_s6c2_c_00338a98_vp(r0);
}

s32 av1_s6c2_fn_0034b940(u8 * a0, u8 * a1) {
    u8 *r0;
    s32 phi_0034b968_r2;
    r0 = av1_s6c2_c_0034de08_ppp(a0, a1);
    if (r0 == NULL) {
        phi_0034b968_r2 = 0;
        goto L_0034b968;
    }
    av1_s6c2_c_0034b9f8_vp(a0);
    phi_0034b968_r2 = 1;
L_0034b968:;
    return phi_0034b968_r2;
}

void av1_s6c2_fn_0034d4b8(u8 * a0, u8 * a1) {
    u8 *r0;
    (void)a0;
    r0 = av1_s6c2_c_0021d158_pi(80);
    av1_s6c2_c_0034bde8_vpp(r0, a1);
}

void av1_s6c2_fn_0034d970(u8 * a0) {
    u8 *r0;
    r0 = av1_s6c2_c_0021d158_pi(16);
    av1_s6c2_c_0034c190_vpp(r0, a0);
}

void * av1_s6c2_fn_0034e2e0(u8 * a0, u8 * a1) {
    u8 * phi_0034e330_r2;
    if ((s32)(av1_s6c2_uptr)a1 == (*(u8 *)(a0 + 132))) {
        phi_0034e330_r2 = a1;
    } else {
        *(u8 *)(a0 + 132) = (u32)(av1_s6c2_uptr)a1;
        if ((*(s32 *)(a0 + 128)) == 0) {
            goto L_0034e32c;
        }
        if (a1 == NULL) {
            goto L_0034e324;
        }
        av1_s6c2_c_0035a440_vi((*(s32 *)(a0 + 128)));
        phi_0034e330_r2 = (u8 *)(av1_s6c2_uptr)(*(u8 *)(a0 + 132));
        goto L_0034e330;
L_0034e324:;
        av1_s6c2_c_0035a2a0_vi((*(s32 *)(a0 + 128)));
L_0034e32c:;
        phi_0034e330_r2 = (u8 *)(av1_s6c2_uptr)(*(u8 *)(a0 + 132));
    }
L_0034e330:;
    return phi_0034e330_r2;
}

s32 av1_s6c2_fn_0034ff40(f32 f0) {
    u8 *r0;
    s32 phi_0034ff70_r2;
    r0 = av1_s6c2_c_0034ff80_p0();
    if (r0 != NULL) {
        av1_s6c2_c_00352960_vpf(r0, f0);
        phi_0034ff70_r2 = 1;
    } else {
        phi_0034ff70_r2 = 0;
    }
    return phi_0034ff70_r2;
}

s32 av1_s6c2_fn_00350058(u8 * a0, u8 * a1, av1_s6c2_u128 a2) {
    u8 *r0;
    s32 phi_00350088_r2;
    (void)a0;
    (void)a1;
    r0 = av1_s6c2_c_00350320_p0();
    if (r0 != NULL) {
        av1_s6c2_c_00352ae0_vpq(r0, a2);
        phi_00350088_r2 = 1;
    } else {
        phi_00350088_r2 = 0;
    }
    return phi_00350088_r2;
}

s32 av1_s6c2_fn_00350098(u8 * a0, u8 * a1, u8 * a2) {
    u8 *r0;
    s32 phi_003500c8_r2;
    (void)a0;
    (void)a1;
    r0 = av1_s6c2_c_00350320_p0();
    if (r0 != NULL) {
        av1_s6c2_c_00352af0_vpp(r0, a2);
        phi_003500c8_r2 = 1;
    } else {
        phi_003500c8_r2 = 0;
    }
    return phi_003500c8_r2;
}

s32 av1_s6c2_fn_003500d8(u8 * a0, u8 * a1, av1_s6c2_u128 a2) {
    u8 *r0;
    s32 phi_00350108_r2;
    (void)a0;
    (void)a1;
    r0 = av1_s6c2_c_00350320_p0();
    if (r0 != NULL) {
        av1_s6c2_c_00352b10_vpq(r0, a2);
        phi_00350108_r2 = 1;
    } else {
        phi_00350108_r2 = 0;
    }
    return phi_00350108_r2;
}

s32 av1_s6c2_fn_00350118(u8 * a0, u8 * a1, u8 * a2) {
    u8 *r0;
    s32 phi_00350148_r2;
    (void)a0;
    (void)a1;
    r0 = av1_s6c2_c_00350320_p0();
    if (r0 != NULL) {
        av1_s6c2_c_00352b38_vpp(r0, a2);
        phi_00350148_r2 = 1;
    } else {
        phi_00350148_r2 = 0;
    }
    return phi_00350148_r2;
}

s32 av1_s6c2_fn_00350158(f32 f0) {
    u8 *r0;
    s32 phi_00350188_r2;
    r0 = av1_s6c2_c_00350320_p0();
    if (r0 != NULL) {
        av1_s6c2_c_00352b70_vpf(r0, f0);
        phi_00350188_r2 = 1;
    } else {
        phi_00350188_r2 = 0;
    }
    return phi_00350188_r2;
}

s32 av1_s6c2_fn_00350198(f32 f0) {
    u8 *r0;
    s32 phi_003501c8_r2;
    r0 = av1_s6c2_c_00350320_p0();
    if (r0 != NULL) {
        av1_s6c2_c_00352ba8_vpf(r0, f0);
        phi_003501c8_r2 = 1;
    } else {
        phi_003501c8_r2 = 0;
    }
    return phi_003501c8_r2;
}

s32 av1_s6c2_fn_003501d8(f32 f0) {
    u8 *r0;
    s32 phi_00350208_r2;
    r0 = av1_s6c2_c_00350320_p0();
    if (r0 != NULL) {
        av1_s6c2_c_00352be0_vpf(r0, f0);
        phi_00350208_r2 = 1;
    } else {
        phi_00350208_r2 = 0;
    }
    return phi_00350208_r2;
}

void * av1_s6c2_fn_00350458(u8 * a0, u8 * a1) {
    u8 *r0;
    u8 *r1;
    u8 * phi_00350494_r2;
    r0 = av1_s6c2_c_003505f8_ppp(a0, a1);
    if (r0 == NULL) {
        r1 = av1_s6c2_c_00350760_ppp(a0, a1);
        phi_00350494_r2 = r1;
    } else {
        phi_00350494_r2 = (u8 *)(av1_s6c2_uptr)0;
    }
    return phi_00350494_r2;
}

void av1_s6c2_fn_003504a8(u8 * a0, u8 * a1) {
    u8 *r0;
    (void)a0;
    if (a1 == NULL) {
        goto L_003504d8;
    }
    r0 = av1_s6c2_c_00350958_p0();
    if (r0 != NULL) {
        goto L_003504dc;
    }
    av1_s6c2_c_00355698_vpi(a1, 3);
L_003504d8:;
L_003504dc:;
}

s32 av1_s6c2_fn_00350570(u8 * a0, u8 * a1, f32 f0) {
    u8 *r0;
    s32 phi_003505a0_r2;
    r0 = av1_s6c2_c_003505f8_ppp(a0, a1);
    if (r0 != NULL) {
        av1_s6c2_c_003537f0_vpf(r0, f0);
        phi_003505a0_r2 = 1;
    } else {
        phi_003505a0_r2 = 0;
    }
    return phi_003505a0_r2;
}

s32 av1_s6c2_fn_003505b0(u8 * a0, u8 * a1, f32 f0) {
    u8 *r0;
    s32 phi_003505e0_r2;
    r0 = av1_s6c2_c_003505f8_ppp(a0, a1);
    if (r0 != NULL) {
        av1_s6c2_c_003538b0_vpf(r0, f0);
        phi_003505e0_r2 = 1;
    } else {
        phi_003505e0_r2 = 0;
    }
    return phi_003505e0_r2;
}

s32 av1_s6c2_fn_003507d0(u8 * a0, u8 * a1, f32 f0) {
    u8 *r0;
    s32 phi_00350800_r2;
    r0 = av1_s6c2_c_00350b38_ppp(a0, a1);
    if (r0 != NULL) {
        av1_s6c2_c_003537f0_vpf(r0, f0);
        phi_00350800_r2 = 1;
    } else {
        phi_00350800_r2 = 0;
    }
    return phi_00350800_r2;
}

s32 av1_s6c2_fn_00350810(u8 * a0, u8 * a1, f32 f0) {
    u8 *r0;
    s32 phi_00350840_r2;
    r0 = av1_s6c2_c_00350b38_ppp(a0, a1);
    if (r0 != NULL) {
        av1_s6c2_c_003538b0_vpf(r0, f0);
        phi_00350840_r2 = 1;
    } else {
        phi_00350840_r2 = 0;
    }
    return phi_00350840_r2;
}

s32 av1_s6c2_fn_00350850(u8 * a0, u8 * a1, f32 f0, f32 f1) {
    u8 *r0;
    s32 phi_0035088c_r2;
    r0 = av1_s6c2_c_00350b38_ppp(a0, a1);
    if (r0 != NULL) {
        av1_s6c2_c_00353860_vpff(r0, f0, f1);
        phi_0035088c_r2 = 1;
    } else {
        phi_0035088c_r2 = 0;
    }
    return phi_0035088c_r2;
}

void * av1_s6c2_fn_00350958(u8 * a0, u8 * a1) {
    u8 *r0;
    u8 *r1;
    u8 * phi_00350984_r2;
    r0 = av1_s6c2_c_00350b38_ppp(a0, a1);
    if (r0 != NULL) {
        r1 = av1_s6c2_c_003535e0_pp(r0);
        phi_00350984_r2 = r1;
    } else {
        phi_00350984_r2 = (u8 *)(av1_s6c2_uptr)0;
    }
    return phi_00350984_r2;
}

s32 av1_s6c2_fn_00350b38(u8 * a0, u8 * a1) {
    u8 *r0;
    u8 *r1;
    s32 loc_0;
    s32 phi_00350b84_r2;
    if (a1 != NULL) {
        r0 = av1_s6c2_c_003556e8_pp(a1);
        if (r0 == NULL) {
            phi_00350b84_r2 = 0;
            goto L_00350b84;
        }
        r1 = av1_s6c2_c_003535c0_pp(r0);
        loc_0 = (s32)(av1_s6c2_uptr)((((u32)(av1_s6c2_uptr)r1 ^ (u32)(av1_s6c2_uptr)a0) != 0) ? (u8 *)(av1_s6c2_uptr)0 : r0);
        phi_00350b84_r2 = loc_0;
    } else {
        phi_00350b84_r2 = 0;
    }
L_00350b84:;
    return phi_00350b84_r2;
}

void av1_s6c2_fn_003536f0(u8 * a0) {
    if ((*(s32 *)(a0 + 8)) != 0) {
        av1_s6c2_c_0034f628_vii((*(s32 *)(a0 + 8)), 1);
        av1_s6c2_c_0034fb78_vii((*(s32 *)(((u8 *)(av1_s6c2_uptr)(*(s32 *)(a0 + 8))) + 24)), (*(s32 *)(a0 + 8)));
        *(u32 *)(a0 + 8) = 0;
    }
    *(u32 *)(a0 + 28) = 3;
}

void av1_s6c2_fn_00353ab0(u8 * a0) {
    f32 r0;
    f32 r1;
    r0 = av1_s6c2_c_0034c250_fi((*(s32 *)(a0 + 4)));
    *(f32 *)(a0 + 40) = r0;
    r1 = av1_s6c2_c_0034c2c8_fi((*(s32 *)(a0 + 4)));
    *(f32 *)(a0 + 44) = r1;
}

void av1_s6c2_fn_00355660(void) {
    av1_s6c2_c_003555a8_v0();
    av1_s6c2_c_003553c8_v0();
}

void av1_s6c2_fn_00355698(u8 * a0, u8 * a1) {
    if ((*(s32 *)a0) != 0) {
        av1_s6c2_c_003538e0_vii((*(s32 *)a0), 0);
    }
    if (((u32)(av1_s6c2_uptr)a1 & 1) != 0) {
        av1_s6c2_c_00355a90_vp(a0);
    }
}

void av1_s6c2_fn_00362338(u8 * a0) {
    av1_s6c2_c_003626e8_vp(a0);
    av1_s6c2_c_00362bd0_vp((a0 + (s32)112));
}

void av1_s6c2_fn_00362368(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_00362c08_ppp(a1, (a0 + (s32)56));
    if (r0 != NULL) {
        av1_s6c2_c_00362ca0_vpp((a0 + (s32)112), a1);
    }
}

void * av1_s6c2_fn_003635f0(u8 * a0, u8 * a1, u8 * a2) {
    u8 *r0;
    *(u32 *)a0 = (u32)(av1_s6c2_uptr)a1;
    *(u32 *)(a0 + 4) = (u32)(av1_s6c2_uptr)a2;
    r0 = av1_s6c2_c_003811d0_pip((*(s32 *)a2), a1);
    if (r0 != NULL) {
        av1_s6c2_c_00363670_vp(a0);
    }
    return a0;
}
