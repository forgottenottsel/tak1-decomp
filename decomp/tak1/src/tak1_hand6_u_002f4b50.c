#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002c6370(s32 self, s32 key, s32 len);
extern s32 av1_fn_002c6d98(s32 file, s32 buf, s32 size);
extern s32 av1_fn_002f4ea8(s32 self, s32 s);
extern s32 av1_fn_00381438(s32 s);
extern s32 av1_fn_003821d0(s32 str, const char *fmt, ...);
extern s32 av1_fn_00385298(s32 s1, s32 s2);
extern void av1_fn_002c6c60(s32 file, s32 path);
extern u8 av1_g_00413d60[];
extern u8 av1_g_00413d98[];
extern s32 av1_fn_0021d208(s32 size);
extern s32 av1_fn_0028b3c0(s32 list);
extern s32 av1_fn_0028b3e0(s32 list, s32 i);
extern void av1_fn_002c6c90(s32 file, s32 mode);
extern void av1_fn_002c6d70(s32 file);
extern void av1_fn_002d8620(s32 msg);
extern void av1_fn_002f4aa8(s32 self);
extern s32 av1_fn_002f4e68(s32 self, s32 line);
extern s32 av1_fn_002f4f10(s32 self, s32 s, s32 len, s32 a3, s32 t0);

#define S32AT(o, off) (*(s32 *)PS2_PTR((o) + (off)))
#define U8AT(o, off) (*(u8 *)PS2_PTR((o) + (off)))

typedef struct {
    s32 handle;
    s32 pad[3];
} H2File;

void func_002F4B50(s32 self, s32 list, s32 path) {
    char msg[0x80];
    char line[0x100];
    H2File file;
    s32 n, cnt, len;
    if (S32AT(self, 0xc) != 0) {
        av1_fn_002d8620(PS2_ADDR(av1_g_00413d60));
        return;
    }
    if (path == 0 || *(s8 *)PS2_PTR(path) == 0) {
        av1_fn_003821d0(PS2_ADDR(msg), (const char *)av1_g_00413d98);
        av1_fn_002d8620(PS2_ADDR(msg));
    }
    n = list ? av1_fn_0028b3c0(list) : 0;
    cnt = n;
    av1_fn_002c6c60(PS2_ADDR(&file), path);
    if (file.handle) {
        while (av1_fn_002c6d98(PS2_ADDR(&file), PS2_ADDR(line), 0x100) > 0) {
            s32 i;
            av1_fn_002f4e68(self, PS2_ADDR(line));
            for (i = 0; i < n; i++)
                if (av1_fn_00385298(PS2_ADDR(line), av1_fn_0028b3e0(list, i)) == 0) break;
            if (i >= n) cnt++;
        }
    }
    if (cnt <= 0 || (S32AT(self, 0xc) = av1_fn_0021d208(cnt * 0xc)) == 0) {
        av1_fn_002c6c90(PS2_ADDR(&file), 2);
        return;
    }
    S32AT(self, 0) = 0;
    S32AT(self, 8) = 0;
    if (n > 0) {
        do {
            s32 s = av1_fn_0028b3e0(list, S32AT(self, 0));
            if (!(S32AT(self, 0) < cnt) || !av1_fn_002f4f10(self, s, av1_fn_00381438(s), 1, 2)) {
                av1_fn_002f4aa8(self);
                av1_fn_002c6c90(PS2_ADDR(&file), 2);
                return;
            }
        } while (S32AT(self, 0) < n);
    }
    if (file.handle) {
        av1_fn_002c6d70(PS2_ADDR(&file));
        while ((len = av1_fn_002c6d98(PS2_ADDR(&file), PS2_ADDR(line), 0x100)) > 0) {
            s32 v = av1_fn_002f4ea8(self, av1_fn_002f4e68(self, PS2_ADDR(line)));
            s32 idx = av1_fn_002c6370(self, PS2_ADDR(line), -1);
            if (idx < 0) {
                if (!(S32AT(self, 0) < cnt) || !av1_fn_002f4f10(self, PS2_ADDR(line), len, 0, v)) {
                    av1_fn_002f4aa8(self);
                    av1_fn_002c6c90(PS2_ADDR(&file), 2);
                    return;
                }
            } else if (v == 0) {
                if (U8AT(S32AT(self, 0xc) + idx * 0xc, 8)) S32AT(self, 8)--;
                U8AT(S32AT(self, 0xc) + idx * 0xc, 8) = 0;
                U8AT(S32AT(self, 0xc) + idx * 0xc, 9) = 1;
            } else if (v == 1) {
                if (!U8AT(S32AT(self, 0xc) + idx * 0xc, 8)) S32AT(self, 8)++;
                U8AT(S32AT(self, 0xc) + idx * 0xc, 8) = v;
                U8AT(S32AT(self, 0xc) + idx * 0xc, 9) = v;
            }
        }
    }
    av1_fn_002c6c90(PS2_ADDR(&file), 2);
}
