#ifndef COMMON_H
#define COMMON_H

#include "include_asm.h"

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

/* Addresses of the PS1: the scratchpad, the hardware registers and the memory before the program.
 * The PC build has objects of its own for them. */
#ifndef PLATFORM_PC
#define PSX_SPAD(addr) (addr)
#define PSX_IO(addr) (addr)
#define PSX_LOW_RAM(addr) (addr)
/* The memory of the programs of the stages, which is for buffers when none of it is needed */
#define PSX_WORK(addr) (addr)
/* Places at the edges of the screen, that a wider one has further out */
#define WIDE_X(x) x
#define SEEN_MORE 0
#define WIDE_XY(xy) xy
#define WIDE_W(w) w
#define SIDE_X(x) x
#define YAW_EDGE(min, max) 0x240
/* A corner that the GTE made was copied: its exact place goes along */
#define KEEP_XY(to, from)
/* A pointer that is still a place in its file */
#define IS_OFFSET(value) (!((u32)(value) & 0x80000000))
#endif

/* A copy made in a temporary */
#ifdef PLATFORM_PC
#define COPY_OF(type, value) (value)
#else
#define COPY_OF(type, value) ({ type place = value; place; })
#endif

/* The assignment of arrays, which old versions of g++ have */
#ifdef PLATFORM_PC
#define COPY_ARRAY(to, from) memcpy(to, from, sizeof(to))
#else
#define COPY_ARRAY(to, from) ((to) = (from))
#endif

#ifndef NULL
#define NULL 0
#endif

#endif /* COMMON_H */
