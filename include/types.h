/* types.h -- basic fixed-width types for the Hitachi SHC 5.1 target (SH-4, ILP32, little endian).
 * C89: no stdint.h. char is signed on SHC; short 16, int/long 32, float 32 bits. */
#ifndef DESPIRIA_TYPES_H
#define DESPIRIA_TYPES_H

typedef unsigned char  u8;
typedef signed char    s8;
typedef unsigned short u16;
typedef signed short   s16;
typedef unsigned long  u32;
typedef signed long    s32;
typedef float          f32;

#ifndef NULL
#define NULL ((void *)0)
#endif

#endif /* DESPIRIA_TYPES_H */
