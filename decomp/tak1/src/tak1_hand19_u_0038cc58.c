/* Console system library, reconstructed from the retail binary only. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

#define WIDTH 32 /* the longest number, with its final zero */

extern s32 av1_g_003eb4b0; /* the function that writes a character */
extern void av1_fn_0038caf0(f64 value); /* prints a double */

#define put PS2_CALLFN(void, (s32), av1_g_003eb4b0)

/* The next argument; each takes eight bytes. */
#define NEXT(arguments, type) (*(type *)(void *)(((arguments) += 8) - 8))

/* The core of printf: %[0width][l|h] and one of c d e f o s u x. Numbers are written from the end of their buffer;
 * zeros put there before make them as wide as was asked. */
void func_0038CC58(const char *format, u8 *arguments) {
    char buffer[WIDTH];
    char *digits;
    s64 value;

    for (; *format; format++) {
        char c = *format;
        char *padded = 0;
        s32 size = 0;

        if (c == '%') {
        again:
            format++;
            switch (*format) {
            case '0': {
                char first = format[1];
                s32 width = first - '0';
                char second = format[2];

                if (first >= '0' && first <= '9') {
                    if (second >= '0' && second <= '9') {
                        format += 2;
                        width = width * 10 + (second - '0');
                        if (width >= WIDTH) width = WIDTH - 1;
                    } else {
                        format++;
                    }
                    padded = &buffer[WIDTH - 1 - width];
                    while (width > 0) {
                        buffer[WIDTH - 1 - width] = '0';
                        width--;
                    }
                }
                goto again;
            }
            case 'l':
                size = 'l';
                goto again;
            case 'h':
                size = 'h';
                goto again;
            case 'o':
                if (size == 'l') value = NEXT(arguments, u64);
                else if (size == 'h') value = NEXT(arguments, u16);
                else value = NEXT(arguments, u32);
                digits = &buffer[WIDTH - 1];
                buffer[WIDTH - 1] = 0;
                if (value == 0) {
                    *--digits = '0';
                } else {
                    while (value != 0) {
                        *--digits = (value & 7) + '0';
                        value = (u64)value >> 3;
                    }
                }
                if (padded && padded < digits) digits = padded;
                while (*digits) put(*digits++);
                break;
            case 'x':
                if (size == 'l') value = NEXT(arguments, u64);
                else if (size == 'h') value = NEXT(arguments, u16);
                else value = NEXT(arguments, u32);
                digits = &buffer[WIDTH - 1];
                buffer[WIDTH - 1] = 0;
                if (value == 0) {
                    *--digits = '0';
                } else {
                    while (value != 0) {
                        u64 nibble = value & 15;

                        if (nibble < 10) *--digits = nibble + '0';
                        else *--digits = nibble + 'a' - 10;
                        value = (u64)value >> 4;
                    }
                }
                if (padded && padded < digits) digits = padded;
                while (*digits) put(*digits++);
                break;
            case 'd':
                if (size == 'l') value = NEXT(arguments, s64);
                else if (size == 'h') value = NEXT(arguments, s16);
                else value = NEXT(arguments, s32);
                digits = &buffer[WIDTH - 1];
                buffer[WIDTH - 1] = 0;
                if (value == 0) {
                    *--digits = '0';
                } else {
                    if (value < 0) {
                        value = -value;
                        put('-');
                    }
                    while (value != 0) {
                        *--digits = value % 10 + '0';
                        value = value / 10;
                    }
                }
                if (padded && padded < digits) digits = padded;
                while (*digits) put(*digits++);
                break;
            case 'u':
                if (size == 'l') value = NEXT(arguments, u64);
                else if (size == 'h') value = NEXT(arguments, u16);
                else value = NEXT(arguments, u32);
                digits = &buffer[WIDTH - 1];
                buffer[WIDTH - 1] = 0;
                if (value == 0) {
                    *--digits = '0';
                } else {
                    while (value != 0) {
                        *--digits = (u64)value % 10 + '0';
                        value = (u64)value / 10;
                    }
                }
                if (padded && padded < digits) digits = padded;
                while (*digits) put(*digits++);
                break;
            case 'e':
            case 'f': {
                f32 number = NEXT(arguments, f32);

                if (number == 0.0f) put('0');
                else av1_fn_0038caf0(number);
                break;
            }
            case 's': {
                char *string = (char *)PS2_PTR(NEXT(arguments, s32));

                if (*string == 0) {
                    put('(');
                    put('n');
                    put('u');
                    put('l');
                    put('l');
                    put(')');
                } else {
                    for (digits = string; *digits; digits++) put(*digits);
                }
                break;
            }
            case 'c':
                value = NEXT(arguments, char);
                put(value);
                break;
            }
        } else {
            put(c);
        }
    }
}
