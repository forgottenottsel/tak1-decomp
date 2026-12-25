/* Derived from newlib stdio vfscanf.c (__svfscanf), reconstructed from the retail binary.
 * Altered source version: not the original newlib source.
 * Copyright (c) 1990 The Regents of the University of California.
 * SPDX-License-Identifier: BSD-3-Clause
 * See THIRD_PARTY_NOTICES.md and LICENSES/BSD-3-Clause.txt. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* A stdio stream; addresses are kept as words. */
typedef struct {
    s32 p;          /* 0x00: next byte in the buffer */
    s32 r;          /* 0x04: bytes left to read */
    s32 w;          /* 0x08: room left to write */
    s16 flags;      /* 0x0c */
    s16 file;
    s32 base;       /* 0x10: the buffer */
    s32 size;
    s32 lbfsize;    /* 0x18 */
    s32 cookie;     /* 0x1c: first argument of the four functions below */
    s32 read;
    s32 write;
    s32 seek;
    s32 close;
    s32 ub_base;    /* 0x30: buffer of ungetc, 0 when unused */
    s32 ub_size;
    s32 up;         /* 0x38: saved p and r while reading from it */
    s32 ur;
    u8 ubuf[3];
    u8 nbuf[1];
    s32 lb_base;
    s32 lb_size;
    s32 blksize;
    s32 offset;
    s32 data;       /* 0x54: library state this stream belongs to */
} File;

extern s32 av1_g_003ea4dc[]; /* address of the global library state */
extern s32 av1_g_003eacd8[]; /* longest character of the locale, in bytes */
extern const u8 av1_g_0041e8a9[]; /* kinds of character */
extern const s16 av1_g_0041e9c0[]; /* the base to use once a digit is seen: 10 for 0, else unchanged */

extern s32 av1_fn_00382068(void *stream); /* refills the buffer; 0 when it did */
extern s32 av1_fn_003832d8(void *reent, s32 *wc, const char *s, s32 n, s32 *state); /* _mbtowc_r */
extern const char *av1_fn_00382f78(char *table, const char *format); /* reads a [set] into table */
extern u32 av1_fn_00381d58(void *dst, u32 size, u32 count, void *stream); /* fread */
extern s32 av1_fn_00389e28(s32 c, void *stream); /* ungetc */
extern s64 av1_fn_003868e8(const char *s, char **end, s32 base); /* strtol */
extern s64 av1_fn_00385240(const char *s, char **end, s32 base); /* strtoul */
extern f64 av1_fn_00383178(const char *s); /* atof */
extern f32 av1_fn_00214640(f64 x) __attribute__((const)); /* double to float */

#define is_upper(c) (av1_g_0041e8a9[c] & 1)
#define is_space(c) (av1_g_0041e8a9[c] & 8)

/* What a conversion was given or can still accept. */
#define LONG 0x01
#define LONG_DOUBLE 0x02
#define SHORT 0x04
#define SUPPRESS 0x08 /* '*': read but do not store */
#define POINTER 0x10
#define NO_SKIP 0x20  /* keeps leading white space */
#define SIGN_OK 0x40
#define NO_DIGITS 0x80 /* none seen yet */
#define POINT_OK 0x100
#define EXPONENT_OK 0x200
#define PREFIX_OK 0x100 /* 0x */
#define NO_NONZERO 0x200

enum { READ_CHAR, READ_SET, READ_STRING, READ_INT, READ_FLOAT };

#define BUFFER_SIZE 350 /* longest number */

/* True at the end of the input. */
#define at_end(fp) ((fp)->r <= 0 && av1_fn_00382068(fp))
#define NEXT(fp) ((u8 *)PS2_PTR((fp)->p))

/* Arguments are pointers, one per 8 bytes. */
#define ARGUMENT(ap) ((ap) += 8, PS2_PTR(*(s32 *)(void *)((ap) - 8)))

/* Reads values from a stream as the format says; returns how many were stored, or -1 when the input ends first. */
s32 func_00382460(void *stream, const char *format, char *ap) {
    File *fp = (File *)stream;
    s32 c, n, flags, base, stored, consumed, count;
    u32 width, sum, got;
    char *p, *p0;
    const char *literal;
    s64 (*convert)(const char *, char **, s32);
    char set[256];
    char buf[BUFFER_SIZE];
    s32 wc, state;
    s64 number;
    f64 value;
    s16 *short_arg;
    s32 *int_arg;
    s64 *long_arg;
    f32 *float_arg;
    f64 *double_arg, *long_double_arg;

    state = 0;
    convert = 0;
    stored = 0;
    consumed = 0;
    base = 0;
    for (;;) {
        count = av1_fn_003832d8(PS2_PTR(av1_g_003ea4dc[0]), &wc, format, av1_g_003eacd8[0], &state);
        format += count;
        if (wc == 0) return stored;
        if (count == 1 && is_space(wc)) { /* matches any white space */
            for (;;) {
                if (at_end(fp)) return stored;
                if (!is_space(*NEXT(fp))) break;
                consumed++, fp->r--, fp->p++;
            }
            continue;
        }
        if (wc != '%') goto literal;
        width = 0;
        flags = 0;
    again:
        c = *format++;
        switch (c) {
        case '%':
        literal:
            literal = format - count;
            for (n = 0; n < count; ++n) {
                if (at_end(fp)) goto input_failure;
                if (*NEXT(fp) != *literal) goto match_failure;
                fp->r--, fp->p++;
                consumed++;
                literal++;
            }
            continue;

        case '*':
            flags |= SUPPRESS;
            goto again;
        case 'l':
            flags |= LONG;
            goto again;
        case 'L':
            flags |= LONG_DOUBLE;
            goto again;
        case 'h':
            flags |= SHORT;
            goto again;
        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
            width = width * 10 + (u32)c - '0';
            goto again;

        case 'D':
            flags |= LONG;
            /* fall through */
        case 'd':
            c = READ_INT;
            convert = av1_fn_003868e8;
            base = 10;
            break;
        case 'i':
            c = READ_INT;
            convert = av1_fn_003868e8;
            base = 0;
            break;
        case 'O':
            flags |= LONG;
            /* fall through */
        case 'o':
            c = READ_INT;
            convert = av1_fn_00385240;
            base = 8;
            break;
        case 'u':
            c = READ_INT;
            convert = av1_fn_00385240;
            base = 10;
            break;
        case 'X':
        case 'x':
            flags |= PREFIX_OK;
            c = READ_INT;
            convert = av1_fn_00385240;
            base = 16;
            break;
        case 'E':
        case 'G':
        case 'e':
        case 'f':
        case 'g':
            c = READ_FLOAT;
            break;
        case 's':
            c = READ_STRING;
            break;
        case '[':
            format = av1_fn_00382f78(set, format);
            flags |= NO_SKIP;
            c = READ_SET;
            break;
        case 'c':
            flags |= NO_SKIP;
            c = READ_CHAR;
            break;
        case 'p':
            flags |= POINTER | PREFIX_OK;
            c = READ_INT;
            convert = av1_fn_00385240;
            base = 16;
            break;
        case 'n':
            if (flags & SUPPRESS) continue;
            if (flags & SHORT) {
                short_arg = (s16 *)ARGUMENT(ap);
                *short_arg = (s16)consumed;
            } else if (flags & LONG) {
                long_arg = (s64 *)ARGUMENT(ap);
                *long_arg = consumed;
            } else {
                int_arg = (s32 *)ARGUMENT(ap);
                *int_arg = consumed;
            }
            continue;
        case 0:
            return -1;
        default:
            if (is_upper(c)) flags |= LONG;
            c = READ_INT;
            convert = av1_fn_003868e8;
            base = 10;
            break;
        }

        if (at_end(fp)) goto input_failure;
        if ((flags & NO_SKIP) == 0) {
            while (is_space(*NEXT(fp))) {
                consumed++;
                if (--fp->r > 0) fp->p++;
                else if (av1_fn_00382068(fp)) goto input_failure;
            }
        }

        switch (c) {
        case READ_CHAR:
            if (width == 0) width = 1;
            if (flags & SUPPRESS) {
                sum = 0;
                for (;;) {
                    if ((u32)(n = fp->r) < width) {
                        sum += (u32)n;
                        width -= (u32)n;
                        fp->p += n;
                        if (av1_fn_00382068(fp)) {
                            if (sum == 0) goto input_failure;
                            break;
                        }
                    } else {
                        sum += width;
                        fp->r -= (s32)width;
                        fp->p += (s32)width;
                        break;
                    }
                }
                consumed += (s32)sum;
            } else {
                got = av1_fn_00381d58(ARGUMENT(ap), 1, width, fp);
                if (got == 0) goto input_failure;
                consumed += (s32)got;
                stored++;
            }
            break;

        case READ_SET:
            if (width == 0) width = ~0U;
            if (flags & SUPPRESS) {
                n = 0;
                while (set[*NEXT(fp)]) {
                    n++, fp->r--, fp->p++;
                    if (--width == 0) break;
                    if (at_end(fp)) {
                        if (n == 0) goto input_failure;
                        break;
                    }
                }
                if (n == 0) goto match_failure;
            } else {
                p0 = p = (char *)ARGUMENT(ap);
                while (set[*NEXT(fp)]) {
                    fp->r--;
                    *p++ = (char)*(u8 *)PS2_PTR(fp->p++);
                    if (--width == 0) break;
                    if (at_end(fp)) {
                        if (p == p0) goto input_failure;
                        break;
                    }
                }
                n = (s32)(p - p0);
                if (n == 0) goto match_failure;
                *p = 0;
                stored++;
            }
            consumed += n;
            break;

        case READ_STRING:
            if (width == 0) width = ~0U;
            if (flags & SUPPRESS) {
                n = 0;
                while (!is_space(*NEXT(fp))) {
                    n++, fp->r--, fp->p++;
                    if (--width == 0) break;
                    if (at_end(fp)) break;
                }
                consumed += n;
            } else {
                p0 = p = (char *)ARGUMENT(ap);
                while (!is_space(*NEXT(fp))) {
                    fp->r--;
                    *p++ = (char)*(u8 *)PS2_PTR(fp->p++);
                    if (--width == 0) break;
                    if (at_end(fp)) break;
                }
                *p = 0;
                consumed += (s32)(p - p0);
                stored++;
            }
            continue;

        case READ_INT:
            if (--width > sizeof(buf) - 2) width = sizeof(buf) - 2;
            width++;
            flags |= SIGN_OK | NO_DIGITS | NO_NONZERO;
            for (p = buf; width; width--) {
                c = *NEXT(fp);
                switch (c) {
                case '0': /* may start an octal number or a prefix */
                    if (base == 0) {
                        base = 8;
                        flags |= PREFIX_OK;
                    }
                    if (flags & NO_NONZERO) flags &= ~(SIGN_OK | NO_NONZERO | NO_DIGITS);
                    else flags &= ~(SIGN_OK | PREFIX_OK | NO_DIGITS);
                    goto int_ok;
                case '1':
                case '2':
                case '3':
                case '4':
                case '5':
                case '6':
                case '7':
                    base = av1_g_0041e9c0[base];
                    flags &= ~(SIGN_OK | PREFIX_OK | NO_DIGITS);
                    goto int_ok;
                case '8':
                case '9':
                    base = av1_g_0041e9c0[base];
                    if (base <= 8) break;
                    flags &= ~(SIGN_OK | PREFIX_OK | NO_DIGITS);
                    goto int_ok;
                case 'A':
                case 'B':
                case 'C':
                case 'D':
                case 'E':
                case 'F':
                case 'a':
                case 'b':
                case 'c':
                case 'd':
                case 'e':
                case 'f':
                    if (base <= 10) break;
                    flags &= ~(SIGN_OK | PREFIX_OK | NO_DIGITS);
                    goto int_ok;
                case '+':
                case '-':
                    if (flags & SIGN_OK) {
                        flags &= ~SIGN_OK;
                        goto int_ok;
                    }
                    break;
                case 'x':
                case 'X':
                    if (flags & PREFIX_OK && p == buf + 1) {
                        base = 16;
                        flags &= ~PREFIX_OK;
                        goto int_ok;
                    }
                    break;
                }
                break; /* not part of the number */
            int_ok:
                *p++ = (char)c;
                if (--fp->r > 0) fp->p++;
                else if (av1_fn_00382068(fp)) break;
            }
            if (flags & NO_DIGITS) { /* only a sign */
                if (p > buf) av1_fn_00389e28(*--p, fp);
                goto match_failure;
            }
            c = p[-1];
            if (c == 'x' || c == 'X') { /* a 0 followed by a stray x */
                --p;
                av1_fn_00389e28(c, fp);
            }
            if ((flags & SUPPRESS) == 0) {
                *p = 0;
                number = convert(buf, 0, base);
                if (flags & POINTER) {
                    *(s32 *)ARGUMENT(ap) = (s32)number;
                } else if (flags & SHORT) {
                    short_arg = (s16 *)ARGUMENT(ap);
                    *short_arg = (s16)number;
                } else if (flags & LONG) {
                    long_arg = (s64 *)ARGUMENT(ap);
                    *long_arg = number;
                } else {
                    int_arg = (s32 *)ARGUMENT(ap);
                    *int_arg = (s32)number;
                }
                stored++;
            }
            consumed += (s32)(p - buf);
            break;

        case READ_FLOAT:
            if (--width > sizeof(buf) - 2) width = sizeof(buf) - 2;
            width++;
            flags |= SIGN_OK | NO_DIGITS | POINT_OK | EXPONENT_OK;
            for (p = buf; width; width--) {
                c = *NEXT(fp);
                switch (c) {
                case '0':
                case '1':
                case '2':
                case '3':
                case '4':
                case '5':
                case '6':
                case '7':
                case '8':
                case '9':
                    flags &= ~(SIGN_OK | NO_DIGITS);
                    goto float_ok;
                case '+':
                case '-':
                    if (flags & SIGN_OK) {
                        flags &= ~SIGN_OK;
                        goto float_ok;
                    }
                    break;
                case '.':
                    if (flags & POINT_OK) {
                        flags &= ~(SIGN_OK | POINT_OK);
                        goto float_ok;
                    }
                    break;
                case 'e':
                case 'E':
                    if ((flags & (NO_DIGITS | EXPONENT_OK)) == EXPONENT_OK) {
                        flags = (flags & ~(EXPONENT_OK | POINT_OK)) | SIGN_OK | NO_DIGITS;
                        goto float_ok;
                    }
                    break;
                }
                break; /* not part of the number */
            float_ok:
                *p++ = (char)c;
                if (--fp->r > 0) fp->p++;
                else if (av1_fn_00382068(fp)) break;
            }
            if (flags & NO_DIGITS) {
                if (flags & EXPONENT_OK) { /* not a number at all: put everything back */
                    while (p > buf) av1_fn_00389e28(*--p, fp);
                    goto match_failure;
                }
                /* An exponent without digits: put back the e and its sign. */
                c = *--p;
                if (c != 'e' && c != 'E') {
                    av1_fn_00389e28(c, fp);
                    c = *--p;
                }
                av1_fn_00389e28(c, fp);
            }
            if ((flags & SUPPRESS) == 0) {
                *p = 0;
                value = av1_fn_00383178(buf);
                if (flags & LONG) {
                    double_arg = (f64 *)ARGUMENT(ap);
                    *double_arg = value;
                } else if (flags & LONG_DOUBLE) { /* the same type here */
                    long_double_arg = (f64 *)ARGUMENT(ap);
                    *long_double_arg = value;
                } else {
                    float_arg = (f32 *)ARGUMENT(ap);
                    *float_arg = av1_fn_00214640(value);
                }
                stored++;
            }
            consumed += (s32)(p - buf);
            break;
        }
    }
input_failure:
    return stored ? stored : -1;
match_failure:
    return stored;
}
