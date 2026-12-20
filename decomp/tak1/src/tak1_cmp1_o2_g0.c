#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0010b390(s32, s32, s32, s32);
extern s32 av1_fn_0010b550(s32);
extern s32 av1_fn_0010c7a8(s32);
extern s32 av1_fn_0010c970(s32, s32);
extern s32 av1_fn_0010fc18(s32, s32);
extern s32 av1_fn_0011a5c8(s32, s32);
extern s32 av1_fn_0011c698(s32, s32);
extern s32 av1_fn_00122c08(s32, s32, s32);
extern s32 av1_fn_001238f8(s32, s32);
extern s32 av1_fn_00123970(s32, s32, s32, s32);
extern s32 av1_fn_00123990(s32, s32, s32, s32);
extern s32 av1_fn_00136bf0(s32);
extern s32 av1_fn_00138790(s32, s32, s32);
extern s32 av1_fn_0013fed0(void);
extern s32 av1_fn_0013fed8(s32);
extern s32 av1_fn_00140518();
extern s32 av1_fn_00141678(s32);
extern s32 av1_fn_00141878(s32);
extern s32 av1_fn_00141ec8(s32, s32, s32);
extern s32 av1_fn_00143088(s32, s32);
extern s32 av1_fn_001472d0(s32, s32, s32, s32);
extern s32 av1_fn_0014ee50(s32, s32);
extern s32 av1_fn_0014fbf8(s32);
extern s32 av1_fn_0014fc98(void);
extern s32 av1_fn_001514f0(s32, s32, s32, s32);
extern s32 av1_fn_00152578(s32, s32);
extern s32 av1_fn_001525f8(s32);
extern s32 av1_fn_001532d8(s32, s32);
extern s32 av1_fn_0018e410(s32, s32);
extern s32 av1_fn_0018e4b8(s32, s32, s32, s32);
extern s32 av1_fn_0018ee88(s32, s32);
extern s32 av1_fn_001912f8(s32);
extern s32 av1_fn_00193b18(s32, s32, s32);
extern s32 av1_fn_0019d770(s32);
extern s32 av1_fn_0019d7a0(s32);
extern s32 av1_fn_0019d800(s32);
extern s32 av1_fn_001a3d18(s32);
extern s32 av1_fn_001a4240(s32, s32);
extern s32 av1_fn_001a4cf0(s32);
extern s32 av1_fn_001afe88(s32);
extern s32 av1_fn_001afe90(s32, f32, f32);
extern s32 av1_fn_001afee0(s32);
extern s32 av1_fn_001afee8(s32, f32);
extern s32 av1_fn_001afef0(s32);
extern s32 av1_fn_001afef8(s32, f32);
extern s32 av1_fn_001b0ad8(s32, s32);
extern s32 av1_fn_001b1758(void);
extern s32 av1_fn_001b9458(s32, s32);
extern s32 av1_fn_001b94d0(s32);
extern s32 av1_fn_001be110(s32, s32, s32, s32);
extern s32 av1_fn_001be1d8(s32, s32, s32, s32);
extern s32 av1_fn_001be308(s32, s32);
extern s32 av1_fn_001be468(s32, s32);
extern s32 av1_fn_001bfbb0(s32, s32, s32, s32, f32, f32);
extern s32 av1_fn_001c0c48(s32, s32);
extern s32 av1_fn_001c19a0(s32, s32, s32, s32);
extern s32 av1_fn_001c44f0(s32, s32, s32, s32);
extern s32 av1_fn_001c4750(s32, s32, s32, s32);
extern s32 av1_fn_001c48a8(s32, s32);
extern s32 av1_fn_001c4ad8(s32, s32, s32, s32);
extern s32 av1_fn_001c6670(s32);
extern s32 av1_fn_001c6728(s32);
extern s32 av1_fn_001c7368(s32, s32);
extern s32 av1_fn_001d3588(s32);
extern s32 av1_fn_001e1c60(s32);
extern s32 av1_fn_001e32c0(s32, s32);
extern s32 av1_fn_001e3fd0(s32);
extern s32 av1_fn_001e5fb0(s32);
extern s32 av1_fn_001e72b8(s32);
extern s32 av1_fn_001eb498(s32);
extern s32 av1_fn_001f4060(s32, s32);
extern s32 av1_fn_001f40b0(s32, s32);
extern s32 av1_fn_001f4338(s32, s32);
extern s32 av1_fn_001f56d0(s32);
extern s32 av1_fn_001f5710();
extern s32 av1_fn_001f62c0(s32);
extern s32 av1_fn_001f84d8(s32, s32, s32);
extern s32 av1_fn_001f9898(s32, s32);
extern s32 av1_fn_00202048(s32, s32);
extern s32 av1_fn_00204628(s32, s32, s32, s32, f32, f32);
extern s32 av1_fn_00205dc8(s32, s32, s32, s32);
extern s32 av1_fn_00206008(void);
extern s32 av1_fn_00212798(f32);
extern s32 av1_fn_00213610(void);
extern s32 av1_fn_00214698(void);
extern s32 av1_fn_00214740(void);
extern s32 av1_fn_00214778(s32);
extern s32 av1_fn_00214830(s32, s32, s32);
extern s32 av1_fn_002148c0(s32);
extern s32 av1_fn_002149b8(s32, s32);
extern s32 av1_fn_00214f88(s32, s32);
extern s32 av1_fn_002151f0(s32);
extern s32 av1_fn_00215238(s32, s32, s32, s32);
extern s32 av1_fn_002174f0(s32, s32);
extern s32 av1_fn_002178f0(s32);
extern s32 av1_fn_0021a658(s32);
extern s32 av1_fn_0021aa70(s32, s32, s32);
extern s32 av1_fn_0021ab18(s32, s32, s32);
extern s32 av1_fn_0021aee0(s32);
extern s32 av1_fn_0021b000(s32, s32, s32, s32);
extern s32 av1_fn_0021b170(s32, s32, s32, s32);
extern s32 av1_fn_0021b238(s32, s32);
extern s32 av1_fn_0021ca78(s32, s32, s32);
extern s32 av1_fn_0021ccd8(s32, s32);
extern s32 av1_fn_0021d098(s32);
extern s32 av1_fn_0021d158(s32);
extern s32 av1_fn_0021d208(s32);
extern s32 av1_fn_0021d2b8(s32);
extern s32 av1_fn_0021d348(s32);
extern s32 av1_fn_0021f030(s32, s32);
extern s32 av1_fn_0021f078(s32, s32, s32, s32);
extern s32 av1_fn_0021f688(s32, s32, s32, s32);
extern s32 av1_fn_0021f800(s32);
extern s32 av1_fn_0021f948(void);
extern s32 av1_fn_00226b30(s32, s32, s32);
extern s32 av1_fn_00226b80();
extern s32 av1_fn_00229f38(void);
extern s32 av1_fn_0022a6e0();
extern s32 av1_fn_0022a780();
extern s32 av1_fn_0022a950(s32, s32);
extern s32 av1_fn_0022ad28(s32, s32, s32);
extern s32 av1_fn_0022af58(s32, s32);
extern s32 av1_fn_0022b4a0(s32, s32, s32, s32);
extern s32 av1_fn_0022bcd8(s32, s32, s32, s32);
extern s32 av1_fn_0022d0d0(s32, s32, s32);
extern s32 av1_fn_0022d6c0(s32);
extern s32 av1_fn_0022d810(s32, s32, s32, s32);
extern s32 av1_fn_0022f660(s32);
extern s32 av1_fn_00234df8(s32, s32, s32, s32);
extern s32 av1_fn_00236340(s32, s32, s32, s32);
extern s32 av1_fn_00238b80(s32, s32, s32, s32);
extern s32 av1_fn_0023e978(s32, s32);
extern s32 av1_fn_00245fc8(s32, s32);
extern s32 av1_fn_0024b238(s32, s32, s32, s32);
extern s32 av1_fn_0024ce68(void);
extern s32 av1_fn_0024d578(s32, s32, s32);
extern s32 av1_fn_0024d7e0(s32, s32);
extern s32 av1_fn_002529e0(s32, s32);
extern s32 av1_fn_00253cc0(void);
extern s32 av1_fn_00253cd0(s32, s32);
extern s32 av1_fn_00254248(void);
extern s32 av1_fn_00254680(s32, s32, s32, s32);
extern s32 av1_fn_00257f38(void);
extern s32 av1_fn_00258630(s32, s32, s32, s32);
extern s32 av1_fn_002597e8(s32, s32, s32, s32);
extern s32 av1_fn_0025cc00(s32, s32);
extern s32 av1_fn_0025cc40(s32, s32);
extern s32 av1_fn_0025d6f0(s32);
extern s32 av1_fn_0025f990(s32, s32);
extern s32 av1_fn_0025fa60(s32, s32);
extern s32 av1_fn_0025faf8(s32, s32);
extern s32 av1_fn_00268f78(s32, s32);
extern s32 av1_fn_00269388(s32, s32);
extern s32 av1_fn_0026b490(s32, s32);
extern s32 av1_fn_0026bba0(s32, s32);
extern s32 av1_fn_0026c598(s32, s32);
extern s32 av1_fn_002739e8(s32, s32, s32, s32);
extern s32 av1_fn_0027a070(s32, s32, s32, s32);
extern s32 av1_fn_0027b798(s32, s32, s32, s32);
extern s32 av1_fn_00281300(s32);
extern s32 av1_fn_00283900(s32, s32);
extern s32 av1_fn_002841a0(s32);
extern s32 av1_fn_00284480(s32, s32);
extern s32 av1_fn_00285138(s32, s32, s32, s32);
extern s32 av1_fn_00285580(s32);
extern s32 av1_fn_002855b0(s32, s32, s32);
extern s32 av1_fn_00286768(s32);
extern s32 av1_fn_00286a30(void);
extern s32 av1_fn_00286dc0(s32, s32);
extern s32 av1_fn_00286e70(s32, s32, s32);
extern s32 av1_fn_00287410(s32);
extern s32 av1_fn_00287450(s32);
extern s32 av1_fn_002878b0(s32, s32, s32);
extern s32 av1_fn_00287fe0(s32, s32, f32, f32);
extern s32 av1_fn_002881e0(s32, s32, s32);
extern s32 av1_fn_00288208(s32, s32, s32, f32, f32);
extern s32 av1_fn_00288230(s32, s32, s32);
extern s32 av1_fn_00288340(s32);
extern s32 av1_fn_002883d0(s32, f32);
extern s32 av1_fn_00288480(s32);
extern s32 av1_fn_00288920(s32, s32, s32);
extern s32 av1_fn_002889e8(s32);
extern s32 av1_fn_00289430(s32);
extern s32 av1_fn_0028ba78(s32);
extern s32 av1_fn_0028baa0(void);
extern s32 av1_fn_0028bc20(s32, s32, s32, s32);
extern s32 av1_fn_0028be20(s32, s32, s32, s32);
extern s32 av1_fn_0028c110(s32, s32, s32);
extern s32 av1_fn_0028c1f8(s32, s32, s32, s32);
extern s32 av1_fn_0028cfa0(s32, s32);
extern s32 av1_fn_0028d5c0(s32, s32, s32, s32);
extern s32 av1_fn_0028d9e0(s32);
extern s32 av1_fn_0028e020(s32, s32);
extern s32 av1_fn_0028e390(s32);
extern s32 av1_fn_0028e3a0(s32);
extern s32 av1_fn_0028e3b0(s32);
extern s32 av1_fn_0028edb0(s32);
extern s32 av1_fn_0028eed8(s32, s32);
extern s32 av1_fn_0028f368(s32);
extern s32 av1_fn_0028f398(s32, s32);
extern s32 av1_fn_0028f5e8(s32, s32, s32);
extern s32 av1_fn_0028f898(s32);
extern s32 av1_fn_00297c10(s32);
extern s32 av1_fn_00298c70(s32, s32);
extern s32 av1_fn_00298cc0(s32, s32);
extern s32 av1_fn_0029c5e0(s32, s32, s32, f32);
extern s32 av1_fn_0029cf08(s32);
extern s32 av1_fn_002a0a68(s32, s32);
extern s32 av1_fn_002a2410(s32, s32, s32, s32);
extern s32 av1_fn_002a2638(s32, s32);
extern s32 av1_fn_002a2980(void);
extern s32 av1_fn_002a2b00(s32);
extern s32 av1_fn_002a2c40(s32);
extern s32 av1_fn_002a2f48(s32, s32, s32, s32, f32, f32, f32, f32);
extern s32 av1_fn_002a44c8(s32);
extern s32 av1_fn_002a7360(s32, s32);
extern s32 av1_fn_002a8610(s32, s32, s32, s32);
extern s32 av1_fn_002a8ba0(s32);
extern s32 av1_fn_002ac760(s32);
extern s32 av1_fn_002aceb0(void);
extern s32 av1_fn_002ae118(s32);
extern s32 av1_fn_002ae3e8(s32, s32, s32);
extern s32 av1_fn_002ae948(s32, s32, s32);
extern s32 av1_fn_002af738(s32, s32);
extern s32 av1_fn_002b1480(s32, s32, s32, s32);
extern s32 av1_fn_002b2448(s32, s32, s32, s32);
extern s32 av1_fn_002b2640(s32, s32, s32, s32);
extern s32 av1_fn_002b2cd8(s32);
extern s32 av1_fn_002b2da0(s32);
extern s32 av1_fn_002b3ac0(s32, s32, s32, s32, f32, f32, f32, f32);
extern s32 av1_fn_002b4460(s32);
extern s32 av1_fn_002b44f0(s32);
extern s32 av1_fn_002b5280(s32, s32);
extern s32 av1_fn_002b7c70(s32, s32);
extern s32 av1_fn_002b80e0(s32);
extern s32 av1_fn_002bdf98(s32, s32, s32);
extern s32 av1_fn_002bdfe0(s32, s32);
extern s32 av1_fn_002be098();
extern s32 av1_fn_002be0f8();
extern s32 av1_fn_002be150(s32, s32, s32);
extern s32 av1_fn_002be530(s32, s32, s32);
extern s32 av1_fn_002be8c8(s32, s32);
extern s32 av1_fn_002be900(void);
extern s32 av1_fn_002be990(s32, s32, f32);
extern s32 av1_fn_002bee88(s32, s32);
extern s32 av1_fn_002bf1d8(s32, s32);
extern s32 av1_fn_002bf828(s32);
extern s32 av1_fn_002bf9a0(s32, f32);
extern s32 av1_fn_002bfd28(s32, s32);
extern s32 av1_fn_002c03d0(s32);
extern s32 av1_fn_002c0900(s32, s32, s32);
extern s32 av1_fn_002c1580(s32);
extern s32 av1_fn_002c1660(s32);
extern s32 av1_fn_002c1a10(s32, s32, s32, s32);
extern s32 av1_fn_002c1bc0(s32, s32, s32, s32);
extern s32 av1_fn_002c2228(s32, s32, s32, s32);
extern s32 av1_fn_002c2328(s32, s32);
extern s32 av1_fn_002c2848(s32);
extern s32 av1_fn_002c3920(s32, s32, s32, s32);
extern s32 av1_fn_002c3a80(s32, s32, s32, s32);
extern s32 av1_fn_002c4888(s32, s32);
extern s32 av1_fn_002c4a70(s32, s32, s32, s32);
extern s32 av1_fn_002c5288(s32);
extern s32 av1_fn_002c5780(s32, s32, s32);
extern s32 av1_fn_002c5ee0(s32, s32, s32);
extern s32 av1_fn_002c6370(s32, s32, s32);
extern s32 av1_fn_002c6af8(s32, s32);
extern s32 av1_fn_002c7188(s32, s32, s32, s32);
extern s32 av1_fn_002c72c8(s32, s32);
extern s32 av1_fn_002c7398(s32);
extern s32 av1_fn_002c77d0(s32);
extern s32 av1_fn_002c8030(s32);
extern s32 av1_fn_002cbf80(s32, s32);
extern s32 av1_fn_002cc270(s32, s32, s32);
extern s32 av1_fn_002cd0f0(s32, s32, s32, s32);
extern s32 av1_fn_002cfe48(s32, s32, s32, s32);
extern s32 av1_fn_002d0588(s32, s32);
extern s32 av1_fn_002d24e0(s32, s32, f32, f32);
extern s32 av1_fn_002d27d0(s32);
extern s32 av1_fn_002d2be0(void);
extern s32 av1_fn_002d2c28(s32, s32, s32, s32);
extern s32 av1_fn_002d2dc0(s32, s32);
extern s32 av1_fn_002d3080(s32, s32);
extern s32 av1_fn_002d30f0(s32, s32, s32);
extern s32 av1_fn_002d5500(s32, s32, s32, s32);
extern s32 av1_fn_002d5688(s32, s32, s32, s32);
extern s32 av1_fn_002daae8(void);
extern s32 av1_fn_002db498(s32);
extern s32 av1_fn_002db750(s32);
extern s32 av1_fn_002dc8b8(s32, f32);
extern s32 av1_fn_002dcd88(s32, s32, s32);
extern s32 av1_fn_002dcdb8(s32, s32);
extern s32 av1_fn_002dcde0(s32, s32);
extern s32 av1_fn_002dce70(s32, s32);
extern s32 av1_fn_002dd0b8();
extern s32 av1_fn_002dd198(s32);
extern s32 av1_fn_002dd1d0(s32, s32);
extern s32 av1_fn_002dd218(s32, s32);
extern s32 av1_fn_002de4f8(s32, s32, s32);
extern s32 av1_fn_002dea20(s32, s32, s32);
extern s32 av1_fn_002deb70(s32, s32, f32);
extern s32 av1_fn_002deb90(s32, s32, f32);
extern s32 av1_fn_002ded78(s32, s32, s32);
extern s32 av1_fn_002dee70(s32, s32);
extern s32 av1_fn_002df3e8(s32, s32, s32);
extern s32 av1_fn_002df748(void);
extern s32 av1_fn_002dfc00(s32);
extern s32 av1_fn_002dffe0(s32);
extern s32 av1_fn_002e14e8(s32, s32, s32, s32);
extern s32 av1_fn_002e64f8(s32, s32);
extern s32 av1_fn_002e6660(s32, s32, s32, s32);
extern s32 av1_fn_002e8de8(s32, s32);
extern s32 av1_fn_002eea88(s32, s32);
extern s32 av1_fn_002eeab8(s32);
extern s32 av1_fn_002f49d8(s32);
extern s32 av1_fn_002f7788(s32, s32);
extern s32 av1_fn_002f7ae8(s32, s32);
extern s32 av1_fn_002fb4e0(void);
extern s32 av1_fn_0030b988();
extern s32 av1_fn_0030baa0(s32, s32, s32);
extern s32 av1_fn_0030d218(void);
extern s32 av1_fn_0030d7f8(s32, s32);
extern s32 av1_fn_003215f0(s32, s32);
extern s32 av1_fn_00321740(s32);
extern s32 av1_fn_003239f8(s32);
extern s32 av1_fn_00324b80(s32, s32);
extern s32 av1_fn_00326fe8(s32, s32);
extern s32 av1_fn_00327090(s32);
extern s32 av1_fn_003270b0(s32);
extern s32 av1_fn_00329fd0(s32, f32);
extern s32 av1_fn_0032b900(void);
extern s32 av1_fn_0032ec58(s32, s32, s32);
extern s32 av1_fn_0032ee80(void);
extern s32 av1_fn_0032efb0(s32);
extern s32 av1_fn_00332ea8(s32, s32);
extern s32 av1_fn_00334238(s32, s32);
extern s32 av1_fn_003398b0(s32);
extern s32 av1_fn_0033a7e8(s32, s32);
extern s32 av1_fn_0033a8e8(s32, s32);
extern s32 av1_fn_0033b730(s32, s32);
extern s32 av1_fn_0033f4a0(s32, s32);
extern s32 av1_fn_0033f578(s32);
extern s32 av1_fn_0033f680(s32);
extern s32 av1_fn_0033f838(s32, s32, s32, s32);
extern s32 av1_fn_00340e98(s32);
extern s32 av1_fn_00340f10(s32);
extern s32 av1_fn_00343160(s32, s32, s32);
extern s32 av1_fn_00343ab0(s32, s32);
extern s32 av1_fn_00345bc0(s32, s32);
extern s32 av1_fn_0034c200(s32);
extern s32 av1_fn_0034ca70(s32, s32, s32);
extern s32 av1_fn_0034de18(void);
extern s32 av1_fn_0034fa28(s32, s32);
extern s32 av1_fn_0034fa90(s32, s32);
extern s32 av1_fn_0034fb78(s32, s32);
extern s32 av1_fn_0034fcf8(s32, s32);
extern s32 av1_fn_00351f50(s32, s32, f32);
extern s32 av1_fn_00352378(s32, s32);
extern s32 av1_fn_003535c8(s32);
extern s32 av1_fn_00353600(s32);
extern s32 av1_fn_00353610(s32, s32);
extern s32 av1_fn_00353618(s32, s32);
extern s32 av1_fn_00353a88(s32);
extern s32 av1_fn_00353d68(s32, s32);
extern s32 av1_fn_00353e78(s32);
extern s32 av1_fn_00354110(s32, s32);
extern s32 av1_fn_00354468(s32, s32);
extern s32 av1_fn_00354520(s32, s32);
extern s32 av1_fn_00354528(void);
extern s32 av1_fn_00358580(s32, s32);
extern s32 av1_fn_00362338(s32);
extern s32 av1_fn_00363138(s32, s32, s32);
extern s32 av1_fn_00363638(s32, s32);
extern s32 av1_fn_00363668(s32);
extern s32 av1_fn_00363670(s32);
extern s32 av1_fn_003636d8(s32);
extern s32 av1_fn_00364420(s32, s32);
extern s32 av1_fn_003653e0();
extern s32 av1_fn_00366640(s32, s32, s32, s32);
extern s32 av1_fn_003689f8(s32, s32, s32, s32);
extern s32 av1_fn_0036afa8(s32);
extern s32 av1_fn_00377b58(s32, s32, s32, s32);
extern s32 av1_fn_00377b80(s32, s32);
extern s32 av1_fn_00377bf8(s32, s32);
extern s32 av1_fn_003781a8(s32, s32);
extern s32 av1_fn_003781d8(s32, s32, s32, s32);
extern s32 av1_fn_0037b6f0(s32, s32);
extern s32 av1_fn_0037c188(s32, s32, s32, s32);
extern s32 av1_fn_0037cdc8(void);
extern s32 av1_fn_00380bb0(s32, s32, s32, s32, f32);
extern s32 av1_fn_00380c84(s32, s32, s32);
extern s32 av1_fn_00380d34(s32, s32, s32, s32);
extern s32 av1_fn_00380e38(s32, s32, s32);
extern s32 av1_fn_00380ef8(s32, s32);
extern s32 av1_fn_003811d0(s32, s32);
extern s32 av1_fn_0038131c(s32);
extern s32 av1_fn_00381438(void);
extern s32 av1_fn_00381908(s32, s32, s32);
extern s32 av1_fn_003821d0(s32, s32, s32);
extern s32 av1_fn_00383240(s32);
extern s32 av1_fn_00383290(void);
extern s32 av1_fn_00385298(s32, s32);
extern s32 av1_fn_00385390(s32, s32, s32);
extern s32 av1_fn_00385460(s32, s32);
extern s32 av1_fn_0038b470(s32);
extern s32 av1_fn_0038b480(s32);
extern s32 av1_fn_0038b6e0(s32);
extern s32 av1_fn_0038d5f8(s32);
extern s32 av1_fn_0038e098(s32, s32, s32, s32);
extern s32 av1_fn_0038ff48(s32, s32, s32);
extern s32 av1_fn_00390218(void);
extern s32 av1_fn_00390260(void);
extern s32 av1_fn_00397390(s32, s32, s32);
extern s32 av1_fn_003991d8(s32);
extern s32 av1_fn_0039abb0(s32, s32);

s32 func_00122D18(s32 a0, s32 a1, s32 a2) {
s32 v0 = 0;
s32 v1 = 0;
s32 a3 = 0;
s32 t0 = 0;
s32 t1 = 0;
s32 t2 = 0;
(void)v0;
(void)v1;
(void)a3;
(void)t0;
(void)t1;
(void)t2;
(void)a0;
(void)a1;
(void)a2;
t0 = a0;
a3 = *(s32 *)PS2_PTR(t0 + 0);
{ int c2 = (a3 == 0);
v0 = 0;
if (c2) goto L_00122e20; }
{ int c4 = (a2 == 0);
v0 = a1 << 2;
if (c4) goto L_00122d68; }
v0 = t0 + v0;
a0 = 1;
v1 = *(s32 *)PS2_PTR(v0 + 52);
a1 = v1 << 1;
v0 = a3 + a1;
v1 = *(u8 *)PS2_PTR(v0 + 0);
{ int c12 = (v1 != a0);
a2 = 0;
if (c12) goto L_00122d60; }
v1 = v0;
v0 = *(u8 *)PS2_PTR(v1 + 1);
v0 = (u32)v0 < (u32)1;
a2 = v0;
L_00122d60:;
v0 = a2;
return v0;
L_00122d68:;
v0 = t0 + a1;
v1 = *(u8 *)PS2_PTR(v0 + 160);
{ int c22 = (v1 == 0);
v0 = a1 << 2;
if (c22) goto L_00122dcc; }
t2 = 0;
v0 = t0 + v0;
a1 = *(s32 *)PS2_PTR(v0 + 52);
a0 = 1;
a2 = a1 << 1;
v0 = a3 + a2;
v1 = *(u8 *)PS2_PTR(v0 + 0);
{ int c31 = (v1 != a0);
t1 = 0;
if (c31) goto L_00122dac; }
v1 = v0;
v0 = *(u8 *)PS2_PTR(v1 + 1);
v0 = (u32)v0 < (u32)1;
t1 = v0;
L_00122dac:;
v0 = t1 & 0xff;
{ int c38 = (v0 == 0);
v0 = t0 + a1;
if (c38) goto L_00122dc4; }
v1 = *(u8 *)PS2_PTR(v0 + 187);
{ int c41 = (v1 != 0);
if (c41) { t2 = 1; goto L_00122dc4; } }
L_00122dc4:;
v0 = t2;
return v0;
L_00122dcc:;
t2 = 0;
v0 = t0 + v0;
a1 = *(s32 *)PS2_PTR(v0 + 52);
a0 = 1;
a2 = a1 << 1;
v0 = a3 + a2;
v1 = *(u8 *)PS2_PTR(v0 + 0);
{ int c52 = (v1 != a0);
t1 = 0;
if (c52) goto L_00122e00; }
v1 = v0;
v0 = *(u8 *)PS2_PTR(v1 + 1);
v0 = (u32)v0 < (u32)1;
t1 = v0;
L_00122e00:;
v0 = t1 & 0xff;
{ int c59 = (v0 == 0);
v0 = t0 + a1;
if (c59) goto L_00122e18; }
v1 = *(u8 *)PS2_PTR(v0 + 187);
{ int c62 = (v1 == 0);
if (c62) { t2 = 1; goto L_00122e18; } }
L_00122e18:;
v0 = t2;
return v0;
L_00122e20:;
return v0;
return 0;
}
void func_00127578(s32 a0, s32 a1) {
s32 v0 = 0;
s32 v1 = 0;
s32 s0 = 0;
s32 s1 = 0;
s32 s2 = 0;
s32 s3 = 0;
s32 s4 = 0;
s32 s5 = 0;
s32 s6 = 0;
(void)v0;
(void)v1;
(void)s0;
(void)s1;
(void)s2;
(void)s3;
(void)s4;
(void)s5;
(void)s6;
(void)a0;
(void)a1;
s0 = a0;
{ int c10 = (a1 == 0);
*(s8 *)PS2_PTR(s0 + 27332) = a1;
if (c10) goto L_00127634; }
s4 = s0 + 16880;
s5 = s0 + 17392;
s6 = s0 + 19648;
s2 = s0 + 20160;
s1 = s0 + 20576;
s3 = 5;
L_001275c0:;
v0 = *(s32 *)PS2_PTR(s1 + 0);
s3 = s3 + -1;
s1 = s1 + 512;
a0 = *(s16 *)PS2_PTR(v0 + 416);
v1 = *(s32 *)PS2_PTR(v0 + 420);
a0 = s2 + a0;
v0 = PS2_CALLFN(s32, (s32), v1)(a0);
{ int c25 = (s3 >= 0);
s2 = s2 + 512;
if (c25) goto L_001275c0; }
s1 = s0 + 23648;
s2 = 7;
s0 = s0 + 23232;
L_001275f0:;
v0 = *(s32 *)PS2_PTR(s1 + 0);
s2 = s2 + -1;
s1 = s1 + 512;
a0 = *(s16 *)PS2_PTR(v0 + 416);
v1 = *(s32 *)PS2_PTR(v0 + 420);
a0 = s0 + a0;
v0 = PS2_CALLFN(s32, (s32), v1)(a0);
{ int c37 = (s2 >= 0);
s0 = s0 + 512;
if (c37) goto L_001275f0; }
a0 = s4;
v0 = av1_fn_00340e98(a0);
a0 = s5;
v0 = av1_fn_00340e98(a0);
a0 = s6;
v0 = av1_fn_00340e98(a0);
{ int c45 = (0 == 0);
if (c45) goto L_001276c0; }
L_00127634:;
s4 = s0 + 16880;
s5 = s0 + 17392;
s6 = s0 + 19648;
s2 = s0 + 20160;
s1 = s0 + 20576;
s3 = 5;
L_00127650:;
v0 = *(s32 *)PS2_PTR(s1 + 0);
s3 = s3 + -1;
s1 = s1 + 512;
a0 = *(s16 *)PS2_PTR(v0 + 432);
v1 = *(s32 *)PS2_PTR(v0 + 436);
a0 = s2 + a0;
v0 = PS2_CALLFN(s32, (s32), v1)(a0);
{ int c61 = (s3 >= 0);
s2 = s2 + 512;
if (c61) goto L_00127650; }
s1 = s0 + 23648;
s2 = 7;
s0 = s0 + 23232;
L_00127680:;
v0 = *(s32 *)PS2_PTR(s1 + 0);
s2 = s2 + -1;
s1 = s1 + 512;
a0 = *(s16 *)PS2_PTR(v0 + 432);
v1 = *(s32 *)PS2_PTR(v0 + 436);
a0 = s0 + a0;
v0 = PS2_CALLFN(s32, (s32), v1)(a0);
{ int c73 = (s2 >= 0);
s0 = s0 + 512;
if (c73) goto L_00127680; }
a0 = s4;
v0 = av1_fn_00340f10(a0);
a0 = s5;
v0 = av1_fn_00340f10(a0);
a0 = s6;
v0 = av1_fn_00340f10(a0);
L_001276c0:;
return;
}
s32 func_00143170(s32 a0) {
s32 v0 = 0;
s32 v1 = 0;
s32 s0 = 0;
(void)v0;
(void)v1;
(void)s0;
(void)a0;
s0 = a0;
v0 = av1_fn_00140518();
a0 = s0;
v0 = av1_fn_00141678(a0);
{ int c7 = (v0 != 0);
if (c7) goto L_001431d0; }
a0 = s0;
v0 = av1_fn_00141878(a0);
{ int c11 = (v0 != 0);
if (c11) goto L_001431d0; }
v1 = *(s32 *)PS2_PTR(s0 + 32);
v0 = *(s32 *)PS2_PTR(v1 + 44);
{ int c15 = (v0 == 0);
if (c15) goto L_001431d0; }
v0 = *(s32 *)PS2_PTR(v1 + 36);
v1 = *(s32 *)PS2_PTR(s0 + 24);
*(s32 *)PS2_PTR(s0 + 12) = 0;
v1 = v1 + v0;
v0 = v1;
{ int c22 = (0 == 0);
*(s32 *)PS2_PTR(s0 + 36) = v1;
if (c22) goto L_001431dc; }
L_001431d0:;
a0 = s0;
v0 = av1_fn_00140518(a0);
v0 = 0;
L_001431dc:;
return v0;
return 0;
}
s32 func_00146FE0(s32 a0) {
s32 v0 = 0;
s32 v1 = 0;
s32 a1 = 0;
s32 a2 = 0;
s32 a3 = 0;
s32 t0 = 0;
s32 t1 = 0;
s32 t2 = 0;
s32 t3 = 0;
s32 t4 = 0;
s32 s0 = 0;
ps2_u128 stk_[3]; u8 *stk = (u8 *)stk_;
(void)v0;
(void)v1;
(void)a1;
(void)a2;
(void)a3;
(void)t0;
(void)t1;
(void)t2;
(void)t3;
(void)t4;
(void)s0;
(void)a0;
a1 = (s32)0x430000U;
a1 = a1 + -14192;
s0 = a0;
v0 = av1_fn_0014ee50(a0, a1);
v1 = (s32)0x400000U;
v0 = (s32)0x400000U;
v1 = v1 + 3624;
v0 = v0 + 3816;
*(s32 *)PS2_PTR(s0 + 496) = v1;
a0 = s0;
*(s32 *)PS2_PTR(s0 + 48) = v0;
a1 = 0;
*(s8 *)PS2_PTR(s0 + 1104) = 0;
a2 = 0;
*(s32 *)PS2_PTR(s0 + 1248) = 0;
a3 = 0;
t4 = *(s32 *)PS2_PTR(s0 + 16);
t0 = 0;
t3 = (s32)0x430000U;
t3 = *(s32 *)PS2_PTR(t3 + -14672);
t1 = 0;
v1 = (s32)0x430000U;
v1 = *(s32 *)PS2_PTR(v1 + -14624);
t2 = 0;
v0 = (s32)0x430000U;
v0 = *(s32 *)PS2_PTR(v0 + -14680);
v1 = v1 | t3;
*(s32 *)PS2_PTR(s0 + 1088) = 0;
v0 = v1 | v0;
*(s32 *)PS2_PTR(s0 + 1184) = 0;
t4 = t4 | v0;
*(s32 *)PS2_PTR(PS2_ADDR(stk + 16)) = v1;
*(s32 *)PS2_PTR(s0 + 16) = t4;
*(s32 *)PS2_PTR(PS2_ADDR(stk + 32)) = v0;
*(s32 *)PS2_PTR(PS2_ADDR(stk + 0)) = v0;
v0 = av1_fn_001472d0(a0, a1, a2, a3);
v0 = s0;
return v0;
return 0;
}
void func_001610C0(s32 a0, s32 a1, s32 a2) {
s32 v0 = 0;
s32 a3 = 0;
s32 t0 = 0;
s32 s0 = 0;
s32 s1 = 0;
s32 s2 = 0;
s32 s3 = 0;
s32 s4 = 0;
f32 f0 = 0.0f;
ps2_u128 stk_[1]; u8 *stk = (u8 *)stk_;
(void)v0;
(void)a3;
(void)t0;
(void)s0;
(void)s1;
(void)s2;
(void)s3;
(void)s4;
(void)f0;
(void)a0;
(void)a1;
(void)a2;
s1 = a1;
s2 = a0;
s3 = 0;
v0 = av1_fn_002be098();
s0 = v0;
v0 = (s32)0x20000U;
v0 = v0 | 0x88;
{ int c14 = (s0 == v0);
s4 = 0;
if (c14) goto L_0016169c; }
v0 = v0 < s0;
{ int c17 = (v0 != 0);
v0 = (s32)0x80000U;
if (c17) goto L_00161370; }
v0 = (s32)0x20000U;
v0 = v0 | 0x39;
v0 = v0 < s0;
{ int c22 = (v0 != 0);
v0 = (s32)0x20000U;
if (c22) goto L_00161230; }
v0 = v0 | 0x38;
v0 = s0 < v0;
{ int c26 = (v0 == 0);
v0 = (s32)0x20000U;
if (c26) goto L_0016160c; }
v0 = v0 | 0xb;
{ int c29 = (s0 == v0);
v0 = v0 < s0;
if (c29) goto L_001615f0; }
{ int c31 = (v0 != 0);
v0 = (s32)0x20000U;
if (c31) goto L_001611b4; }
v0 = (s32)0x10000U;
v0 = v0 | 0x94;
{ int c35 = (s0 == v0);
v0 = v0 < s0;
if (c35) goto L_001616cc; }
{ int c37 = (v0 != 0);
v0 = (s32)0x10000U;
if (c37) goto L_00161184; }
v0 = v0 | 0x2d;
{ int c40 = (s0 == v0);
v0 = v0 < s0;
if (c40) goto L_001616cc; }
{ int c42 = (v0 == 0);
v0 = (s32)0x10000U;
if (c42) goto L_001616cc; }
v0 = v0 | 0x49;
{ int c45 = (s0 == v0);
a1 = s1;
if (c45) goto L_00161638; }
{ int c47 = (0 == 0);
a3 = *(s32 *)PS2_PTR(s2 + 200);
if (c47) goto L_001616d0; }
L_00161184:;
v0 = v0 | 0xd3;
{ int c50 = (s0 == v0);
v0 = v0 < s0;
if (c50) goto L_001616cc; }
{ int c52 = (v0 == 0);
v0 = (s32)0x20000U;
if (c52) goto L_001616cc; }
v0 = v0 | 0x9;
v0 = v0 < s0;
{ int c56 = (v0 != 0);
if (c56) { a3 = *(s32 *)PS2_PTR(s2 + 200); goto L_001616d0; } }
v0 = (s32)0x20000U;
{ int c59 = (0 == 0);
v0 = v0 | 0x8;
if (c59) goto L_001613ec; }
L_001611b4:;
v0 = v0 | 0x26;
{ int c62 = (s0 == v0);
v0 = v0 < s0;
if (c62) goto L_001616bc; }
{ int c64 = (v0 != 0);
v0 = (s32)0x20000U;
if (c64) goto L_001611f8; }
v0 = v0 | 0x11;
{ int c67 = (s0 == v0);
v0 = v0 < s0;
if (c67) goto L_0016160c; }
{ int c69 = (v0 != 0);
v0 = (s32)0x20000U;
if (c69) goto L_001611e4; }
{ int c71 = (0 == 0);
v0 = v0 | 0xe;
if (c71) goto L_001612ac; }
L_001611e4:;
v0 = v0 | 0x1d;
{ int c74 = (s0 == v0);
if (c74) { a0 = s2; goto L_00161660; } }
{ int c76 = (0 == 0);
a3 = *(s32 *)PS2_PTR(s2 + 200);
if (c76) goto L_001616d0; }
L_001611f8:;
v0 = v0 | 0x36;
v0 = v0 < s0;
{ int c80 = (v0 != 0);
a0 = s2;
if (c80) goto L_001616b0; }
v0 = (s32)0x20000U;
v0 = v0 | 0x35;
v0 = s0 < v0;
{ int c85 = (v0 == 0);
v0 = (s32)0x20000U;
if (c85) goto L_001616cc; }
v0 = v0 | 0x32;
{ int c88 = (s0 == v0);
a1 = s1;
if (c88) goto L_001616c0; }
{ int c90 = (0 == 0);
a3 = *(s32 *)PS2_PTR(s2 + 200);
if (c90) goto L_001616d0; }
L_00161230:;
v0 = v0 | 0x5c;
v0 = v0 < s0;
{ int c94 = (v0 != 0);
v0 = (s32)0x20000U;
if (c94) goto L_001612c0; }
v0 = v0 | 0x5a;
v0 = s0 < v0;
{ int c98 = (v0 == 0);
v0 = (s32)0x20000U;
if (c98) goto L_001616bc; }
v0 = v0 | 0x50;
v0 = v0 < s0;
{ int c102 = (v0 != 0);
v0 = (s32)0x20000U;
if (c102) goto L_00161284; }
v0 = v0 | 0x4e;
v0 = s0 < v0;
{ int c106 = (v0 == 0);
v0 = (s32)0x20000U;
if (c106) goto L_001616bc; }
v0 = v0 | 0x42;
{ int c109 = (s0 == v0);
v0 = v0 < s0;
if (c109) goto L_001616bc; }
{ int c111 = (0 == 0);
a3 = *(s32 *)PS2_PTR(s2 + 200);
if (c111) goto L_001616d0; }
L_00161284:;
v0 = v0 | 0x52;
v0 = s0 < v0;
{ int c115 = (v0 != 0);
if (c115) { a3 = *(s32 *)PS2_PTR(s2 + 200); goto L_001616d0; } }
v0 = (s32)0x20000U;
v0 = v0 | 0x53;
v0 = v0 < s0;
{ int c120 = (v0 == 0);
v0 = (s32)0x20000U;
if (c120) goto L_001616cc; }
v0 = v0 | 0x55;
L_001612ac:;
v0 = v0 < s0;
{ int c124 = (v0 != 0);
if (c124) { a3 = *(s32 *)PS2_PTR(s2 + 200); goto L_001616d0; } }
{ int c126 = (0 == 0);
a1 = s1;
if (c126) goto L_001616c0; }
L_001612c0:;
v0 = v0 | 0x6f;
v0 = v0 < s0;
{ int c130 = (v0 != 0);
v0 = (s32)0x20000U;
if (c130) goto L_0016131c; }
v0 = v0 | 0x6e;
v0 = s0 < v0;
{ int c134 = (v0 == 0);
v0 = (s32)0x20000U;
if (c134) goto L_001616bc; }
v0 = v0 | 0x61;
{ int c137 = (s0 == v0);
v0 = v0 < s0;
if (c137) goto L_00161634; }
{ int c139 = (v0 != 0);
v0 = (s32)0x20000U;
if (c139) goto L_00161308; }
v0 = v0 | 0x5e;
{ int c142 = (s0 == v0);
a1 = s1;
if (c142) goto L_00161638; }
{ int c144 = (0 == 0);
a3 = *(s32 *)PS2_PTR(s2 + 200);
if (c144) goto L_001616d0; }
L_00161308:;
v0 = v0 | 0x6c;
{ int c147 = (s0 == v0);
if (c147) { s4 = *(s32 *)PS2_PTR(s2 + 200); goto L_001616cc; } }
{ int c149 = (0 == 0);
a3 = *(s32 *)PS2_PTR(s2 + 200);
if (c149) goto L_001616d0; }
L_0016131c:;
v0 = v0 | 0x82;
{ int c152 = (s0 == v0);
v0 = v0 < s0;
if (c152) goto L_001616bc; }
{ int c154 = (v0 != 0);
v0 = (s32)0x20000U;
if (c154) goto L_00161344; }
v0 = v0 | 0x81;
{ int c157 = (s0 == v0);
if (c157) { s4 = *(s32 *)PS2_PTR(s2 + 200); goto L_001616cc; } }
{ int c159 = (0 == 0);
a3 = *(s32 *)PS2_PTR(s2 + 200);
if (c159) goto L_001616d0; }
L_00161344:;
v0 = v0 | 0x86;
v0 = v0 < s0;
{ int c163 = (v0 != 0);
if (c163) { a3 = *(s32 *)PS2_PTR(s2 + 200); goto L_001616d0; } }
v0 = (s32)0x20000U;
v0 = v0 | 0x85;
v0 = s0 < v0;
{ int c168 = (v0 != 0);
if (c168) { a3 = *(s32 *)PS2_PTR(s2 + 200); goto L_001616d0; } }
{ int c170 = (0 == 0);
a0 = s2;
if (c170) goto L_00161678; }
L_00161370:;
v0 = v0 | 0x34;
{ int c173 = (s0 == v0);
v0 = v0 < s0;
if (c173) goto L_00161634; }
{ int c175 = (v0 != 0);
v0 = (s32)0x80000U;
if (c175) goto L_001614e0; }
v0 = (s32)0x20000U;
v0 = v0 | 0xe1;
{ int c179 = (s0 == v0);
v0 = v0 < s0;
if (c179) goto L_0016169c; }
{ int c181 = (v0 != 0);
v0 = (s32)0x20000U;
if (c181) goto L_0016143c; }
v0 = v0 | 0xa6;
v0 = v0 < s0;
{ int c185 = (v0 != 0);
v0 = (s32)0x20000U;
if (c185) goto L_00161400; }
v0 = v0 | 0xa3;
v0 = s0 < v0;
{ int c189 = (v0 == 0);
v0 = (s32)0x20000U;
if (c189) goto L_00161634; }
v0 = v0 | 0x98;
{ int c192 = (s0 == v0);
v0 = s0 < v0;
if (c192) goto L_0016169c; }
{ int c194 = (v0 != 0);
if (c194) { a3 = *(s32 *)PS2_PTR(s2 + 200); goto L_001616d0; } }
v0 = (s32)0x20000U;
v0 = v0 | 0x9d;
v0 = v0 < s0;
{ int c199 = (v0 != 0);
if (c199) { a3 = *(s32 *)PS2_PTR(s2 + 200); goto L_001616d0; } }
v0 = (s32)0x20000U;
v0 = v0 | 0x9a;
L_001613ec:;
v0 = s0 < v0;
{ int c204 = (v0 != 0);
if (c204) { a3 = *(s32 *)PS2_PTR(s2 + 200); goto L_001616d0; } }
{ int c206 = (0 == 0);
a1 = s1;
if (c206) goto L_001616c0; }
L_00161400:;
v0 = v0 | 0xb8;
{ int c209 = (s0 == v0);
v0 = v0 < s0;
if (c209) goto L_001616cc; }
{ int c211 = (v0 != 0);
v0 = (s32)0x20000U;
if (c211) goto L_00161428; }
v0 = v0 | 0xb0;
{ int c214 = (s0 == v0);
a1 = s1;
if (c214) goto L_001616c0; }
{ int c216 = (0 == 0);
a3 = *(s32 *)PS2_PTR(s2 + 200);
if (c216) goto L_001616d0; }
L_00161428:;
v0 = v0 | 0xbe;
{ int c219 = (s0 == v0);
a1 = s1;
if (c219) goto L_001616c0; }
{ int c221 = (0 == 0);
a3 = *(s32 *)PS2_PTR(s2 + 200);
if (c221) goto L_001616d0; }
L_0016143c:;
v0 = v0 | 0xef;
{ int c224 = (s0 == v0);
v0 = v0 < s0;
if (c224) goto L_0016169c; }
{ int c226 = (v0 != 0);
v0 = (s32)0x30000U;
if (c226) goto L_00161488; }
v0 = (s32)0x20000U;
v0 = v0 | 0xe6;
{ int c230 = (s0 == v0);
v0 = v0 < s0;
if (c230) goto L_001616cc; }
{ int c232 = (v0 != 0);
v0 = (s32)0x20000U;
if (c232) goto L_0016147c; }
v0 = v0 | 0xe4;
{ int c235 = (s0 == v0);
a1 = s1;
if (c235) goto L_001616a0; }
{ int c237 = (0 == 0);
a3 = *(s32 *)PS2_PTR(s2 + 200);
if (c237) goto L_001616d0; }
L_0016147c:;
v0 = v0 | 0xed;
{ int c240 = (0 == 0);
v0 = v0 < s0;
if (c240) goto L_001616cc; }
L_00161488:;
v0 = v0 | 0x95;
{ int c243 = (s0 == v0);
v0 = v0 < s0;
if (c243) goto L_001616bc; }
{ int c245 = (v0 != 0);
v0 = (s32)0x30000U;
if (c245) goto L_001614c0; }
v0 = (s32)0x20000U;
v0 = v0 | 0xf7;
{ int c249 = (s0 == v0);
v0 = (s32)0x30000U;
if (c249) goto L_001616cc; }
v0 = v0 | 0x75;
{ int c252 = (s0 == v0);
a1 = s1;
if (c252) goto L_001616c0; }
{ int c254 = (0 == 0);
a3 = *(s32 *)PS2_PTR(s2 + 200);
if (c254) goto L_001616d0; }
L_001614c0:;
v0 = v0 | 0xbf;
{ int c257 = (s0 == v0);
v0 = (s32)0x30000U;
if (c257) goto L_001616bc; }
v0 = v0 | 0xc1;
{ int c260 = (s0 == v0);
if (c260) { a0 = s2; goto L_001616b0; } }
{ int c262 = (0 == 0);
a3 = *(s32 *)PS2_PTR(s2 + 200);
if (c262) goto L_001616d0; }
L_001614e0:;
v0 = v0 | 0xe3;
v0 = v0 < s0;
{ int c266 = (v0 != 0);
v0 = (s32)0xa0000U;
if (c266) goto L_00161590; }
v0 = (s32)0x80000U;
v0 = v0 | 0xe2;
v0 = s0 < v0;
{ int c271 = (v0 == 0);
v0 = (s32)0x80000U;
if (c271) goto L_001616cc; }
v0 = v0 | 0x89;
{ int c274 = (s0 == v0);
v0 = v0 < s0;
if (c274) goto L_001616cc; }
{ int c276 = (v0 != 0);
v0 = (s32)0x80000U;
if (c276) goto L_0016156c; }
v0 = v0 | 0x4b;
{ int c279 = (s0 == v0);
v0 = v0 < s0;
if (c279) goto L_00161634; }
{ int c281 = (v0 != 0);
v0 = (s32)0x80000U;
if (c281) goto L_00161540; }
v0 = v0 | 0x48;
{ int c284 = (s0 == v0);
a1 = s1;
if (c284) goto L_00161638; }
{ int c286 = (0 == 0);
a3 = *(s32 *)PS2_PTR(s2 + 200);
if (c286) goto L_001616d0; }
L_00161540:;
v0 = v0 | 0x7c;
v0 = v0 < s0;
{ int c290 = (v0 != 0);
if (c290) { a3 = *(s32 *)PS2_PTR(s2 + 200); goto L_001616d0; } }
v0 = (s32)0x80000U;
v0 = v0 | 0x7b;
v0 = s0 < v0;
{ int c295 = (v0 != 0);
if (c295) { a3 = *(s32 *)PS2_PTR(s2 + 200); goto L_001616d0; } }
{ int c297 = (0 == 0);
a1 = s1;
if (c297) goto L_00161638; }
L_0016156c:;
v0 = v0 | 0xd7;
v0 = v0 < s0;
{ int c301 = (v0 == 0);
v0 = (s32)0x80000U;
if (c301) goto L_001616cc; }
v0 = v0 | 0xdc;
{ int c304 = (s0 == v0);
a1 = s1;
if (c304) goto L_0016164c; }
{ int c306 = (0 == 0);
a3 = *(s32 *)PS2_PTR(s2 + 200);
if (c306) goto L_001616d0; }
L_00161590:;
v0 = v0 | 0x8c;
{ int c309 = (s0 == v0);
v0 = v0 < s0;
if (c309) goto L_001616cc; }
{ int c311 = (v0 != 0);
v0 = (s32)0xa0000U;
if (c311) goto L_001615bc; }
v0 = (s32)0x80000U;
v0 = v0 | 0xe7;
{ int c315 = (s0 != v0);
if (c315) { v0 = v0 < s0; goto L_001616cc; } }
{ int c317 = (0 == 0);
a3 = *(s32 *)PS2_PTR(s2 + 200);
if (c317) goto L_001616d0; }
L_001615bc:;
v0 = v0 | 0xc9;
{ int c320 = (s0 == v0);
v0 = v0 < s0;
if (c320) goto L_001616cc; }
{ int c322 = (v0 != 0);
v0 = (s32)0xa0000U;
if (c322) goto L_001615e4; }
v0 = v0 | 0xb1;
{ int c325 = (s0 == v0);
a1 = s1;
if (c325) goto L_00161638; }
{ int c327 = (0 == 0);
a3 = *(s32 *)PS2_PTR(s2 + 200);
if (c327) goto L_001616d0; }
L_001615e4:;
v0 = v0 | 0xe9;
{ int c330 = (0 == 0);
v0 = v0 < s0;
if (c330) goto L_001616cc; }
L_001615f0:;
a0 = s2;
a1 = s1;
v0 = av1_fn_002be0f8(a0, a1, a2, a3);
*(f32 *)PS2_PTR(PS2_ADDR(stk + 0)) = f0;
a1 = s1;
{ int c337 = (0 == 0);
s3 = PS2_ADDR(stk);
if (c337) goto L_001616c0; }
L_0016160c:;
a0 = s2;
a1 = s1;
v0 = av1_fn_002be098(a0, a1);
s4 = v0;
a1 = s1;
a0 = s2;
v0 = av1_fn_002be098(a0, a1);
*(s32 *)PS2_PTR(PS2_ADDR(stk + 4)) = v0;
{ int c347 = (0 == 0);
s3 = PS2_ADDR(stk + 4);
if (c347) goto L_001616cc; }
L_00161634:;
a1 = s1;
L_00161638:;
a0 = s2;
v0 = av1_fn_002be098(a0, a1);
s3 = PS2_ADDR(stk + 4);
{ int c353 = (0 == 0);
*(s32 *)PS2_PTR(PS2_ADDR(stk + 4)) = v0;
if (c353) goto L_001616cc; }
L_0016164c:;
a0 = s2;
v0 = av1_fn_002be0f8(a0);
*(f32 *)PS2_PTR(PS2_ADDR(stk + 0)) = f0;
{ int c358 = (0 == 0);
s3 = PS2_ADDR(stk);
if (c358) goto L_001616cc; }
L_00161660:;
a1 = s1;
v0 = av1_fn_002be098(a0, a1);
{ int c362 = (v0 == 0);
*(s32 *)PS2_PTR(PS2_ADDR(stk + 4)) = v0;
if (c362) goto L_001616bc; }
{ int c364 = (0 == 0);
s3 = *(s32 *)PS2_PTR(s2 + 200);
if (c364) goto L_001616bc; }
L_00161678:;
a1 = s1;
v0 = av1_fn_002be0f8(a0, a1);
*(f32 *)PS2_PTR(PS2_ADDR(stk + 0)) = f0;
a1 = s1;
a0 = s2;
v0 = av1_fn_002be098(a0, a1);
s4 = v0;
{ int c373 = (0 == 0);
s3 = PS2_ADDR(stk);
if (c373) goto L_001616cc; }
L_0016169c:;
a1 = s1;
L_001616a0:;
a0 = s2;
v0 = av1_fn_002be098(a0, a1);
{ int c378 = (0 == 0);
s3 = v0;
if (c378) goto L_001616cc; }
L_001616b0:;
a1 = s1;
v0 = av1_fn_002be098(a0, a1);
s3 = v0;
L_001616bc:;
a1 = s1;
L_001616c0:;
a0 = s2;
v0 = av1_fn_002be098(a0, a1);
s4 = v0;
L_001616cc:;
a3 = *(s32 *)PS2_PTR(s2 + 200);
L_001616d0:;
a0 = (s32)0x440000U;
a1 = s0;
a2 = s3;
t0 = s4;
a0 = a0 + 17064;
v0 = av1_fn_002c3a80(a0, a1, a2, a3);
return;
}
s32 func_001E3D48(s32 a0) {
s32 at = 0;
s32 v0 = 0;
s32 v1 = 0;
s32 a1 = 0;
s32 a2 = 0;
s32 a3 = 0;
s32 t0 = 0;
s32 t1 = 0;
s32 t2 = 0;
s32 t3 = 0;
s32 s0 = 0;
f32 f0 = 0.0f;
f32 f12 = 0.0f;
f32 f13 = 0.0f;
f32 f14 = 0.0f;
f32 f15 = 0.0f;
ps2_u128 stk_[1]; u8 *stk = (u8 *)stk_;
(void)at;
(void)v0;
(void)v1;
(void)a1;
(void)a2;
(void)a3;
(void)t0;
(void)t1;
(void)t2;
(void)t3;
(void)s0;
(void)f0;
(void)f12;
(void)f13;
(void)f14;
(void)f15;
(void)a0;
s0 = a0;
v0 = *(s32 *)PS2_PTR(s0 + 156);
v1 = *(u8 *)PS2_PTR(v0 + 4076);
{ int c6 = (v1 != 0);
v0 = 0;
if (c6) goto L_001e3e08; }
v0 = *(u8 *)PS2_PTR(s0 + 485);
{ int c9 = (v0 != 0);
if (c9) { v0 = 0; goto L_001e3e08; } }
a0 = *(s32 *)PS2_PTR(s0 + 0);
a1 = 768;
a2 = 1;
a3 = 0;
t0 = 0;
t1 = 1;
v0 = av1_fn_001c19a0(a0, a1, a2, a3);
*(s32 *)PS2_PTR(s0 + 448) = 0;
v1 = 1;
at = (s32)0x3f800000U;
f13 = 1.0f;
v0 = -1;
a1 = *(s32 *)PS2_PTR(s0 + 0);
a0 = (s32)0x400000U;
f12 = *(f32 *)PS2_PTR(s0 + 448);
a0 = a0 + -14896;
*(s8 *)PS2_PTR(s0 + 485) = v1;
t2 = 0;
*(s8 *)PS2_PTR(s0 + 482) = v1;
t3 = -1;
*(s32 *)PS2_PTR(s0 + 440) = 0;
f14 = f13;
*(s32 *)PS2_PTR(s0 + 452) = v0;
f15 = f13;
a1 = a1 + 64;
a2 = 0;
a3 = 0;
*(s32 *)PS2_PTR(PS2_ADDR(stk + 0)) = 0;
t0 = 0;
t1 = 0;
v0 = av1_fn_002a2f48(a0, a1, a2, a3, f12, f13, f14, f15);
a1 = *(s32 *)PS2_PTR(s0 + 0);
a0 = (s32)0x420000U;
a0 = a0 + 10712;
a2 = 0;
v0 = av1_fn_002881e0(a0, a1, a2);
v0 = 1;
L_001e3e08:;
return v0;
return 0;
}
void func_002058E8(s32 a0) {
s32 at = 0;
s32 v0 = 0;
s32 v1 = 0;
s32 a1 = 0;
s32 a2 = 0;
s32 a3 = 0;
s32 t0 = 0;
s32 t1 = 0;
s32 s0 = 0;
s32 s1 = 0;
ps2_u128 q2 = PS2_U128_ZERO;
f32 f0 = 0.0f;
f32 f1 = 0.0f;
int fcc = 0;
(void)at;
(void)v0;
(void)v1;
(void)a1;
(void)a2;
(void)a3;
(void)t0;
(void)t1;
(void)s0;
(void)s1;
(void)q2;
(void)f0;
(void)f1;
(void)a0;
s0 = a0;
v0 = *(u8 *)PS2_PTR(s0 + 453);
{ int c6 = (v0 != 0);
if (c6) {  goto L_002059dc; } }
f1 = *(f32 *)PS2_PTR(s0 + 324);
at = (s32)0x3e990000U;
at = at | 0x999a;
f0 = 0.300000012f;
fcc = f1 < f0;
{ int c15 = (!fcc);
if (c15) { v0 = *(s32 *)PS2_PTR(s0 + 0); goto L_00205944; } }
v0 = av1_fn_00206008();
a0 = *(s32 *)PS2_PTR(s0 + 156);
v0 = av1_fn_001e5fb0(a0);
{ int c21 = (0 == 0);
v0 = *(s32 *)PS2_PTR(s0 + 456);
if (c21) goto L_0020599c; }
L_00205944:;
a1 = 1026;
f0 = *(f32 *)PS2_PTR(s0 + 448);
a2 = 1;
a3 = 1;
t0 = 0;
*(f32 *)PS2_PTR(v0 + 16544) = f0;
t1 = 1;
v1 = *(u8 *)PS2_PTR(s0 + 404);
v0 = *(s32 *)PS2_PTR(s0 + 0);
*(s8 *)PS2_PTR(v0 + 16551) = v1;
a0 = *(s32 *)PS2_PTR(s0 + 0);
q2 = *(ps2_u128 *)PS2_PTR(s0 + 432);
*(ps2_u128 *)PS2_PTR(a0 + 16528) = q2;
v1 = *(s32 *)PS2_PTR(s0 + 0);
q2 = *(ps2_u128 *)PS2_PTR(s0 + 416);
*(ps2_u128 *)PS2_PTR(v1 + 16560) = q2;
a0 = *(s32 *)PS2_PTR(s0 + 0);
v0 = av1_fn_001c19a0(a0, a1, a2, a3);
v1 = 1;
*(s8 *)PS2_PTR(s0 + 454) = v1;
*(s8 *)PS2_PTR(s0 + 453) = v1;
v0 = *(s32 *)PS2_PTR(s0 + 456);
L_0020599c:;
{ int c45 = (v0 == 0);
s1 = 0;
if (c45) goto L_002059d8; }
s0 = s0 + 456;
a0 = *(s32 *)PS2_PTR(s0 + 0);
L_002059b0:;
a1 = 0;
s1 = s1 + 1;
v0 = av1_fn_002a7360(a0, a1);
*(s32 *)PS2_PTR(s0 + 0) = 0;
v0 = s1 < 20;
{ int c55 = (v0 == 0);
s0 = s0 + 4;
if (c55) goto L_002059d8; }
v0 = *(s32 *)PS2_PTR(s0 + 0);
{ int c58 = (v0 != 0);
if (c58) { a0 = *(s32 *)PS2_PTR(s0 + 0); goto L_002059b0; } }
L_002059d8:;
L_002059dc:;
return;
}
s32 func_00252560(s32 a0) {
s32 at = 0;
s32 v0 = 0;
s32 a1 = 0;
s32 a2 = 0;
s32 s0 = 0;
f32 f0 = 0.0f;
f32 f1 = 0.0f;
f32 f2 = 0.0f;
int fcc = 0;
(void)at;
(void)v0;
(void)a1;
(void)a2;
(void)s0;
(void)f0;
(void)f1;
(void)f2;
(void)a0;
s0 = a0;
a0 = s0 + 160;
v0 = av1_fn_0025d6f0(a0);
a0 = s0 + 1152;
v0 = av1_fn_0025d6f0(a0);
a0 = s0;
a1 = 0;
a2 = 2160;
v0 = av1_fn_00380e38(a0, a1, a2);
at = (s32)0x3faa0000U;
at = at | 0xaaab;
f1 = 1.33333337f;
f0 = *(f32 *)PS2_PTR(s0 + 12);
fcc = f0 == f1;
{ int c18 = (fcc);
v0 = 1;
if (c18) goto L_002525bc; }
*(f32 *)PS2_PTR(s0 + 12) = f1;
*(s8 *)PS2_PTR(s0 + 112) = v0;
*(s8 *)PS2_PTR(s0 + 144) = v0;
L_002525bc:;
at = (s32)0x42820000U;
f1 = 65.0f;
f0 = *(f32 *)PS2_PTR(s0 + 8);
fcc = f0 == f1;
{ int c28 = (fcc);
v0 = 1;
if (c28) goto L_002525e4; }
*(f32 *)PS2_PTR(s0 + 8) = f1;
*(s8 *)PS2_PTR(s0 + 112) = v0;
*(s8 *)PS2_PTR(s0 + 144) = v0;
L_002525e4:;
at = (s32)0x3f800000U;
f1 = 1.0f;
f0 = *(f32 *)PS2_PTR(s0 + 0);
fcc = f0 == f1;
{ int c38 = (fcc);
v0 = 1;
if (c38) goto L_0025260c; }
*(f32 *)PS2_PTR(s0 + 0) = f1;
*(s8 *)PS2_PTR(s0 + 112) = v0;
*(s8 *)PS2_PTR(s0 + 144) = v0;
L_0025260c:;
at = (s32)0x42c80000U;
f1 = 100.0f;
f0 = *(f32 *)PS2_PTR(s0 + 4);
fcc = f0 == f1;
{ int c48 = (fcc);
v0 = 1;
if (c48) goto L_00252634; }
*(f32 *)PS2_PTR(s0 + 4) = f1;
*(s8 *)PS2_PTR(s0 + 112) = v0;
*(s8 *)PS2_PTR(s0 + 144) = v0;
L_00252634:;
at = (s32)0x42200000U;
f2 = 40.0f;
f0 = *(f32 *)PS2_PTR(s0 + 16);
fcc = f0 == f2;
{ int c58 = (fcc);
if (c58) { f0 = *(f32 *)PS2_PTR(s0 + 20); goto L_00252660; } }
v0 = 1;
*(f32 *)PS2_PTR(s0 + 16) = f2;
*(s8 *)PS2_PTR(s0 + 144) = v0;
f0 = *(f32 *)PS2_PTR(s0 + 20);
L_00252660:;
fcc = f0 == f1;
{ int c66 = (fcc);
a0 = s0;
if (c66) goto L_0025267c; }
v0 = 1;
*(f32 *)PS2_PTR(s0 + 20) = f1;
*(s8 *)PS2_PTR(s0 + 144) = v0;
L_0025267c:;
a1 = 1;
v0 = av1_fn_002529e0(a0, a1);
v0 = s0;
return v0;
return 0;
}
void func_0026A8B0(s32 a0) {
s32 v0 = 0;
s32 v1 = 0;
s32 a1 = 0;
s32 a2 = 0;
s32 s0 = 0;
s32 s1 = 0;
s32 s2 = 0;
(void)v0;
(void)v1;
(void)a1;
(void)a2;
(void)s0;
(void)s1;
(void)s2;
(void)a0;
s1 = a0;
s0 = *(s32 *)PS2_PTR(s1 + 20);
{ int c7 = (s0 == 0);
if (c7) { v0 = *(s32 *)PS2_PTR(s1 + 4); goto L_0026a950; } }
s2 = s1 + 20;
a0 = s0;
L_0026a8e0:;
v0 = *(s32 *)PS2_PTR(s1 + 20);
{ int c13 = (v0 != a0);
s0 = *(s32 *)PS2_PTR(s0 + 88);
if (c13) goto L_0026a8f8; }
v0 = *(s32 *)PS2_PTR(a0 + 88);
{ int c16 = (0 == 0);
*(s32 *)PS2_PTR(s1 + 20) = v0;
if (c16) goto L_0026a904; }
L_0026a8f8:;
v1 = *(s32 *)PS2_PTR(a0 + 84);
v0 = *(s32 *)PS2_PTR(a0 + 88);
*(s32 *)PS2_PTR(v1 + 88) = v0;
L_0026a904:;
v0 = *(s32 *)PS2_PTR(s2 + 4);
{ int c22 = (v0 != a0);
if (c22) { v1 = *(s32 *)PS2_PTR(a0 + 88); goto L_0026a91c; } }
v0 = *(s32 *)PS2_PTR(a0 + 84);
{ int c25 = (0 == 0);
*(s32 *)PS2_PTR(s2 + 4) = v0;
if (c25) goto L_0026a924; }
L_0026a91c:;
v0 = *(s32 *)PS2_PTR(a0 + 84);
*(s32 *)PS2_PTR(v1 + 84) = v0;
L_0026a924:;
*(s32 *)PS2_PTR(a0 + 84) = 0;
*(s32 *)PS2_PTR(a0 + 88) = 0;
v0 = *(s32 *)PS2_PTR(s2 + 12);
v0 = v0 + -1;
{ int c33 = (a0 == 0);
*(s32 *)PS2_PTR(s2 + 12) = v0;
if (c33) goto L_0026a944; }
a1 = 3;
v0 = av1_fn_00269388(a0, a1);
L_0026a944:;
{ int c37 = (s0 != 0);
a0 = s0;
if (c37) goto L_0026a8e0; }
v0 = *(s32 *)PS2_PTR(s1 + 4);
L_0026a950:;
{ int c40 = (v0 <= 0);
s0 = 0;
if (c40) goto L_0026a984; }
s2 = (s32)0x440000U;
v0 = *(s32 *)PS2_PTR(s1 + 0);
L_0026a960:;
a1 = s0 << 3;
a0 = s2 + 17232;
s0 = s0 + 1;
a1 = v0 + a1;
v0 = av1_fn_002c4888(a0, a1);
v0 = *(s32 *)PS2_PTR(s1 + 4);
v0 = s0 < v0;
{ int c51 = (v0 != 0);
if (c51) { v0 = *(s32 *)PS2_PTR(s1 + 0); goto L_0026a960; } }
L_0026a984:;
v0 = *(u8 *)PS2_PTR(s1 + 16);
{ int c54 = (v0 == 0);
if (c54) { *(s32 *)PS2_PTR(s1 + 4) = 0; goto L_0026a9ac; } }
a0 = *(s32 *)PS2_PTR(s1 + 0);
{ int c57 = (a0 == 0);
a1 = 0;
if (c57) goto L_0026a9a8; }
a2 = *(s32 *)PS2_PTR(s1 + 8);
a2 = a2 << 3;
v0 = av1_fn_00380e38(a0, a1, a2);
L_0026a9a8:;
*(s32 *)PS2_PTR(s1 + 4) = 0;
L_0026a9ac:;
return;
}
s32 func_0028BE20(s32 a0, s32 a1) {
s32 v0 = 0;
s32 v1 = 0;
s32 a2 = 0;
s32 a3 = 0;
s32 t0 = 0;
s32 t1 = 0;
s32 t2 = 0;
s32 t3 = 0;
s32 t4 = 0;
(void)v0;
(void)v1;
(void)a2;
(void)a3;
(void)t0;
(void)t1;
(void)t2;
(void)t3;
(void)t4;
(void)a0;
(void)a1;
t1 = a0;
t2 = a1;
v0 = *(s8 *)PS2_PTR(t1 + 0);
{ int c3 = (v0 == 0);
a2 = *(u8 *)PS2_PTR(t1 + 0);
if (c3) goto L_0028bed8; }
v0 = *(s8 *)PS2_PTR(t2 + 0);
{ int c6 = (v0 == 0);
a3 = *(u8 *)PS2_PTR(t2 + 0);
if (c6) goto L_0028bed8; }
v0 = (s32)0x420000U;
t4 = 92;
t3 = v0 + -5975;
L_0028be50:;
a2 = a2 << 24;
a3 = a3 << 24;
a2 = a2 >> 24;
a3 = a3 >> 24;
v0 = a2 + t3;
t0 = a3 + t3;
a0 = *(u8 *)PS2_PTR(v0 + 0);
a1 = a2 + 32;
v0 = *(u8 *)PS2_PTR(t0 + 0);
v1 = a3 + 32;
a0 = a0 & 0x1;
v0 = v0 & 0x1;
if (a0 == 0) a1 = a2;
if (v0 == 0) v1 = a3;
a1 = a1 << 24;
v1 = v1 << 24;
a1 = a1 >> 24;
a0 = v1 >> 24;
v0 = a1 ^ 0x2f;
v1 = a0 ^ 0x2f;
if (v0 == 0) a1 = t4;
if (v1 == 0) a0 = t4;
v0 = a1 < a0;
{ int c35 = (v0 != 0);
v0 = a0 < a1;
if (c35) goto L_0028bef4; }
{ int c37 = (v0 != 0);
t1 = t1 + 1;
if (c37) goto L_0028befc; }
t2 = t2 + 1;
v0 = *(s8 *)PS2_PTR(t1 + 0);
{ int c41 = (v0 == 0);
a2 = *(u8 *)PS2_PTR(t1 + 0);
if (c41) goto L_0028bed8; }
v0 = *(s8 *)PS2_PTR(t2 + 0);
{ int c44 = (v0 != 0);
a3 = *(u8 *)PS2_PTR(t2 + 0);
if (c44) goto L_0028be50; }
L_0028bed8:;
a0 = *(s8 *)PS2_PTR(t1 + 0);
a1 = *(s8 *)PS2_PTR(t2 + 0);
v0 = a0 < a1;
{ int c49 = (v0 != 0);
v0 = a1 < a0;
if (c49) goto L_0028bf04; }
return v0;
L_0028bef4:;
v0 = -1;
return v0;
L_0028befc:;
v0 = 1;
return v0;
L_0028bf04:;
v0 = -1;
return v0;
return 0;
}
void func_002A1E50(s32 a0) {
s32 v0 = 0;
s32 v1 = 0;
s32 a1 = 0;
s32 a2 = 0;
s32 a3 = 0;
s32 s0 = 0;
s32 s1 = 0;
s32 s2 = 0;
s32 s3 = 0;
s32 s4 = 0;
s32 s5 = 0;
(void)v0;
(void)v1;
(void)a1;
(void)a2;
(void)a3;
(void)s0;
(void)s1;
(void)s2;
(void)s3;
(void)s4;
(void)s5;
(void)a0;
v0 = (s32)0x440000U;
s5 = v0;
v0 = v0 + 3344;
v1 = *(s32 *)PS2_PTR(v0 + 276);
{ int c12 = (v1 == 0);
s4 = 0;
if (c12) goto L_002a1eac; }
v1 = v0 + 276;
s4 = s4 + 1;
L_002a1e90:;
v0 = s4 < 3;
{ int c17 = (v0 == 0);
v1 = v1 + 4;
if (c17) goto L_002a1eac; }
v0 = *(s32 *)PS2_PTR(v1 + 0);
{ int c21 = (v0 != 0);
if (c21) { s4 = s4 + 1; goto L_002a1e90; } }
L_002a1eac:;
v0 = 3;
{ int c24 = (s4 == v0);
a1 = 0;
if (c24) goto L_002a1ecc; }
a2 = 0;
v0 = av1_fn_0028c110(a0, a1, a2);
s3 = v0;
{ int c29 = (s3 != 0);
s2 = s5 + 3344;
if (c29) goto L_002a1ed4; }
L_002a1ecc:;
{ int c31 = (0 == 0);
v0 = 0;
if (c31) goto L_002a2188; }
L_002a1ed4:;
s1 = s4 << 2;
s0 = (s32)0x430000U;
v0 = s2 + s1;
s0 = s0 + -26048;
a0 = 130;
a1 = s0;
a2 = s3;
a3 = 0;
*(s32 *)PS2_PTR(v0 + 276) = s3;
v0 = av1_fn_0028d5c0(a0, a1, a2, a3);
v1 = s2 + s1;
a0 = 102;
*(s32 *)PS2_PTR(v1 + 288) = v0;
a1 = s0;
a2 = s3;
a3 = 0;
v0 = av1_fn_0028d5c0(a0, a1, a2, a3);
v1 = s2 + s1;
a0 = 100;
*(s32 *)PS2_PTR(v1 + 128) = v0;
a1 = s0;
a2 = s3;
a3 = 0;
v0 = av1_fn_0028d5c0(a0, a1, a2, a3);
v1 = s2 + s1;
a0 = 101;
*(s32 *)PS2_PTR(v1 + 152) = v0;
a1 = s0;
a2 = s3;
a3 = 0;
v0 = av1_fn_0028d5c0(a0, a1, a2, a3);
v1 = s2 + s1;
a0 = 106;
*(s32 *)PS2_PTR(v1 + 140) = v0;
a1 = s0;
a2 = s3;
a3 = 0;
v0 = av1_fn_0028d5c0(a0, a1, a2, a3);
v1 = s2 + s1;
a1 = s0;
*(s32 *)PS2_PTR(v1 + 164) = v0;
a0 = 108;
a2 = s3;
a3 = 0;
v0 = av1_fn_0028d5c0(a0, a1, a2, a3);
s1 = s2 + s1;
a0 = s3;
*(s32 *)PS2_PTR(s1 + 176) = v0;
a1 = s4;
a2 = 136;
a3 = *(s32 *)PS2_PTR(s2 + 312);
v0 = av1_fn_002a2410(a0, a1, a2, a3);
a3 = *(s32 *)PS2_PTR(s2 + 316);
a0 = s3;
a1 = s4;
a2 = 133;
v0 = av1_fn_002a2410(a0, a1, a2, a3);
a3 = *(s32 *)PS2_PTR(s2 + 320);
a0 = s3;
a1 = s4;
a2 = 132;
v0 = av1_fn_002a2410(a0, a1, a2, a3);
a3 = *(s32 *)PS2_PTR(s2 + 324);
a0 = s3;
a1 = s4;
a2 = 138;
v0 = av1_fn_002a2410(a0, a1, a2, a3);
a3 = *(s32 *)PS2_PTR(s2 + 328);
a0 = s3;
a1 = s4;
a2 = 139;
v0 = av1_fn_002a2410(a0, a1, a2, a3);
a0 = *(s32 *)PS2_PTR(s2 + 312);
v0 = *(s32 *)PS2_PTR(a0 + 4);
{ int c107 = (v0 != 0);
v0 = 1;
if (c107) goto L_002a200c; }
{ int c109 = (0 == 0);
*(s32 *)PS2_PTR(s2 + 332) = 0;
if (c109) goto L_002a2044; }
L_002a200c:;
*(s32 *)PS2_PTR(s2 + 332) = v0;
v1 = *(s32 *)PS2_PTR(a0 + 4);
{ int c113 = (v1 <= 0);
a1 = s5 + 3344;
if (c113) goto L_002a2048; }
s1 = s2;
v1 = *(s32 *)PS2_PTR(s1 + 332);
L_002a2028:;
v1 = v1 << 1;
*(s32 *)PS2_PTR(s1 + 332) = v1;
v0 = *(s32 *)PS2_PTR(a0 + 4);
v0 = v0 < v1;
{ int c123 = (v0 == 0);
if (c123) { v1 = *(s32 *)PS2_PTR(s1 + 332); goto L_002a2028; } }
L_002a2044:;
a1 = s5 + 3344;
L_002a2048:;
a0 = *(s32 *)PS2_PTR(a1 + 316);
v0 = *(s32 *)PS2_PTR(a0 + 4);
{ int c128 = (v0 != 0);
v0 = 1;
if (c128) goto L_002a2060; }
{ int c130 = (0 == 0);
*(s32 *)PS2_PTR(a1 + 336) = 0;
if (c130) goto L_002a2094; }
L_002a2060:;
*(s32 *)PS2_PTR(a1 + 336) = v0;
v1 = *(s32 *)PS2_PTR(a0 + 4);
{ int c134 = (v1 <= 0);
if (c134) { a1 = s5 + 3344; goto L_002a2098; } }
v1 = *(s32 *)PS2_PTR(a1 + 336);
L_002a2078:;
v1 = v1 << 1;
*(s32 *)PS2_PTR(a1 + 336) = v1;
v0 = *(s32 *)PS2_PTR(a0 + 4);
v0 = v0 < v1;
{ int c143 = (v0 == 0);
if (c143) { v1 = *(s32 *)PS2_PTR(a1 + 336); goto L_002a2078; } }
L_002a2094:;
a1 = s5 + 3344;
L_002a2098:;
a0 = *(s32 *)PS2_PTR(a1 + 320);
v0 = *(s32 *)PS2_PTR(a0 + 4);
{ int c148 = (v0 != 0);
v0 = 1;
if (c148) goto L_002a20b0; }
{ int c150 = (0 == 0);
*(s32 *)PS2_PTR(a1 + 340) = 0;
if (c150) goto L_002a20e4; }
L_002a20b0:;
*(s32 *)PS2_PTR(a1 + 340) = v0;
v1 = *(s32 *)PS2_PTR(a0 + 4);
{ int c154 = (v1 <= 0);
if (c154) { a1 = s5 + 3344; goto L_002a20e8; } }
v1 = *(s32 *)PS2_PTR(a1 + 340);
L_002a20c8:;
v1 = v1 << 1;
*(s32 *)PS2_PTR(a1 + 340) = v1;
v0 = *(s32 *)PS2_PTR(a0 + 4);
v0 = v0 < v1;
{ int c163 = (v0 == 0);
if (c163) { v1 = *(s32 *)PS2_PTR(a1 + 340); goto L_002a20c8; } }
L_002a20e4:;
a1 = s5 + 3344;
L_002a20e8:;
a0 = *(s32 *)PS2_PTR(a1 + 324);
v0 = *(s32 *)PS2_PTR(a0 + 4);
{ int c168 = (v0 != 0);
v0 = 1;
if (c168) goto L_002a2100; }
{ int c170 = (0 == 0);
*(s32 *)PS2_PTR(a1 + 344) = 0;
if (c170) goto L_002a2134; }
L_002a2100:;
*(s32 *)PS2_PTR(a1 + 344) = v0;
v1 = *(s32 *)PS2_PTR(a0 + 4);
{ int c174 = (v1 <= 0);
if (c174) { a1 = s5 + 3344; goto L_002a2138; } }
v1 = *(s32 *)PS2_PTR(a1 + 344);
L_002a2118:;
v1 = v1 << 1;
*(s32 *)PS2_PTR(a1 + 344) = v1;
v0 = *(s32 *)PS2_PTR(a0 + 4);
v0 = v0 < v1;
{ int c183 = (v0 == 0);
if (c183) { v1 = *(s32 *)PS2_PTR(a1 + 344); goto L_002a2118; } }
L_002a2134:;
a1 = s5 + 3344;
L_002a2138:;
a0 = *(s32 *)PS2_PTR(a1 + 328);
v0 = *(s32 *)PS2_PTR(a0 + 4);
{ int c188 = (v0 != 0);
v0 = 1;
if (c188) goto L_002a2150; }
{ int c190 = (0 == 0);
*(s32 *)PS2_PTR(a1 + 348) = 0;
if (c190) goto L_002a2184; }
L_002a2150:;
*(s32 *)PS2_PTR(a1 + 348) = v0;
v1 = *(s32 *)PS2_PTR(a0 + 4);
{ int c194 = (v1 <= 0);
v0 = s3;
if (c194) goto L_002a2188; }
v1 = *(s32 *)PS2_PTR(a1 + 348);
L_002a2168:;
v1 = v1 << 1;
*(s32 *)PS2_PTR(a1 + 348) = v1;
v0 = *(s32 *)PS2_PTR(a0 + 4);
v0 = v0 < v1;
{ int c203 = (v0 == 0);
if (c203) { v1 = *(s32 *)PS2_PTR(a1 + 348); goto L_002a2168; } }
L_002a2184:;
v0 = s3;
L_002a2188:;
return;
}
s32 func_002BB150(s32 a0, s32 a1, s32 a2) {
s32 v0 = 0;
s32 v1 = 0;
s32 a3 = 0;
s32 t0 = 0;
(void)v0;
(void)v1;
(void)a3;
(void)t0;
(void)a0;
(void)a1;
(void)a2;
v0 = a1 << 2;
v0 = a0 + v0;
a3 = *(s32 *)PS2_PTR(v0 + 240);
{ int c3 = (a3 == 0);
if (c3) { v0 = *(s32 *)PS2_PTR(a2 + 0); goto L_002bb180; } }
v0 = *(s32 *)PS2_PTR(a3 + 28);
v1 = *(s32 *)PS2_PTR(v0 + 56);
{ int c7 = (v1 == 0);
v0 = *(s32 *)PS2_PTR(a2 + 0);
if (c7) goto L_002bb180; }
v0 = v0 + 4;
*(s32 *)PS2_PTR(a2 + 0) = v0;
v0 = *(s32 *)PS2_PTR(a2 + 0);
L_002bb180:;
t0 = v0 + 4;
v0 = *(s32 *)PS2_PTR(v0 + 0);
*(s32 *)PS2_PTR(a2 + 0) = t0;
a3 = *(s32 *)PS2_PTR(a3 + 20);
{ int c16 = (a3 < 0);
v1 = v0 + -1;
if (c16) goto L_002bb1a0; }
v0 = a3 < v0;
if (v0 != 0) v1 = a3;
L_002bb1a0:;
v0 = a1 << 2;
v1 = v1 << 2;
v0 = a0 + v0;
v1 = v1 + t0;
v0 = *(s32 *)PS2_PTR(v0 + 240);
{ int c25 = (v0 == 0);
a0 = *(s32 *)PS2_PTR(v1 + 0);
if (c25) goto L_002bb1cc; }
v0 = *(s32 *)PS2_PTR(v0 + 28);
v1 = *(s32 *)PS2_PTR(v0 + 32);
{ int c29 = (0 == 0);
v0 = v1 + a0;
if (c29) goto L_002bb1d0; }
L_002bb1cc:;
v0 = a0;
L_002bb1d0:;
*(s32 *)PS2_PTR(a2 + 0) = v0;
v0 = 0;
return v0;
return 0;
}
s32 func_002C18E8(s32 a0) {
s32 v0 = 0;
s32 v1 = 0;
s32 s0 = 0;
(void)v0;
(void)v1;
(void)s0;
(void)a0;
s0 = a0;
{ int c3 = (s0 == 0);
if (c3) goto L_002c1908; }
v0 = *(s32 *)PS2_PTR(s0 + 12);
{ int c6 = (v0 == 0);
v0 = 1;
if (c6) goto L_002c1940; }
L_002c1908:;
v0 = *(s32 *)PS2_PTR(s0 + 8);
v0 = v0 & 0x802;
{ int c10 = (v0 != 0);
v0 = 0;
if (c10) goto L_002c1940; }
a0 = *(s32 *)PS2_PTR(s0 + 12);
{ int c13 = (a0 == 0);
if (c13) {  goto L_002c1944; } }
v0 = av1_fn_002c1580(a0);
v1 = *(u16 *)PS2_PTR(s0 + 0);
v1 = (u32)v1 < (u32)v0;
{ int c19 = (v1 != 0);
v0 = 0;
if (c19) goto L_002c1940; }
v0 = 1;
L_002c1940:;
L_002c1944:;
return v0;
return 0;
}
void func_002C6488(s32 a0, s32 a1, s32 a2, s32 a3) {
s32 v0 = 0;
s32 v1 = 0;
s32 s0 = 0;
s32 s1 = 0;
s32 s2 = 0;
s32 s3 = 0;
s32 s4 = 0;
(void)v0;
(void)v1;
(void)s0;
(void)s1;
(void)s2;
(void)s3;
(void)s4;
(void)a0;
(void)a1;
(void)a2;
(void)a3;
s0 = a0;
s1 = a2;
s3 = a1;
s4 = a3;
a2 = s4 + -1;
v0 = av1_fn_002c6370(a0, a1, a2);
{ int c13 = (v0 >= 0);
if (c13) {  goto L_002c6560; } }
{ int c15 = (s1 < 0);
if (c15) { v1 = *(s32 *)PS2_PTR(s0 + 4); goto L_002c6518; } }
v0 = *(s32 *)PS2_PTR(s0 + 0);
v0 = s1 < v0;
{ int c19 = (v0 == 0);
a1 = s1;
if (c19) goto L_002c64fc; }
v1 = *(s32 *)PS2_PTR(s0 + 4);
a0 = *(s16 *)PS2_PTR(v1 + 8);
v0 = *(s32 *)PS2_PTR(v1 + 12);
a0 = s0 + a0;
v0 = PS2_CALLFN(s32, (s32, s32), v0)(a0, a1);
s2 = v0;
v0 = -1;
if (s2 == 0) s1 = v0;
L_002c64fc:;
{ int c29 = (s1 < 0);
if (c29) { v1 = *(s32 *)PS2_PTR(s0 + 4); goto L_002c6518; } }
v0 = *(s32 *)PS2_PTR(s0 + 0);
v0 = s1 < v0;
{ int c33 = (v0 != 0);
if (c33) goto L_002c6534; }
v1 = *(s32 *)PS2_PTR(s0 + 4);
L_002c6518:;
a1 = 0;
s1 = 0;
a0 = *(s16 *)PS2_PTR(v1 + 8);
v0 = *(s32 *)PS2_PTR(v1 + 12);
a0 = s0 + a0;
v0 = PS2_CALLFN(s32, (s32, s32), v0)(a0, a1);
s2 = v0;
L_002c6534:;
{ int c43 = (s2 != 0);
a1 = s2;
if (c43) goto L_002c6544; }
{ int c45 = (0 == 0);
*(s8 *)PS2_PTR(s3 + 0) = 0;
if (c45) goto L_002c6558; }
L_002c6544:;
a0 = s3;
a2 = s4 + -1;
v0 = av1_fn_00381908(a0, a1, a2);
v1 = s4 + s3;
*(s8 *)PS2_PTR(v1 + -1) = 0;
L_002c6558:;
v0 = s1;
L_002c6560:;
return;
}
s32 func_002C7DF8(s32 a0, s32 a1) {
s32 v0 = 0;
s32 v1 = 0;
s32 a2 = 0;
s32 a3 = 0;
s32 t0 = 0;
s32 t1 = 0;
s32 t2 = 0;
s32 t3 = 0;
s32 t4 = 0;
s32 t5 = 0;
s32 t6 = 0;
s32 t7 = 0;
s32 s0 = 0;
s32 s1 = 0;
s32 s2 = 0;
s32 s3 = 0;
s32 t8 = 0;
s32 t9 = 0;
(void)v0;
(void)v1;
(void)a2;
(void)a3;
(void)t0;
(void)t1;
(void)t2;
(void)t3;
(void)t4;
(void)t5;
(void)t6;
(void)t7;
(void)s0;
(void)s1;
(void)s2;
(void)s3;
(void)t8;
(void)t9;
(void)a0;
(void)a1;
t3 = a0;
t6 = a1;
a1 = *(s32 *)PS2_PTR(t3 + 36);
a0 = *(s32 *)PS2_PTR(t3 + 100);
v1 = *(s32 *)PS2_PTR(t3 + 48);
v0 = a1 + -262;
t7 = *(s32 *)PS2_PTR(t3 + 116);
v0 = (u32)v0 < (u32)a0;
t2 = v1 + a0;
t4 = *(s32 *)PS2_PTR(t3 + 112);
{ int c15 = (v0 == 0);
t9 = *(s32 *)PS2_PTR(t3 + 136);
if (c15) goto L_002c7e48; }
v0 = a0 + 262;
{ int c18 = (0 == 0);
s0 = v0 - a1;
if (c18) goto L_002c7e4c; }
L_002c7e48:;
s0 = 0;
L_002c7e4c:;
a3 = *(s32 *)PS2_PTR(t3 + 108);
a2 = t4 + t2;
v0 = *(s32 *)PS2_PTR(t3 + 48);
t1 = (s32)((u32)t7 >> 2);
a0 = *(s32 *)PS2_PTR(t3 + 100);
t0 = (u32)a3 < (u32)t9;
v1 = *(s32 *)PS2_PTR(t3 + 112);
s3 = v0;
a1 = *(s32 *)PS2_PTR(t3 + 132);
v0 = v0 + a0;
t8 = *(u8 *)PS2_PTR(a2 + 0);
if (t0 != 0) t9 = a3;
v1 = (u32)v1 < (u32)a1;
s2 = *(s32 *)PS2_PTR(t3 + 56);
s1 = *(s32 *)PS2_PTR(t3 + 44);
t5 = v0 + 258;
a2 = *(u8 *)PS2_PTR(a2 + -1);
if (v1 == 0) t7 = t1;
a3 = 258;
a0 = s3 + t6;
L_002c7ea0:;
v1 = a0 + t4;
v0 = *(u8 *)PS2_PTR(v1 + 0);
{ int c44 = (v0 != t8);
v0 = t6 & s1;
if (c44) goto L_002c7fe8; }
v0 = *(u8 *)PS2_PTR(v1 + -1);
{ int c47 = (v0 != a2);
v0 = t6 & s1;
if (c47) goto L_002c7fe8; }
v1 = *(u8 *)PS2_PTR(a0 + 0);
v0 = *(u8 *)PS2_PTR(t2 + 0);
{ int c51 = (v1 != v0);
v0 = t6 & s1;
if (c51) goto L_002c7fe8; }
a0 = a0 + 1;
v1 = *(u8 *)PS2_PTR(t2 + 1);
v0 = *(u8 *)PS2_PTR(a0 + 0);
{ int c56 = (v0 != v1);
v0 = t6 & s1;
if (c56) goto L_002c7fe8; }
t2 = t2 + 2;
a0 = a0 + 1;
{ int c60 = (0 == 0);
a1 = t5 + -258;
if (c60) goto L_002c7f54; }
L_002c7ef0:;
a0 = a0 + 1;
v1 = *(u8 *)PS2_PTR(t2 + 0);
v0 = *(u8 *)PS2_PTR(a0 + 0);
{ int c65 = (v1 != v0);
v0 = t5 - t2;
if (c65) goto L_002c7fb8; }
t2 = t2 + 1;
a0 = a0 + 1;
v1 = *(u8 *)PS2_PTR(t2 + 0);
v0 = *(u8 *)PS2_PTR(a0 + 0);
{ int c71 = (v1 != v0);
v0 = t5 - t2;
if (c71) goto L_002c7fb8; }
t2 = t2 + 1;
a0 = a0 + 1;
v1 = *(u8 *)PS2_PTR(t2 + 0);
v0 = *(u8 *)PS2_PTR(a0 + 0);
{ int c77 = (v1 != v0);
v0 = t5 - t2;
if (c77) goto L_002c7fb8; }
t2 = t2 + 1;
a0 = a0 + 1;
v1 = *(u8 *)PS2_PTR(t2 + 0);
v0 = *(u8 *)PS2_PTR(a0 + 0);
{ int c83 = (v1 != v0);
v0 = (u32)t2 < (u32)t5;
if (c83) goto L_002c7fb4; }
{ int c85 = (v0 == 0);
v0 = t5 - t2;
if (c85) goto L_002c7fb8; }
L_002c7f54:;
t2 = t2 + 1;
a0 = a0 + 1;
v1 = *(u8 *)PS2_PTR(t2 + 0);
v0 = *(u8 *)PS2_PTR(a0 + 0);
{ int c91 = (v1 != v0);
v0 = t5 - t2;
if (c91) goto L_002c7fb8; }
t2 = t2 + 1;
a0 = a0 + 1;
v1 = *(u8 *)PS2_PTR(t2 + 0);
v0 = *(u8 *)PS2_PTR(a0 + 0);
{ int c97 = (v1 != v0);
v0 = t5 - t2;
if (c97) goto L_002c7fb8; }
t2 = t2 + 1;
a0 = a0 + 1;
v1 = *(u8 *)PS2_PTR(t2 + 0);
v0 = *(u8 *)PS2_PTR(a0 + 0);
{ int c103 = (v1 != v0);
v0 = t5 - t2;
if (c103) goto L_002c7fb8; }
t2 = t2 + 1;
a0 = a0 + 1;
v1 = *(u8 *)PS2_PTR(t2 + 0);
v0 = *(u8 *)PS2_PTR(a0 + 0);
{ int c109 = (v1 == v0);
if (c109) { t2 = t2 + 1; goto L_002c7ef0; } }
L_002c7fb4:;
v0 = t5 - t2;
L_002c7fb8:;
v1 = a3 - v0;
v0 = t4 < v1;
{ int c114 = (v0 == 0);
t2 = a1;
if (c114) goto L_002c7fe4; }
t4 = v1;
v0 = t4 < t9;
{ int c118 = (v0 == 0);
*(s32 *)PS2_PTR(t3 + 104) = t6;
if (c118) goto L_002c800c; }
v0 = t4 + a1;
t8 = *(u8 *)PS2_PTR(v0 + 0);
a2 = *(u8 *)PS2_PTR(v0 + -1);
L_002c7fe4:;
v0 = t6 & s1;
L_002c7fe8:;
v0 = v0 << 1;
v0 = v0 + s2;
t6 = *(u16 *)PS2_PTR(v0 + 0);
v1 = (u32)s0 < (u32)t6;
{ int c128 = (v1 == 0);
if (c128) { v0 = *(s32 *)PS2_PTR(t3 + 108); goto L_002c8010; } }
t7 = t7 + -1;
{ int c131 = (t7 != 0);
if (c131) { a0 = s3 + t6; goto L_002c7ea0; } }
L_002c800c:;
v0 = *(s32 *)PS2_PTR(t3 + 108);
L_002c8010:;
v1 = (u32)v0 < (u32)t4;
if (v1 == 0) v0 = t4;
return v0;
return 0;
}
s32 func_002CC980(s32 a0) {
s32 v0 = 0;
s32 v1 = 0;
s32 a1 = 0;
s32 a2 = 0;
s32 s0 = 0;
(void)v0;
(void)v1;
(void)a1;
(void)a2;
(void)s0;
(void)a0;
s0 = a0;
a1 = s0 + 140;
a2 = *(s32 *)PS2_PTR(s0 + 2836);
v0 = av1_fn_002cc270(a0, a1, a2);
a2 = *(s32 *)PS2_PTR(s0 + 2848);
a0 = s0;
a1 = s0 + 2432;
v0 = av1_fn_002cc270(a0, a1, a2);
a0 = s0;
a1 = s0 + 2856;
v0 = av1_fn_002cbf80(a0, a1);
v0 = (s32)0x410000U;
a0 = s0 + 2678;
a1 = v0 + 8280;
v0 = *(u8 *)PS2_PTR(a1 + 18);
v0 = v0 << 2;
v0 = a0 + v0;
v1 = *(u16 *)PS2_PTR(v0 + 0);
{ int c21 = (v1 != 0);
a2 = 18;
if (c21) goto L_002cca04; }
a2 = a2 + -1;
L_002cc9e0:;
v0 = a2 < 3;
{ int c25 = (v0 != 0);
v0 = a2 + a1;
if (c25) goto L_002cca04; }
v1 = *(u8 *)PS2_PTR(v0 + 0);
v1 = v1 << 2;
v1 = a0 + v1;
v0 = *(u16 *)PS2_PTR(v1 + 0);
{ int c31 = (v0 == 0);
if (c31) { a2 = a2 + -1; goto L_002cc9e0; } }
L_002cca04:;
v1 = *(s32 *)PS2_PTR(s0 + 5792);
a1 = a2 + 1;
a0 = a1 << 1;
a0 = a0 + a1;
v1 = v1 + 14;
v1 = v1 + a0;
v0 = a2;
*(s32 *)PS2_PTR(s0 + 5792) = v1;
return v0;
return 0;
}
s32 func_002DA2C8(s32 a0) {
s32 v0 = 0;
s32 v1 = 0;
s32 s0 = 0;
(void)v0;
(void)v1;
(void)s0;
(void)a0;
s0 = a0;
v0 = av1_fn_002daae8();
v1 = *(s32 *)PS2_PTR(s0 + 17544);
{ int c6 = (v1 < 0);
if (c6) { v1 = *(s32 *)PS2_PTR(s0 + 17540); goto L_002da2e8; } }
L_002da2e8:;
v0 = 4;
{ int c9 = (v1 == v0);
v0 = (s32)0x430000U;
if (c9) goto L_002da358; }
v0 = v1 < 5;
{ int c12 = (v0 == 0);
v0 = -1;
if (c12) goto L_002da320; }
{ int c14 = (v1 == v0);
v0 = 0;
if (c14) goto L_002da390; }
{ int c16 = (v1 < 0);
v0 = 2;
if (c16) goto L_002da388; }
{ int c18 = (v1 == v0);
v0 = (s32)0x430000U;
if (c18) goto L_002da378; }
{ int c20 = (0 == 0);
v0 = (s32)0x430000U;
if (c20) goto L_002da38c; }
L_002da320:;
v0 = 6;
{ int c23 = (v1 == v0);
v0 = (s32)0x430000U;
if (c23) goto L_002da380; }
v0 = v1 < 6;
{ int c26 = (v0 != 0);
v0 = (s32)0x430000U;
if (c26) goto L_002da370; }
v0 = 7;
{ int c29 = (v1 == v0);
v0 = (s32)0x430000U;
if (c29) goto L_002da360; }
v0 = 153;
{ int c32 = (v1 == v0);
v0 = (s32)0x430000U;
if (c32) goto L_002da368; }
{ int c34 = (0 == 0);
v0 = (s32)0x430000U;
if (c34) goto L_002da38c; }
L_002da358:;
{ int c36 = (0 == 0);
v0 = v0 + -22008;
if (c36) goto L_002da390; }
L_002da360:;
{ int c38 = (0 == 0);
v0 = v0 + -21992;
if (c38) goto L_002da390; }
L_002da368:;
{ int c40 = (0 == 0);
v0 = v0 + -21976;
if (c40) goto L_002da390; }
L_002da370:;
{ int c42 = (0 == 0);
v0 = v0 + -21960;
if (c42) goto L_002da390; }
L_002da378:;
{ int c44 = (0 == 0);
v0 = v0 + -21952;
if (c44) goto L_002da390; }
L_002da380:;
{ int c46 = (0 == 0);
v0 = v0 + -21944;
if (c46) goto L_002da390; }
L_002da388:;
v0 = (s32)0x430000U;
L_002da38c:;
v0 = v0 + -21928;
L_002da390:;
return v0;
return 0;
}
void func_002DE628(s32 a0, s32 a1) {
s32 v0 = 0;
s32 a2 = 0;
s32 s0 = 0;
s32 s1 = 0;
s32 s2 = 0;
s32 s3 = 0;
s32 s4 = 0;
s32 s5 = 0;
s32 s6 = 0;
(void)v0;
(void)a2;
(void)s0;
(void)s1;
(void)s2;
(void)s3;
(void)s4;
(void)s5;
(void)s6;
(void)a0;
(void)a1;
s1 = a1;
s0 = s1 + 424;
s3 = s1 + 448;
s4 = 0;
s5 = 0;
s6 = a0;
L_002de668:;
v0 = *(s32 *)PS2_PTR(s0 + 0);
{ int c17 = (v0 != 0);
s2 = s1 + 428;
if (c17) goto L_002de680; }
v0 = *(s32 *)PS2_PTR(s0 + 4);
{ int c20 = (v0 == 0);
v0 = s2 + s5;
if (c20) goto L_002de69c; }
L_002de680:;
a0 = s6;
a1 = s1;
a2 = s4;
v0 = av1_fn_002de4f8(a0, a1, a2);
a0 = s1;
v0 = av1_fn_0028e3b0(a0);
v0 = s2 + s5;
L_002de69c:;
*(s32 *)PS2_PTR(s0 + 0) = 0;
*(s32 *)PS2_PTR(v0 + 0) = 0;
s4 = s4 + 1;
*(s32 *)PS2_PTR(s3 + 0) = 0;
s0 = s0 + 8;
s3 = s3 + 4;
v0 = s4 < 3;
{ int c36 = (v0 != 0);
s5 = s5 + 8;
if (c36) goto L_002de668; }
a0 = s6;
a1 = s1;
a2 = 0;
v0 = av1_fn_002de4f8(a0, a1, a2);
return;
}
void func_0033A608(s32 a0) {
s32 v0 = 0;
s32 v1 = 0;
s32 a1 = 0;
s32 s0 = 0;
s32 s1 = 0;
(void)v0;
(void)v1;
(void)a1;
(void)s0;
(void)s1;
(void)a0;
s1 = a0;
a1 = *(s32 *)PS2_PTR(s1 + 28540);
v0 = av1_fn_0033a7e8(a0, a1);
s0 = v0;
{ int c8 = (s0 == 0);
if (c8) {  goto L_0033a6c8; } }
v1 = *(s32 *)PS2_PTR(s0 + 16);
a0 = *(s16 *)PS2_PTR(v1 + 88);
L_0033a638:;
v0 = *(s32 *)PS2_PTR(v1 + 92);
a0 = s0 + a0;
v0 = PS2_CALLFN(s32, (s32), v0)(a0);
s0 = v0;
v0 = *(u8 *)PS2_PTR(s0 + 976);
L_0033a64c:;
{ int c17 = (v0 != 0);
if (c17) { v0 = *(s32 *)PS2_PTR(s1 + 16); goto L_0033a6b0; } }
v1 = *(s32 *)PS2_PTR(s0 + 16);
a0 = *(s16 *)PS2_PTR(v1 + 88);
v0 = *(s32 *)PS2_PTR(v1 + 92);
a0 = s0 + a0;
v0 = PS2_CALLFN(s32, (s32), v0)(a0);
{ int c24 = (v0 == 0);
v1 = *(s32 *)PS2_PTR(s0 + 16);
if (c24) goto L_0033a690; }
{ int c26 = (0 == 0);
a0 = *(s16 *)PS2_PTR(v1 + 88);
if (c26) goto L_0033a638; }
L_0033a678:;
a0 = *(s16 *)PS2_PTR(v1 + 80);
v0 = *(s32 *)PS2_PTR(v1 + 84);
a0 = s0 + a0;
v0 = PS2_CALLFN(s32, (s32), v0)(a0);
s0 = v0;
v1 = *(s32 *)PS2_PTR(s0 + 16);
L_0033a690:;
a0 = *(s16 *)PS2_PTR(v1 + 80);
v0 = *(s32 *)PS2_PTR(v1 + 84);
a0 = s0 + a0;
v0 = PS2_CALLFN(s32, (s32), v0)(a0);
{ int c38 = (v0 != 0);
if (c38) { v1 = *(s32 *)PS2_PTR(s0 + 16); goto L_0033a678; } }
{ int c40 = (0 == 0);
v0 = *(u8 *)PS2_PTR(s0 + 976);
if (c40) goto L_0033a64c; }
L_0033a6b0:;
a1 = *(s32 *)PS2_PTR(s0 + 20);
a0 = *(s16 *)PS2_PTR(v0 + 328);
v1 = *(s32 *)PS2_PTR(v0 + 332);
a0 = s1 + a0;
v0 = PS2_CALLFN(s32, (s32, s32), v1)(a0, a1);
L_0033a6c8:;
return;
}
void func_0033A6D8(s32 a0) {
s32 v0 = 0;
s32 v1 = 0;
s32 a1 = 0;
s32 s0 = 0;
s32 s1 = 0;
(void)v0;
(void)v1;
(void)a1;
(void)s0;
(void)s1;
(void)a0;
s1 = a0;
a1 = *(s32 *)PS2_PTR(s1 + 28540);
v0 = av1_fn_0033a7e8(a0, a1);
s0 = v0;
{ int c8 = (s0 == 0);
if (c8) {  goto L_0033a798; } }
v1 = *(s32 *)PS2_PTR(s0 + 16);
a0 = *(s16 *)PS2_PTR(v1 + 80);
L_0033a708:;
v0 = *(s32 *)PS2_PTR(v1 + 84);
a0 = s0 + a0;
v0 = PS2_CALLFN(s32, (s32), v0)(a0);
s0 = v0;
v0 = *(u8 *)PS2_PTR(s0 + 976);
L_0033a71c:;
{ int c17 = (v0 != 0);
if (c17) { v0 = *(s32 *)PS2_PTR(s1 + 16); goto L_0033a780; } }
v1 = *(s32 *)PS2_PTR(s0 + 16);
a0 = *(s16 *)PS2_PTR(v1 + 88);
v0 = *(s32 *)PS2_PTR(v1 + 92);
a0 = s0 + a0;
v0 = PS2_CALLFN(s32, (s32), v0)(a0);
{ int c24 = (v0 == 0);
v1 = *(s32 *)PS2_PTR(s0 + 16);
if (c24) goto L_0033a760; }
{ int c26 = (0 == 0);
a0 = *(s16 *)PS2_PTR(v1 + 80);
if (c26) goto L_0033a708; }
L_0033a748:;
a0 = *(s16 *)PS2_PTR(v1 + 88);
v0 = *(s32 *)PS2_PTR(v1 + 92);
a0 = s0 + a0;
v0 = PS2_CALLFN(s32, (s32), v0)(a0);
s0 = v0;
v1 = *(s32 *)PS2_PTR(s0 + 16);
L_0033a760:;
a0 = *(s16 *)PS2_PTR(v1 + 80);
v0 = *(s32 *)PS2_PTR(v1 + 84);
a0 = s0 + a0;
v0 = PS2_CALLFN(s32, (s32), v0)(a0);
{ int c38 = (v0 != 0);
if (c38) { v1 = *(s32 *)PS2_PTR(s0 + 16); goto L_0033a748; } }
{ int c40 = (0 == 0);
v0 = *(u8 *)PS2_PTR(s0 + 976);
if (c40) goto L_0033a71c; }
L_0033a780:;
a1 = *(s32 *)PS2_PTR(s0 + 20);
a0 = *(s16 *)PS2_PTR(v0 + 328);
v1 = *(s32 *)PS2_PTR(v0 + 332);
a0 = s1 + a0;
v0 = PS2_CALLFN(s32, (s32, s32), v1)(a0, a1);
L_0033a798:;
return;
}
s32 func_00382F78(s32 a0, s32 a1) {
s32 v0 = 0;
s32 v1 = 0;
s32 a2 = 0;
s32 a3 = 0;
s32 t0 = 0;
(void)v0;
(void)v1;
(void)a2;
(void)a3;
(void)t0;
(void)a0;
(void)a1;
a2 = *(s8 *)PS2_PTR(a1 + 0);
v0 = 94;
{ int c2 = (a2 != v0);
a1 = a1 + 1;
if (c2) goto L_00382f98; }
a2 = *(s8 *)PS2_PTR(a1 + 0);
t0 = 1;
{ int c6 = (0 == 0);
a1 = a1 + 1;
if (c6) goto L_00382f9c; }
L_00382f98:;
t0 = 0;
L_00382f9c:;
a3 = 255;
v0 = a0 + 255;
L_00382fa8:;
*(s8 *)PS2_PTR(v0 + 0) = t0;
a3 = a3 + -1;
{ int c17 = (a3 >= 0);
v0 = v0 + -1;
if (c17) goto L_00382fa8; }
{ int c19 = (a2 != 0);
v0 = 1;
if (c19) goto L_00382fd4; }
L_00382fcc:;
v0 = a1 + -1;
return v0;
L_00382fd4:;
t0 = v0 - t0;
L_00382fd8:;
v0 = a0 + a2;
L_00382fdc:;
*(s8 *)PS2_PTR(v0 + 0) = t0;
a3 = *(s8 *)PS2_PTR(a1 + 0);
L_00382fe4:;
v0 = 45;
{ int c28 = (a3 == v0);
a1 = a1 + 1;
if (c28) goto L_0038301c; }
v0 = a3 < 46;
{ int c31 = (v0 == 0);
v0 = 93;
if (c31) goto L_0038300c; }
{ int c33 = (a3 == 0);
a2 = a3;
if (c33) goto L_00382fcc; }
{ int c35 = (0 == 0);
v0 = a0 + a2;
if (c35) goto L_00382fdc; }
L_0038300c:;
{ int c37 = (a3 == v0);
a2 = a3;
if (c37) goto L_00383064; }
{ int c39 = (0 == 0);
v0 = a0 + a2;
if (c39) goto L_00382fdc; }
L_0038301c:;
a3 = *(s8 *)PS2_PTR(a1 + 0);
v0 = 93;
{ int c43 = (a3 == v0);
v0 = a3 < a2;
if (c43) goto L_00383034; }
{ int c45 = (v0 == 0);
if (c45) { a1 = a1 + 1; goto L_00383040; } }
L_00383034:;
{ int c47 = (0 == 0);
a2 = 45;
if (c47) goto L_00382fd8; }
L_00383040:;
a2 = a2 + 1;
v0 = a0 + a2;
v1 = a2 < a3;
{ int c55 = (v1 != 0);
*(s8 *)PS2_PTR(v0 + 0) = t0;
if (c55) goto L_00383040; }
{ int c57 = (0 == 0);
a3 = *(s8 *)PS2_PTR(a1 + 0);
if (c57) goto L_00382fe4; }
L_00383064:;
v0 = a1;
return v0;
return 0;
}
