/* Part of the console's C library: number formatting for its printf. Reconstructed from the retail binary only. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef union {
    f64 value;
    struct {
        u32 low;
        u32 high;
    } parts;
} DoubleShape;

/* As in newlib libm (SunPro fdlibm, see THIRD_PARTY_NOTICES.md). */
#define GET_LOW_WORD(i, d)            \
    do {                               \
        DoubleShape shape;             \
        shape.value = (d);             \
        (i) = (s32)shape.parts.low;   \
    } while (0)

extern f64 av1_fn_00386948(f64 x);        /* floor */
extern f64 av1_fn_00386b40(f64 x, f64 y); /* fmod */

extern s32 av1_fn_00387758(char *text, s32 length);        /* rounds the last digit away; 1 when it carries out */
extern void av1_fn_00387840(s32 value, char *text, s32 base); /* integer to text */

extern char av1_g_00459930[]; /* the result */
extern const char av1_g_0041efe0[]; /* infinity */
extern const char av1_g_0041efe8[]; /* minus infinity */
extern const char av1_g_0041eff0[]; /* not a number */
extern const char av1_g_0041eff8[]; /* undefined */

#define MAX_WHOLE_DIGITS 162

/* Writes value as text. mode is 'f' for plain decimals, else the letter of the exponent; strip removes final zeros. */
const char *func_003878E0(f64 value, s32 decimals, char mode, s32 strip) {
    char *text;
    f64 whole, error;
    s32 exponent, n, i, j, digits, precision, total, point;
    char c;
    s32 letter; /* a digit as a character */

    /* Meant to find infinities and NaNs, but they are marked in the high word. */
    GET_LOW_WORD(n, value);
    n &= (s32)0xffff0000;
    switch (n) {
    case 0x7ff00000:
        return av1_g_0041efe0;
    case (s32)0xfff00000:
        return av1_g_0041efe8;
    case 0x7ff80000:
    case 0x7ffc0000:
    case (s32)0xfffc0000:
        return av1_g_0041eff0;
    case (s32)0xfff80000:
        return av1_g_0041eff8;
    }

    precision = decimals;
    digits = 0;
    n = 0;
    if (value < 0.0) {
        av1_g_00459930[0] = '-';
        text = av1_g_00459930 + 1;
        value = -value;
    } else {
        text = av1_g_00459930;
    }

    if (value >= 1.0) { /* the digits before the point, last one first */
        whole = av1_fn_00386948(value);
        value = value - whole;
        do {
            if (++digits > MAX_WHOLE_DIGITS) break;
            i = (s32)av1_fn_00386b40(whole, 10.0);
            letter = i + '0';
            text[n++] = (char)letter;
            whole = (whole - i) * 0.1;
        } while (whole >= 1.0);
        for (i = 0, j = n - 1; i < j; i++, j--) {
            c = text[i];
            text[i] = text[j];
            text[j] = c;
        }
    }
    exponent = n;

    if (exponent == 0) {
        if (mode != 'f') { /* scale up to the first digit */
            if (value != 0.0) {
                while ((value *= 10.0) < 1.0 && exponent >= -1020) exponent--;
                exponent--;
            }
            if (value >= 1.0) {
                value *= 0.1;
                precision = decimals + 1;
            }
        } else {
            text[0] = '0';
            n = 1;
        }
    }

    if (exponent < 0) total = precision;
    else if (mode == 'f') total = precision + (exponent > 0 ? exponent : 1);
    else total = precision + 1;

    /* The digits after the point, until what is left is below the precision of a double. */
    error = 5.5511151231257827e-17;
    while (1) {
        value *= 10.0;
        i = (s32)value;
        value -= i;
        error *= 10.0;
        if (n >= total || !(value >= error) || !(value <= 1.0 - error)) break;
        letter = i + '0';
        text[n++] = (char)letter;
    }
    if (value >= 0.5) i++;
    letter = i + '0';
    text[n++] = (char)letter;
    while (n <= total) text[n++] = '0';

    if (!av1_fn_00387758(text, total + 1)) {
        text[0] = '1';
        total++;
        exponent++;
    }

    if (decimals != 0) { /* make room for the point */
        point = 1;
        if (mode == 'f' && exponent >= 1) point = exponent;
        for (n = total; n > point; n--) text[n] = text[n - 1];
        text[point] = '.';
    } else {
        total--;
    }
    if (strip) {
        while (total != 0 && text[total] == '0') total--;
        if (text[total] == '.') total--;
    }

    if (mode != 'f') {
        text[++total] = mode;
        if (exponent >= 0) {
            if (exponent != 0) exponent--;
            text[++total] = '+';
            if (exponent < 10) text[++total] = '0';
        } else {
            text[++total] = '-';
            if (exponent > -10) text[++total] = '0';
            exponent = -exponent;
        }
        total++;
        av1_fn_00387840(exponent, text + total, 10);
    } else {
        text[total + 1] = 0;
    }
    return av1_g_00459930;
}
