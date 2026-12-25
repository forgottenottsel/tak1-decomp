#include "ps2_types.h"

/* Command packet that reads pixels back from video memory. */
typedef struct {
    u64 words[14];
} StoreImage;

typedef struct {
    s32 width, height;
    u8 pad_08[0x40];
    u32 bits_per_pixel; /* 0x48 */
} Display;

#define DISPLAY ((const Display *)(const void *)av1_g_003e5700)

enum { PIXELS_32 = 0, PIXELS_24 = 1, PIXELS_16 = 10 };
enum { WRITE_CREATE_TRUNCATE = 0x602 };

extern s32 av1_g_0042a900;    /* set when running without a host computer */
extern u8 av1_g_003e5700[];   /* DISPLAY */
extern s32 av1_gp_00428a18;   /* number of the next screenshot */
extern u64 av1_g_0040f210[];
extern u64 av1_g_0040f228[]; /* path on the host, path in the game's own files */
extern u8 av1_g_00428a20[];
extern u8 av1_g_00428a28[]; /* number format, extension */
extern u8 av1_g_0040f240[];
extern u8 av1_g_00428a30[];
extern u8 av1_g_00428a40[];
extern u8 av1_g_00428a50[];

extern s32 av1_fn_00381438(const void *text);
extern s32 av1_fn_003821d0(void *out, const void *format, ...);
extern void av1_fn_00380ef8(void *to, const void *from);
extern void av1_fn_00381fe8(const void *format, ...);
extern void av1_fn_002174f0(const void *format, ...);
extern s32 av1_fn_0038f020(const void *path, s32 mode);
extern s32 av1_fn_0021aa70(const void *path, void *size, s32 mode);
extern void *av1_fn_00383240(s32 size);
extern void av1_fn_00383290(void *block);
extern void av1_fn_0036c0b0(void *packet, s16 base, s16 width, s16 format, s16 x, s16 y, s16 w, s16 h);
extern void av1_fn_0038b6e0(s32 mode);
extern void av1_fn_0036c1f0(void *packet, void *pixels);
extern s32 av1_fn_0036a870(s32 mode, s32 timeout);
extern s32 av1_fn_0038f698(s32 file, const void *data, s32 size);
extern s32 av1_fn_0021b0d0(s32 file, const void *data, s32 size, void *written);
extern s32 av1_fn_0038f2a8(s32 file);
extern s32 av1_fn_0021b238(s32 file, void *written);

/* Writes the screen to a numbered .ppm picture, on the host computer if there is one. */
void func_0024EF98(void) {
    u8 path[0x80];
    StoreImage packet;
    u8 header[0x40];
    s32 written;
    s32 host_file, on_host, file;
    u8 *pixels, *rgb;
    s32 width = DISPLAY->width;
    s32 height = DISPLAY->height;
    s32 x, y;

    on_host = av1_g_0042a900 == 0;
    if (on_host) __builtin_memcpy(path, av1_g_0040f210, 24);
    else __builtin_memcpy(path, av1_g_0040f228, 19);
    av1_fn_003821d0(path + av1_fn_00381438(path), av1_g_00428a20, av1_gp_00428a18++);
    av1_fn_00380ef8(path, av1_g_00428a28);
    if (on_host) av1_fn_00381fe8(av1_g_0040f240, path);
    else av1_fn_002174f0(av1_g_0040f240, path);
    host_file = av1_fn_0038f020(path, WRITE_CREATE_TRUNCATE);
    file = av1_fn_0021aa70(path, &written, 1);
    if (host_file >= 0 || file) {
        const u8 *from;
        u8 *to;

        pixels = (u8 *)av1_fn_00383240(width * height * 4);
        rgb = (u8 *)av1_fn_00383240(width * height * 3);
        switch (DISPLAY->bits_per_pixel) {
        case 24:
            av1_fn_0036c0b0(&packet, 0, width / 64, PIXELS_24, 0, 0, width, height);
            av1_fn_0038b6e0(0);
            av1_fn_0036c1f0(&packet, pixels);
            av1_fn_0036a870(0, 0);
            to = rgb;
            from = pixels;
            for (y = 0; y < height; y++) {
                for (x = 0; x < width; x++) {
                    to[0] = from[0];
                    to[1] = from[1];
                    to[2] = from[2];
                    from += 4;
                    to += 3;
                }
            }
            break;
        case 32:
            av1_fn_0036c0b0(&packet, 0, width / 64, PIXELS_32, 0, 0, width, height);
            av1_fn_0038b6e0(0);
            av1_fn_0036c1f0(&packet, pixels);
            av1_fn_0036a870(0, 0);
            to = rgb;
            from = pixels;
            for (y = 0; y < height; y++) {
                for (x = 0; x < width; x++) {
                    to[0] = from[0];
                    to[1] = from[1];
                    to[2] = from[2];
                    from += 4;
                    to += 3;
                }
            }
            break;
        case 16:
            av1_fn_0036c0b0(&packet, 0, width / 64, PIXELS_16, 0, 0, width, height);
            av1_fn_0038b6e0(0);
            av1_fn_0036c1f0(&packet, pixels);
            av1_fn_0036a870(0, 0);
            to = rgb;
            from = pixels;
            for (y = 0; y < height; y++) {
                for (x = 0; x < width; x++) {
                    to[0] = (*(const u16 *)(const void *)from << 3) & 0xf8;
                    to[1] = (*(const u16 *)(const void *)from >> 2) & 0xf8;
                    to[2] = (*(const u16 *)(const void *)from >> 7) & 0xf8;
                    from += 2;
                    to += 3;
                }
            }
            break;
        }
        av1_fn_003821d0(header, av1_g_00428a30, width, height);
        if (on_host) av1_fn_0038f698(host_file, header, av1_fn_00381438(header));
        else av1_fn_0021b0d0(file, header, av1_fn_00381438(header), &written);
        for (y = 0; y < height; y++) {
            if (on_host) {
                av1_fn_0038f698(host_file, &rgb[y * width * 3], width);
                av1_fn_0038f698(host_file, &rgb[y * width * 3 + width], width);
                av1_fn_0038f698(host_file, &rgb[y * width * 3 + width * 2], width);
            } else {
                av1_fn_0021b0d0(file, &rgb[y * width * 3], width, &written);
                av1_fn_0021b0d0(file, &rgb[y * width * 3 + width], width, &written);
                av1_fn_0021b0d0(file, &rgb[y * width * 3 + width * 2], width, &written);
            }
        }
        av1_fn_00383290(pixels);
        if (on_host) {
            av1_fn_0038f2a8(host_file);
            av1_fn_00381fe8(av1_g_00428a40, path);
        } else {
            av1_fn_0021b238(file, &written);
            av1_fn_002174f0(av1_g_00428a40, path);
        }
    } else if (on_host) {
        av1_fn_00381fe8(av1_g_00428a50, path);
    } else {
        av1_fn_002174f0(av1_g_00428a50, path);
    }
}
