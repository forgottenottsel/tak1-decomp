#include "ps2_types.h"

extern char * const av1_gp_00427268;
extern char * const av1_gp_004295a0;
extern char * const av1_gp_0042b080;
extern s32 av1_fn_00381438(const char *s);
extern s32 av1_fn_003821d0(char *str, const char *fmt, ...);
extern u8 av1_g_004019b0[];
extern u8 av1_g_00410140[];
extern u8 av1_g_00414618[];
extern void *av1_fn_0021d208(s32 a0);
extern void av1_fn_0021d2b8(void *a0);

void func_00209E58(u8 *a0, char *a1) {
    char *p;
    s32 len;

    for (p = a1; *p != '\0'; p++) {
        if (*p == '.') {
            *p = '\0';
            break;
        }
    }
    if (*(void **)(a0 + 0x18) != 0) {
        av1_fn_0021d2b8(*(void **)(a0 + 0x18));
    }
    len = av1_fn_00381438(a1);
    len += av1_fn_00381438(av1_gp_00427268);
    *(void **)(a0 + 0x18) = av1_fn_0021d208(len + 5);
    av1_fn_003821d0(*(char **)(a0 + 0x18), (const char *)&av1_g_004019b0[0], av1_gp_00427268, a1);
}
void func_00282B58(u8 *a0, char *a1) {
    char *p;
    s32 len;

    for (p = a1; *p != '\0'; p++) {
        if (*p == '.') {
            *p = '\0';
            break;
        }
    }
    if (*(void **)(a0 + 0x18) != 0) {
        av1_fn_0021d2b8(*(void **)(a0 + 0x18));
    }
    len = av1_fn_00381438(a1);
    len += av1_fn_00381438(av1_gp_004295a0);
    *(void **)(a0 + 0x18) = av1_fn_0021d208(len + 5);
    av1_fn_003821d0(*(char **)(a0 + 0x18), (const char *)&av1_g_00410140[0], av1_gp_004295a0, a1);
}
void func_002FDFB8(u8 *a0, char *a1) {
    char *p;
    s32 len;

    for (p = a1; *p != '\0'; p++) {
        if (*p == '.') {
            *p = '\0';
            break;
        }
    }
    if (*(void **)(a0 + 0x18) != 0) {
        av1_fn_0021d2b8(*(void **)(a0 + 0x18));
    }
    len = av1_fn_00381438(a1);
    len += av1_fn_00381438(av1_gp_0042b080);
    *(void **)(a0 + 0x18) = av1_fn_0021d208(len + 5);
    av1_fn_003821d0(*(char **)(a0 + 0x18), (const char *)&av1_g_00414618[0], av1_gp_0042b080, a1);
}
