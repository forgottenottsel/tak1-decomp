#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Byte-Matched C++ Deleting Destructors & 2-Const Wrappers. */

extern s32 av1_dc_00106030_r2iu(s32 a0, u32 a1);
extern s32 av1_dc_001061c0_r2iu(s32 a0, u32 a1);
extern s32 av1_dc_001232b0_r4i(void *a0, void *a1, void *a2, s32 a3);
extern s32 av1_dc_0020a890_r2iu(s32 a0, u32 a1);
extern void av1_dc_0021d2b8_del(void *p);
extern s32 av1_dc_0022a0e8_r2iu(s32 a0, u32 a1);
extern s32 av1_dc_0024cd10_r2iu(s32 a0, u32 a1);
extern s32 av1_dc_0025d558_r2iu(s32 a0, u32 a1);
extern s32 av1_dc_002835e8_r2iu(s32 a0, u32 a1);
extern s32 av1_dc_002877f0_r2iu(s32 a0, u32 a1);
extern s32 av1_dc_002885a8_r2iu(s32 a0, u32 a1);
extern s32 av1_dc_002aced8_r2ii(s32 a0, s32 a1);
extern s32 av1_dc_002c28f0_r2iu(s32 a0, u32 a1);
extern s32 av1_dc_002cdc58_r2iu(s32 a0, u32 a1);
extern s32 av1_dc_002d6528_r2iu(s32 a0, u32 a1);
extern s32 av1_dc_002db040_r2iu(s32 a0, u32 a1);
extern s32 av1_dc_002f5560_r2iu(s32 a0, u32 a1);
extern s32 av1_dc_002fe938_r2iu(s32 a0, u32 a1);
extern s32 av1_dc_0032f840_r2iu(s32 a0, u32 a1);
extern s32 av1_dc_003341d0_r2iu(s32 a0, u32 a1);
extern s32 av1_dc_00347fb8_r2iu(s32 a0, u32 a1);
extern s32 av1_dc_00355ef0_r2iu(s32 a0, u32 a1);
extern s32 av1_dc_00364038_r2iu(s32 a0, u32 a1);

void av1_dt_00105fe8(void *self, u32 flags) { if ((flags & 1U) != 0U) { av1_dc_0021d2b8_del(self); } }
s32 av1_dt_00106178(void) { return av1_dc_00106030_r2iu(1, 65535U); }
s32 av1_dt_00106198(void) { return av1_dc_00106030_r2iu(0, 65535U); }
s32 av1_dt_00107fb8(void) { return av1_dc_001061c0_r2iu(1, 65535U); }
s32 av1_dt_001233c8(void *a0, void *a1, void *a2) { return av1_dc_001232b0_r4i(a0, a1, a2, 1); }
void av1_dt_00123fa0(void *self, u32 flags) { if ((flags & 1U) != 0U) { av1_dc_0021d2b8_del(self); } }
void av1_dt_001242c0(void *self, u32 flags) { if ((flags & 1U) != 0U) { av1_dc_0021d2b8_del(self); } }
void av1_dt_001537e0(void *self, u32 flags) { if ((flags & 1U) != 0U) { av1_dc_0021d2b8_del(self); } }
s32 av1_dt_0017e368(void) { return av1_dc_002aced8_r2ii(0, 0); }
s32 av1_dt_00212490(void) { return av1_dc_0020a890_r2iu(1, 65535U); }
s32 av1_dt_002124b0(void) { return av1_dc_0020a890_r2iu(0, 65535U); }
s32 av1_dt_0022a3f8(void) { return av1_dc_0022a0e8_r2iu(1, 65535U); }
void av1_dt_00245d18(void *self, u32 flags) { if ((flags & 1U) != 0U) { av1_dc_0021d2b8_del(self); } }
s32 av1_dt_0024cdc8(void) { return av1_dc_0024cd10_r2iu(1, 65535U); }
void av1_dt_00252c30(void *self, u32 flags) { if ((flags & 1U) != 0U) { av1_dc_0021d2b8_del(self); } }
s32 av1_dt_0025d7e0(void) { return av1_dc_0025d558_r2iu(1, 65535U); }
void av1_dt_0026f968(void *self, u32 flags) { if ((flags & 1U) != 0U) { av1_dc_0021d2b8_del(self); } }
void av1_dt_002812d0(void *self, u32 flags) { if ((flags & 1U) != 0U) { av1_dc_0021d2b8_del(self); } }
void av1_dt_00282428(void *self, u32 flags) { if ((flags & 1U) != 0U) { av1_dc_0021d2b8_del(self); } }
s32 av1_dt_002850f8(void) { return av1_dc_002835e8_r2iu(1, 65535U); }
s32 av1_dt_00285118(void) { return av1_dc_002835e8_r2iu(0, 65535U); }
s32 av1_dt_00287890(void) { return av1_dc_002877f0_r2iu(1, 65535U); }
s32 av1_dt_002885e8(void) { return av1_dc_002885a8_r2iu(1, 65535U); }
s32 av1_dt_00288608(void) { return av1_dc_002885a8_r2iu(0, 65535U); }
void av1_dt_0028f398(void *self, u32 flags) { if ((flags & 1U) != 0U) { av1_dc_0021d2b8_del(self); } }
void av1_dt_002b80a0(void *self, u32 flags) { if ((flags & 1U) != 0U) { av1_dc_0021d2b8_del(self); } }
s32 av1_dt_002c2f60(void) { return av1_dc_002c28f0_r2iu(1, 65535U); }
s32 av1_dt_002c2f80(void) { return av1_dc_002c28f0_r2iu(0, 65535U); }
void av1_dt_002c3710(void *self, u32 flags) { if ((flags & 1U) != 0U) { av1_dc_0021d2b8_del(self); } }
s32 av1_dt_002cdd40(void) { return av1_dc_002cdc58_r2iu(1, 65535U); }
s32 av1_dt_002cdd60(void) { return av1_dc_002cdc58_r2iu(0, 65535U); }
s32 av1_dt_002d6578(void) { return av1_dc_002d6528_r2iu(1, 65535U); }
s32 av1_dt_002db3c0(void) { return av1_dc_002db040_r2iu(1, 65535U); }
s32 av1_dt_002db3e0(void) { return av1_dc_002db040_r2iu(0, 65535U); }
s32 av1_dt_002f8b00(void) { return av1_dc_002f5560_r2iu(1, 65535U); }
s32 av1_dt_002fec38(void) { return av1_dc_002fe938_r2iu(1, 65535U); }
s32 av1_dt_002fec58(void) { return av1_dc_002fe938_r2iu(0, 65535U); }
void av1_dt_0030b688(void *self, u32 flags) { if ((flags & 1U) != 0U) { av1_dc_0021d2b8_del(self); } }
s32 av1_dt_00330338(void) { return av1_dc_0032f840_r2iu(1, 65535U); }
s32 av1_dt_00330358(void) { return av1_dc_0032f840_r2iu(0, 65535U); }
s32 av1_dt_00334200(void) { return av1_dc_003341d0_r2iu(1, 65535U); }
s32 av1_dt_003484f0(void) { return av1_dc_00347fb8_r2iu(1, 65535U); }
s32 av1_dt_00348510(void) { return av1_dc_00347fb8_r2iu(0, 65535U); }
s32 av1_dt_00356368(void) { return av1_dc_00355ef0_r2iu(1, 65535U); }
void av1_dt_00363060(void *self, u32 flags) { if ((flags & 1U) != 0U) { av1_dc_0021d2b8_del(self); } }
s32 av1_dt_003640a8(void) { return av1_dc_00364038_r2iu(1, 65535U); }
s32 av1_dt_003640c8(void) { return av1_dc_00364038_r2iu(0, 65535U); }
void av1_dt_00368818(void *self, u32 flags) { if ((flags & 1U) != 0U) { av1_dc_0021d2b8_del(self); } }
