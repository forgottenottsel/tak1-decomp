#ifndef OPENTAK_PS2_TYPES_H
#define OPENTAK_PS2_TYPES_H

/* Clean-room Emotion Engine (MIPS R5900) primitive types for OpenTak decompilation. */

#if defined(__GNUC__) && (__GNUC__ < 3) && !defined(__clang__)
/* Freestanding typedefs for Sony/Cygnus ee-gcc 2.9-ee-991111-01 (GCC 2.95.2, pre-C99). */
typedef unsigned char      u8;
typedef unsigned short     u16;
typedef unsigned int       u32;
typedef unsigned long      u64;

typedef signed char        s8;
typedef signed short       s16;
typedef signed int         s32;
typedef signed long        s64;

typedef unsigned int       size_t;
#ifndef NULL
#define NULL ((void *)0)
#endif
#else
#include <stddef.h>
#include <stdint.h>

typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

typedef int8_t   s8;
typedef int16_t  s16;
typedef int32_t  s32;
typedef int64_t  s64;
#endif

typedef float    f32;
typedef double   f64;

typedef s32      b32;

#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif

#if defined(__GNUC__) || defined(__clang__)
#define OPENTAK_ALIGNED(n) __attribute__((aligned(n)))
#define OPENTAK_PACKED     __attribute__((packed))
#else
#define OPENTAK_ALIGNED(n)
#define OPENTAK_PACKED
#endif

#ifdef __cplusplus
typedef bool ps2_bool8;
#define PS2_BOOL8_FALSE false
#define PS2_BOOL8_TRUE  true
#else
typedef enum {
    PS2_BOOL8_FALSE = 0,
    PS2_BOOL8_TRUE = 1
} OPENTAK_PACKED ps2_bool8;
#endif

/* Host-only: a struct type that may alias any object (block copies through a typed stack array).
 * ee-gcc 2.95 has no may_alias and needs none, so it expands to nothing there and the PS2 code is unchanged. */
#if (defined(__GNUC__) && (__GNUC__ >= 3)) || defined(__clang__)
#define OPENTAK_MAY_ALIAS __attribute__((__may_alias__))
#else
#define OPENTAK_MAY_ALIAS
#endif

typedef struct OpenTakVec2 {
    f32 x;
    f32 y;
} OpenTakVec2;

typedef struct OpenTakVec3 {
    f32 x;
    f32 y;
    f32 z;
} OpenTakVec3;

typedef struct OPENTAK_ALIGNED(16) OpenTakVec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} OpenTakVec4;

typedef struct OPENTAK_ALIGNED(16) OpenTakMat44 {
    OpenTakVec4 cols[4];
} OpenTakMat44;

#endif /* OPENTAK_PS2_TYPES_H */
