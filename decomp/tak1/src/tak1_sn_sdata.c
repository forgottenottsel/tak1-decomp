#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Byte-Matched $gp-Relative .sdata/.sbss Accessors. */

extern f32 av1_sg_f32_00429d78;
extern f32 av1_sg_f32_0042bb2c;
extern f32 av1_sg_f32_0042ccc0;
extern u32 av1_sg_u32_00420c4c;
extern u32 av1_sg_u32_00421624;
extern u32 av1_sg_u32_00421ee0;
extern u32 av1_sg_u32_00422024;
extern u32 av1_sg_u32_00427e98;
extern u32 av1_sg_u32_00428038;
extern u32 av1_sg_u32_0042804c;
extern u32 av1_sg_u32_00428054;
extern u32 av1_sg_u32_004285bc;
extern u32 av1_sg_u32_004289f8;
extern u32 av1_sg_u32_004289fc;
extern u32 av1_sg_u32_00428ad0;
extern u32 av1_sg_u32_00429824;
extern u32 av1_sg_u32_00429a5c;
extern u32 av1_sg_u32_0042a39c;
extern u32 av1_sg_u32_0042ad60;
extern u32 av1_sg_u32_0042ad6c;
extern u32 av1_sg_u32_0042bb34;
extern u32 av1_sg_u32_0042bb38;
extern u32 av1_sg_u32_0042cb80;
extern u32 av1_sg_u32_0042cb84;
extern u32 av1_sg_u32_0042cb88;
extern u32 av1_sg_u32_0042cbb0;
extern u32 av1_sg_u32_0042cbb4;
extern u32 av1_sg_u32_0042cbb8;
extern u32 av1_sg_u32_0042cc38;
extern u32 av1_sg_u32_0042cc3c;
extern u32 av1_sg_u32_0042cccc;
extern u32 av1_sg_u32_0042ce30;
extern u8 av1_sg_u8_00420c75;
extern u8 av1_sg_u8_0042162c;
extern u8 av1_sg_u8_0042b8a8;
extern u8 av1_sg_u8_0042bfb0;
extern u8 av1_sg_u8_0042c1f4;

void av1_sd_0010f600(u32 val) { av1_sg_u32_00420c4c = val; }
void av1_sd_0010f640(u8 val) { av1_sg_u8_00420c75 = val; }
u8 av1_sd_0010f648(void) { return av1_sg_u8_00420c75; }
u32 av1_sd_0012e1d8(void) { return av1_sg_u32_00421ee0; }
u32 av1_sd_00136bf0(void) { return av1_sg_u32_00422024; }
u32 av1_sd_001dd7a0(void) { return av1_sg_u32_0042ad60; }
u8 av1_sd_0020d428(void) { return av1_sg_u8_0042162c; }
u32 av1_sd_0020dd88(void) { return av1_sg_u32_0042ad6c; }
void av1_sd_00223558(u32 val) { av1_sg_u32_0042804c = val; }
void av1_sd_00223560(u32 val) { av1_sg_u32_00428054 = val; }
void av1_sd_00223568(u32 val) { av1_sg_u32_00428038 = val; }
u32 av1_sd_00223570(void) { return av1_sg_u32_0042cb80; }
u32 av1_sd_00223578(void) { return av1_sg_u32_0042cb84; }
u32 av1_sd_00223580(void) { return av1_sg_u32_0042cb88; }
u32 av1_sd_00223588(void) { return av1_sg_u32_0042cbb0; }
u32 av1_sd_00223590(void) { return av1_sg_u32_0042cbb4; }
u32 av1_sd_00223598(void) { return av1_sg_u32_0042cbb8; }
void av1_sd_0022f5c8(void) { av1_sg_u32_004285bc = 0; }
u32 av1_sd_0024d570(void) { return av1_sg_u32_004289f8; }
void av1_sd_002555a8(void) { av1_sg_u32_00428ad0 = 0; }
void av1_sd_00255ba8(u32 val) { av1_sg_u32_0042cc38 = val; }
void av1_sd_00255c40(u32 val) { av1_sg_u32_0042cc3c = val; }
void av1_sd_0025cfc8(u32 val) { av1_sg_u32_004289fc = val; }
void av1_sd_00275c40(u32 val) { av1_sg_u32_0042cccc = val; }
void av1_sd_00275c48(f32 val) { av1_sg_f32_0042ccc0 = val; }
u32 av1_sd_002884e8(void) { return av1_sg_u32_00429824; }
void av1_sd_0028ea10(u32 val) { av1_sg_u32_00429a5c = val; }
void av1_sd_002be8f8(f32 val) { av1_sg_f32_00429d78 = val; }
f32 av1_sd_002be900(void) { return av1_sg_f32_00429d78; }
u32 av1_sd_002d2be0(void) { return av1_sg_u32_0042ce30; }
u32 av1_sd_002dae10(void) { return av1_sg_u32_00427e98; }
u32 av1_sd_002db340(void) { return av1_sg_u32_0042a39c; }
u32 av1_sd_002db348(void) { return av1_sg_u32_00421624; }
u32 av1_sd_002f78c8(void) { return av1_sg_u32_0042ad60; }
void av1_sd_00334388(u8 val) { av1_sg_u8_0042b8a8 = val; }
f32 av1_sd_0034f4f0(void) { return av1_sg_f32_0042bb2c; }
void av1_sd_0034f51c(void) { av1_sg_u32_0042bb34 = 0; }
void av1_sd_0034fdd8(u32 val) { av1_sg_u32_0042bb38 = val; }
void av1_sd_003636e8(void) { av1_sg_u8_0042bfb0 = (u8)1; }
void av1_sd_00368228(u8 val) { av1_sg_u8_0042c1f4 = val; }
