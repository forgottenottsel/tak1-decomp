#include "ps2_types.h"

/* Byte-matched Avalanche v1 (Tak 1, SLUS-20519) leaf struct accessors and initializers. */

s32 av1_init_0010f198(s32 *p0) {p0[1000] = 5; return 0;}
s32 av1_get_0010fbc0(const s32 *p0) {return p0[2];}
s32 av1_get_0010fbc8(const s32 *p0) {return p0[3];}
void av1_set_0010ff00(s32 *p0) {p0[109] = p0[1];}
s32 av1_get_0010ffb8(const s32 *p0) {return p0[110];}
s32 av1_get_0012e910(const s32 *p0) {return p0[1397];}
f32 av1_init_0012f478(f32 *p0) {p0[24] = 1.0f; return 1.0f;}
u8 av1_get_00130c70(const u8 *p0) {return p0[432];}
void av1_set_001404a0(u8 *p0) {p0[74] = 1;}
s32 av1_deref1_null_s32_1092_184_00148620(const s32 *const *p) {
    const s32 *q = p[273];
    if (q == NULL) {
        return 0;
    }
    return q[46];
}
s32 * av1_init_0014c2b8(s32 *p0) {p0[2] = 0; return p0;}
s32 * av1_init_00152950(s32 *p0) {p0[0] = 0; return p0;}
u8 av1_get_00158440(const u8 *p0) {return p0[1880];}
void av1_set_00158550(s32 *p0) {p0[469] = 2;}
void av1_set_00158560(s32 *p0) {p0[469] = 8;}
void av1_deref_clr_u8_200_1672_0016b890(u8 *const *p) { u8 *q = p[50]; if (q != NULL) { q[1672] = 0; } }
s32 * av1_init_001939d0(s32 *p0) {
    p0[0] = 0;
    p0[1] = 0;
    p0[2] = 0;
    return p0;
}
f32 av1_get_001afe88(const f32 *p0) {return p0[94];}
f32 av1_get_001afee0(const f32 *p0) {return p0[95];}
void av1_set_001afee8(f32 *p0, f32 f0) {p0[82] = f0;}
f32 av1_get_001afef0(const f32 *p0) {return p0[96];}
void av1_set_001afef8(f32 *p0, f32 f0) {p0[89] = f0;}
void av1_set_001b1000(s32 *p0, s32 a1) {p0[4] = a1;}
void av1_set_001b5090(u8 *p0) {p0[192] = 1;}
u8 av1_deref_null_u8_816_8_001b9440(const u8 *const *p) { const u8 *q = p[204]; return (q != NULL) ? q[8] : 0U; }
void av1_deref_set_s32_816_0_001b9458(s32 *const *p, s32 v) { s32 *q = p[204]; if (q != NULL) { q[0] = v; } }
s32 av1_deref1_null_s32_816_4_001b94d0(const s32 *const *p) {
    const s32 *q = p[204];
    if (q == NULL) {
        return 0;
    }
    return q[1];
}
s32 av1_get_001be0c0(const u8 *p0) {return *(const s32 *)((*(const u8 *const *)((const u8 *)p0 + (796))) + (0));}
void av1_set_001be100(u8 *p0) {p0[15908] = 1;}
void av1_set_001c2620(u8 *p0, f32 f0) {*(f32 *)(p0 + (18180)) = f0; p0[18188] = 1;}
u8 * av1_init_001c2710(u8 *p0) {
    *(s32 *)(p0 + (0)) = 0;
    *(s32 *)(p0 + (4)) = 0;
    p0[8] = 0;
    p0[9] = 0;
    p0[10] = 0;
    return p0;
}
void av1_set_001c7368(u8 *p0) {p0[598] = 1;}
void av1_set_001d4e60(u8 *p0) {p0[296] = 1;}
f32 av1_init_001d6aa8(f32 *p0) {p0[85] = p0[56]; return p0[56];}
f32 av1_init_001dbed8(u8 *p0) {
    p0[340] = 1;
    *(f32 *)(p0 + (344)) = *(f32 *)(p0 + (360));
    return *(f32 *)(p0 + (360));
}
void av1_set_001dc450(u8 *p0) {*(u8 **)(p0 + (152)) = (p0 + (184));}
void av1_set_001e0c18(u8 *p0) {p0[248] = 0;}
void av1_set_001e1698(u8 *p0) {p0[872] = 1;}
void av1_set_001e5fb0(u8 *p0) {*(u8 **)(p0 + (792)) = (p0 + (800));}
void av1_set_001e62a8(u8 *p0) {*(u8 **)(p0 + (792)) = (p0 + (2912));}
void av1_set_001ecef8(u8 *p0) {*(s32 *)(p0 + (4080)) = 0; p0[4076] = 1;}
void av1_set_001f0910(u8 *p0) {p0[4696] = 1;}
s32 av1_init_001f1ca8(u8 *p0) {p0[4] = 0; return *(s32 *)(p0 + (12));}
s32 av1_get_001f5440(const u8 *p0) {return *(const s32 *)((*(const u8 *const *)(*(const u8 *const *)((const u8 *)p0 + (0)) + (17192))) + (184));}
s32 av1_deref2_null_s32_12_172_184_001f8960(const u8 *p) {
    const u8 *a = *(const u8 *const *)(p + 12);
    const u8 *b = *(const u8 *const *)(a + 172);
    if (b != NULL) {
        return *(const s32 *)(b + 184);
    }
    return 0;
}
void av1_set_001f8980(u8 *p0) {p0[260] = 1;}
void av1_set_001ffae0(u8 *p0) {(*(u8 *const *)((u8 *)p0 + (156)))[1415] = 1;}
void av1_set_00207838(u8 *p0) {p0[736] = 1;}
u8 * av1_init_00208028(u8 *p0) {*(s32 *)((*(u8 *const *)((u8 *)p0 + (0))) + (40)) = *(s32 *)(p0 + (12)); return (p0 + (116));}
s32 av1_deref2_null_s32_8_12_184_00208fe0(const u8 *p) {
    const u8 *a = *(const u8 *const *)(p + 8);
    const u8 *b = *(const u8 *const *)(a + 12);
    if (b != NULL) {
        return *(const s32 *)(b + 184);
    }
    return 0;
}
void av1_set_00209000(u8 *p0) {p0[192] = 1;}
s32 av1_get_0020c218(const s32 *p0) {return p0[2];}
s32 av1_get_0020c220(const s32 *p0) {return p0[1];}
s32 av1_get_0020d500(const s32 *p0) {return p0[668];}
void av1_set_0020de08(u8 *p0) {p0[8] = 0;}
s32 av1_get_0020dec8(const s32 *p0) {return p0[0];}
void av1_set_0020e240(u8 *p0) {p0[340] = 1;}
u8 av1_get_0020e2c8(const u8 *p0) {return p0[8];}
s32 av1_get_0020e320(const s32 *p0) {return p0[1249];}
s32 av1_get_0020e540(const s32 *p0) {return p0[3986];}
s32 av1_get_0020e940(const s32 *p0) {return p0[264];}
s32 av1_get_0020e9c8(const s32 *p0) {return p0[0];}
s32 av1_get_0020ea48(const s32 *p0) {return p0[264];}
void av1_set_0020f848(u8 *p0) {p0[644] = 0;}
void av1_set_002103f8(u8 *p0, const s32 *p1) {p0[0] = 1; *(s32 *)(p0 + (20)) = p1[0];}
void av1_set_002107b8(u8 *p0, const s32 *p1) {p0[0] = 1; *(s32 *)(p0 + (20)) = p1[0];}
void av1_set_00210870(u8 *p0, const s32 *p1) {p0[0] = 1; *(s32 *)(p0 + (20)) = p1[0];}
void av1_set_00210b28(u8 *p0, const s32 *p1) {p0[0] = 1; *(s32 *)(p0 + (20)) = p1[0];}
void av1_set_00210c98(u8 *p0, const u8 *p1) {p0[0] = 1; p0[20] = (u8)(p1[0]);}
void av1_set_002114e0(u8 *p0, const u8 *p1) {p0[0] = 1; p0[20] = (u8)(p1[0]);}
s16 av1_get_00212f10(const s16 *p0) {return p0[3];}
s16 av1_get_00212f18(const s16 *p0) {return p0[2];}
s32 av1_get_00216498(const s32 *p0) {return p0[0];}
void av1_set_002271f8(f32 *p0, f32 f0) {p0[35] = f0;}
void av1_set_0022f1e0(u8 *p0) {(*(u8 *const *)((u8 *)p0 + (40)))[17] = 1;}
s32 av1_get_0022f950(const s32 *p0) {return p0[17];}
s32 av1_get_0022f958(const s32 *p0) {return p0[16];}
s32 av1_get_0022f9e0(const s32 *p0) {return p0[17];}
s32 av1_get_0022fa38(const s32 *p0) {return p0[17];}
s32 av1_get_0022fa90(const s32 *p0) {return p0[17];}
s32 av1_get_0022fae8(const s32 *p0) {return p0[17];}
s32 av1_get_0022fb30(const s32 *p0) {return p0[16];}
s32 av1_get_0022fb78(const s32 *p0) {return p0[16];}
s32 av1_get_0022fbf0(const s32 *p0) {return p0[16];}
s32 av1_get_0022fc48(const s32 *p0) {return p0[16];}
s32 av1_get_0022fc90(const s32 *p0) {return p0[16];}
s32 av1_get_0022fcd8(const s32 *p0) {return p0[16];}
void av1_set_00248c98(s32 a0, s32 a1, s32 *p2) {
    (void)a0;
    p2[0] = a1;
    p2[1] = 0;
}
s32 * av1_init_0024c1a0(s32 *p0) {
    p0[0] = 0;
    p0[1] = 0;
    return p0;
}
void av1_set_00252aa0(u8 *p0, s32 a1, s32 a2) {
    *(s32 *)(p0 + (136)) = a1;
    p0[144] = 1;
    *(s32 *)(p0 + (140)) = a2;
    p0[132] = 0;
}
s32 av1_get_00253ce8(const s32 *p0) {return p0[12];}
s32 * av1_init_0025d278(s32 *p0) {p0[0] = 0; return p0;}
void av1_set_0025d340(u8 *p0) {(*(u8 *const *)((u8 *)p0 + (0)))[92] = 1;}
s32 * av1_init_0026c540(s32 *p0) {p0[0] = 0; return p0;}
s32 * av1_init_00272918(s32 *p0) {
    p0[0] = 0;
    p0[1] = 0;
    return p0;
}
u8 * av1_init_00272a58(u8 *p0) {
    *(s32 *)(p0 + (4)) = 0;
    *(s32 *)(p0 + (0)) = 0;
    p0[8] = 0;
    *(s32 *)(p0 + (12)) = 0;
    return p0;
}
s32 * av1_init_00282908(s32 *p0) {p0[5] = 0; return p0;}
s32 * av1_init_00282968(s32 *p0) {p0[5] = 0; return p0;}
void av1_set_00283960(s32 a0, u8 *p1) {(void)a0; (*(u8 *const *)((u8 *)p1 + (148)))[32] = 0;}
u8 * av1_init_002866f8(u8 *p0) {
    *(s32 *)(p0 + (0)) = 0;
    p0[4] = 1;
    *(s32 *)(p0 + (12)) = 0;
    *(s32 *)(p0 + (16)) = 0;
    p0[5] = 0;
    *(s32 *)(p0 + (20)) = 0;
    *(s32 *)(p0 + (24)) = 0;
    return p0;
}
s32 av1_get_00286af8(const s32 *p0) {return p0[2];}
s32 * av1_init_002870d8(s32 *p0) {p0[0] = 0; return p0;}
void av1_null_clr_s32_0_00288560(s32 *p) { if (p != NULL) { p[0] = 0; } }
s32 av1_get_002889e8(const s32 *p0) {return p0[3];}
void av1_math_00289418(u8 *p0, s32 a1) {*(s32 *)(p0 + (360)) = *(s32 *)(((p0 + (((s32)(a1) << 2)))) + (364));}
void av1_math_00289468(u8 *p0, s32 a1) {*(s32 *)(((p0 + (((s32)(a1) << 2)))) + (364)) = 0;}
s32 * av1_init_00298290(s32 *p0) {
    p0[0] = 0;
    p0[1] = 0;
    p0[2] = 0;
    return p0;
}
u8 * av1_init_002982a8(u8 *p0) {
    *(s32 *)(p0 + (0)) = 0;
    *(s32 *)(p0 + (4)) = 0;
    *(s32 *)(p0 + (8)) = 0;
    p0[12] = 0;
    *(s32 *)(p0 + (24)) = 0;
    return p0;
}
void av1_set_00298ce0(u8 *p0, u8 *p1) {
    *(u8 **)(p1 + (8)) = *(u8 *const *)((u8 *)p0 + (4));
    *(u8 **)(p0 + (4)) = p1;
    *(u8 **)(p1 + (12)) = p0;
}
u8 * av1_init_002a1468(u8 *p0) {p0[20] = 0; return p0;}
s32 * av1_init_002b5250(s32 *p0) {
    p0[17] = 0;
    p0[18] = 0;
    p0[19] = 0;
    p0[33] = 0;
    p0[34] = 0;
    p0[35] = 0;
    p0[36] = 0;
    p0[37] = 0;
    p0[38] = 0;
    p0[39] = 0;
    return p0;
}
void av1_set_002b80d0(s32 *p0) {p0[1] = p0[0];}
void av1_set_002b80e0(s32 *p0) {p0[0] = p0[1];}
u8 *av1_ptr_off_if_nz_002bfd10(u8 *p) { if (p == NULL) { return NULL; } return p + (64); }
u16 av1_get_002c15b0(const u16 *p0) {return p0[4];}
u16 av1_get_002c1690(const u16 *p0) {return p0[0];}
void av1_set_002c1a00(u16 *p0) {p0[0] = 0;}
s32 * av1_init_002c36f8(s32 *p0) {
    p0[0] = 0;
    p0[2] = 0;
    p0[1] = 0;
    return p0;
}
s32 * av1_init_002c5940(s32 *p0) {p0[0] = 0; return p0;}
void av1_set_002c6af8(u8 *p0, u8 *p1) {
    *(u8 **)(p1 + (0)) = p0;
    *(u8 **)(p1 + (4)) = *(u8 *const *)((u8 *)p0 + (4));
    *(u8 **)(p0 + (4)) = p1;
}
s32 * av1_init_002c6c50(s32 *p0) {p0[0] = 0; return p0;}
f32 av1_get_002d27d0(const f32 *p0) {return p0[2];}
void av1_set_002d7fb0(s32 a0, s32 *p1) {(void)a0; p1[0] = 0;}
void av1_set_002d84e8(u8 *p0) {p0[0] = 1;}
s32 av1_get_002d8ef0(const s32 *p0) {return p0[4];}
s32 av1_get_002db1b8(const s32 *p0) {return p0[1];}
s32 av1_init_002db220(s32 a0, s32 *p1, s32 *p2) {
    (void)a0;
    p1[0] = 0;
    p2[0] = 0;
    return 0;
}
s32 av1_init_002db230(s32 a0, s32 a1, s32 *p2, s32 *p3) {
    (void)a0;
    (void)a1;
    p2[0] = 0;
    p3[0] = 0;
    return 0;
}
s32 av1_init_002db240(s32 a0, s32 *p1) {
    (void)a0;
    p1[0] = 0;
    return 0;
}
s32 av1_init_002db250(s32 a0, s32 a1, s32 *p2) {
    (void)a0;
    (void)a1;
    p2[0] = 0;
    return 0;
}
s32 * av1_init_002db400(s32 *p0) {
    p0[0] = 0;
    p0[1] = 0;
    p0[2] = 0;
    return p0;
}
u8 av1_get_002dc148(const u8 *p0) {return (*(const u8 *const *)(*(const u8 *const *)(*(const u8 *const *)((const u8 *)p0 + (12)) + (64)) + (216)))[200];}
f32 av1_init_002dd8e0(u8 *p0) {
    p0[296] = 1;
    *(f32 *)(p0 + (288)) = *(f32 *)(p0 + (292));
    return *(f32 *)(p0 + (292));
}
s32 * av1_init_002df5c0(s32 *p0) {p0[0] = 0; return p0;}
s32 * av1_init_002f44b0(s32 *p0) {p0[0] = 0; return p0;}
s32 av1_get_002f78b8(const s32 *p0) {return p0[96];}
s32 av1_get_002f7ae0(const s32 *p0) {return p0[0];}
s32 av1_get_002f7f98(const s32 *p0) {return p0[2];}
void av1_set_00304af8(u8 *p0) {(*(u8 *const *)((u8 *)p0 + (200)))[644] = 1;}
void av1_set_00304bb8(u8 *p0) {(*(u8 *const *)((u8 *)p0 + (200)))[645] = 0;}
void av1_set_0030b988(u8 *p0, s32 a1) {
    *(s32 *)(p0 + (0)) = a1;
    p0[9] = 1;
    p0[8] = 0;
}
void av1_set_00321b20(f32 *p0, f32 f0) {p0[4] = f0;}
void av1_set_0032a688(u8 *p0, f32 f0) {*(f32 *)((*(u8 *const *)((u8 *)p0 + (164))) + (140)) = f0;}
f32 av1_get_0032a698(const u8 *p0) {return *(const f32 *)((*(const u8 *const *)((const u8 *)p0 + (164))) + (140));}
s32 av1_get_0032f9e0(const s32 *p0) {return p0[247];}
u8 av1_get_0032fa00(const u8 *p0) {return p0[648];}
s32 av1_get_0032fd60(const s32 *p0) {return p0[155];}
void av1_set_0032fdb0(f32 *p0, f32 f0) {p0[7] = f0;}
void av1_set_0032fdb8(f32 *p0, f32 f0) {p0[8] = f0;}
u8 av1_get_0032fe20(const u8 *p0) {return p0[1313];}
u8 av1_get_0032fe40(const u8 *p0) {return p0[1381];}
u8 * av1_init_00334220(u8 *p0, f32 f0, f32 f1) {
    *(f32 *)(p0 + (8)) = f0;
    *(f32 *)(p0 + (12)) = f1;
    *(s32 *)(p0 + (0)) = 0;
    *(s32 *)(p0 + (4)) = 0;
    return p0;
}
s8 av1_get_00334630(const s8 *p0) {return p0[19];}
s8 av1_get_00334640(const s8 *p0) {return p0[18];}
void av1_set_00334ad8(f32 *p0, f32 f0) {p0[2] = f0;}
f32 av1_get_00334eb0(const f32 *p0) {return p0[0];}
f32 av1_get_003355c8(const f32 *p0) {return p0[4105];}
f32 av1_get_003355d0(const f32 *p0) {return p0[4109];}
void av1_set_00335720(u8 *p0) {p0[432] = 1;}
u8 av1_get_00335748(const u8 *p0) {return p0[432];}
s32 av1_get_00335bd0(const s32 *p0) {return p0[542];}
void av1_set_00336f78(s32 *p0) {p0[33] = p0[34];}
s32 av1_get_00337560(const s32 *p0) {return p0[35];}
s32 av1_get_003375c0(const s32 *p0) {return p0[37];}
s32 av1_get_003378e8(const s32 *p0) {return p0[284];}
s32 av1_get_00339898(const s32 *p0) {return p0[0];}
s32 av1_get_003398a0(const s32 *p0) {return p0[2];}
s32 av1_get_003398a8(const s32 *p0) {return p0[3];}
s32 av1_get_003398b0(const s32 *p0) {return p0[1];}
s32 av1_get_0033a600(const s32 *p0) {return p0[7135];}
u8 av1_get_0033b3e0(const u8 *p0) {return p0[432];}
void av1_set_0033b5c0(s32 *p0, s32 a1) {p0[5] = a1;}
s32 av1_get_0033b5c8(const s32 *p0) {return p0[5];}
void av1_set_003403a0(f32 *p0, f32 f0) {p0[11] = f0;}
void av1_set_003403a8(f32 *p0, f32 f0) {p0[12] = f0;}
void av1_set_003403e8(f32 *p0, f32 f0) {p0[19] = f0;}
void av1_copy_vec4_if_nz_00340498(f32 *dst, const f32 *src) { if (src != NULL) { dst[20] = src[20]; dst[21] = src[21]; dst[22] = src[22]; dst[23] = src[23]; } }
void av1_set_00340610(f32 *p0, f32 f0) {p0[20] = f0;}
void av1_set_00340e98(u8 *p0) {p0[276] = 1;}
void av1_set_00340f80(u8 *p0) {p0[280] = 1;}
f32 av1_get_00341100(const f32 *p0) {return p0[20];}
s32 av1_deref_null_s32_372_0_00341108(const s32 *const *p) { const s32 *q = p[93]; return (q != NULL) ? q[0] : 0; }
f32 av1_get_00341120(const f32 *p0) {return p0[11];}
f32 av1_get_00341128(const f32 *p0) {return p0[12];}
s32 av1_get_00342e48(const s32 *p0) {return p0[1140];}
s32 av1_get_003436a0(const s32 *p0) {return p0[1];}
s32 av1_get_00345148(const s32 *p0) {return p0[126];}
void av1_set_00345150(u8 *p0) {p0[484] = 1;}
s32 av1_get_00345168(const s32 *p0) {return p0[108];}
void av1_set_00345770(f32 *p0, f32 f0) {p0[112] = f0;}
void av1_set_003457e0(f32 *p0, f32 f0) {p0[114] = f0;}
void av1_set_003457e8(f32 *p0, f32 f0) {p0[116] = f0;}
f32 av1_get_003457f0(const f32 *p0) {return p0[116];}
f32 av1_get_003457f8(const f32 *p0) {return p0[113];}
void av1_set_00345800(f32 *p0, f32 f0) {p0[117] = f0;}
f32 av1_get_00345808(const f32 *p0) {return p0[117];}
void av1_set_00345810(f32 *p0, f32 f0) {p0[115] = f0;}
f32 av1_get_00345818(const f32 *p0) {return p0[115];}
s32 av1_get_00345c78(const s32 *p0) {return p0[1];}
u8 av1_get_00345cd8(const u8 *p0) {return p0[0];}
f32 av1_get_00348028(const f32 *p0) {return p0[13];}
f32 av1_get_00348030(const f32 *p0) {return p0[14];}
f32 av1_get_00348038(const f32 *p0) {return p0[21];}
f32 av1_get_00348040(const f32 *p0) {return p0[22];}
f32 av1_get_00348048(const f32 *p0) {return p0[23];}
void av1_set_00348148(s32 *p0, s32 a1) {p0[350] = a1;}
f32 av1_get_003499a0(const f32 *p0) {return p0[18];}
f32 av1_get_00349a50(const f32 *p0) {return p0[68];}
s32 av1_get_0034c200(const u8 *p0) {return *(const s32 *)((*(const u8 *const *)((const u8 *)p0 + (4))) + (12));}
s32 av1_get_0034c228(const u8 *p0) {return *(const s32 *)((*(const u8 *const *)((const u8 *)p0 + (8))) + (8));}
s32 av1_get_0034cdb8(const s32 *p0) {return p0[2];}
s32 av1_get_0034d180(const u8 *p0) {return *(const s32 *)((*(const u8 *const *)((const u8 *)p0 + (0))) + (4));}
s32 av1_get_0034d378(const s32 *p0) {return p0[3];}
s32 av1_init_0034de08(s32 *p0, s32 a1) {p0[0] = a1; return 1;}
s32 * av1_init_0034eda8(s32 *p0) {
    p0[1] = 0;
    p0[0] = -1;
    p0[2] = 0;
    return p0;
}
u8 * av1_init_0034f2e8(u8 *p0) {
    *(s32 *)(p0 + (4)) = 0;
    *(s32 *)(p0 + (0)) = 0;
    p0[8] = 0;
    *(s32 *)(p0 + (12)) = 0;
    return p0;
}
f32 av1_get_0034fec0(const f32 *p0) {return p0[0];}
f32 av1_get_0034fec8(const f32 *p0) {return p0[1];}
void av1_set_0034fed0(s32 *p0, s32 a1) {p0[8] = a1;}
void av1_set_00350048(s32 *p0) {p0[28] = 0;}
void av1_set_00350050(s32 *p0, s32 a1) {p0[48] = a1;}
f32 av1_get_00350750(const f32 *p0) {return p0[11];}
f32 av1_get_00350758(const f32 *p0) {return p0[12];}
void av1_set_00351a88(u8 *p0) {p0[556] = 1;}
void av1_set_00351a98(u8 *p0) {p0[556] = 0;}
s32 av1_get_003534d0(const s32 *p0) {return p0[0];}
s32 av1_get_003535c0(const s32 *p0) {return p0[0];}
s32 av1_get_003535c8(const s32 *p0) {return p0[1];}
s32 av1_get_003535d0(const u8 *p0) {return *(const s32 *)((*(const u8 *const *)((const u8 *)p0 + (4))) + (0));}
s32 av1_get_00353770(const s32 *p0) {return p0[9];}
s32 av1_get_00353778(const s32 *p0) {return p0[8];}
void av1_set_003538e0(s32 *p0, s32 a1) {p0[17] = a1;}
s32 av1_get_003538e8(const s32 *p0) {return p0[17];}
u8 av1_get_00353a80(const u8 *p0) {return p0[64];}
u8 av1_get_00353a88(const u8 *p0) {return p0[12];}
u8 av1_get_00353a90(const u8 *p0) {return p0[13];}
s32 av1_get_00353ce8(const s32 *p0) {return p0[16];}
s32 av1_get_00353ed0(const s32 *p0) {return p0[22];}
s32 av1_get_003556e8(const s32 *p0) {return p0[0];}
u8 av1_get_003560a0(const u8 *p0) {return p0[36];}
void av1_set_003560e0(f32 *p0, f32 f0) {p0[1] = f0;}
void av1_set_00362330(s32 *p0, s32 a1) {p0[0] = a1;}
u8 av1_get_00362d40(const u8 *p0) {return p0[32];}
f32 av1_get_00362d48(const f32 *p0) {return p0[9];}
s32 av1_get_00362d50(const s32 *p0) {return p0[10];}
s32 av1_get_00362d58(const s32 *p0) {return p0[11];}
f32 av1_get_00362d60(const f32 *p0) {return p0[12];}
f32 av1_get_00362d68(const f32 *p0) {return p0[13];}
s32 av1_get_00363668(const s32 *p0) {return p0[1];}
s32 av1_get_003637d8(const s32 *p0) {return p0[2];}
const u8 * av1_get_003637e0(const u8 *p0) {return ((*(const s32 *)((*(const u8 *const *)((const u8 *)p0 + (0))) + (-8)) != 0) ? (*(const u8 *const *)((const u8 *)p0 + (0))) : NULL);}
const u8 * av1_get_003637f0(const u8 *p0) {return ((*(const s32 *)((*(const u8 *const *)((const u8 *)p0 + (4))) + (-8)) != 0) ? (*(const u8 *const *)((const u8 *)p0 + (4))) : NULL);}
s32 av1_get_00363d58(const s32 *p0) {return p0[2];}
s32 av1_get_003644a8(const s32 *p0) {return p0[1];}
s32 av1_get_00365dc8(const u8 *p0) {return *(const s32 *)((*(const u8 *const *)((const u8 *)p0 + (32))) + (4));}
s32 av1_get_00365e28(const s32 *p0) {return p0[10];}
s32 * av1_init_00368800(s32 *p0) {
    p0[0] = 0;
    p0[1] = 0;
    p0[2] = 0;
    return p0;
}
s32 av1_get_0036f940(const u8 *p0) {return *(const s32 *)((*(const u8 *const *)((const u8 *)p0 + (64))) + (0));}
void av1_set_0036fae8(s32 *p0) {p0[3] = p0[2];}
void av1_set_0036faf8(s32 *p0) {p0[2] = p0[3];}
s32 av1_get_00377800(const s32 *p0) {return p0[3];}
s32 * av1_init_00377fa0(s32 *p0, s32 a1) {
    p0[0] = a1;
    p0[1] = 0;
    p0[2] = 0;
    p0[3] = 0;
    return p0;
}
s32 * av1_init_0037c510(s32 *p0, s32 a1, s32 a2, s32 a3, s32 a4) {
    p0[0] = a4;
    p0[1] = a3;
    p0[2] = a1;
    p0[3] = a2;
    return p0;
}
void av1_set_0038d2d8(const s32 *p0, s32 *p1) {p1[2] = p0[4];}
void av1_set_0039abb0(s32 *p0, const s32 *p1) {p0[0] = p1[0];}
