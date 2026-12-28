#ifndef GTE_EXT_H
#define GTE_EXT_H

/* GTE register access that inline_c.h of this SDK does not have; the game loads vertices from registers with it */

#define gte_ldVXY0(r0) __asm__ volatile("mtc2 %0, $0" : : "r"(r0))
#define gte_ldVZ0(r0) __asm__ volatile("mtc2 %0, $1" : : "r"(r0))
#define gte_ldVXY1(r0) __asm__ volatile("mtc2 %0, $2" : : "r"(r0))
#define gte_ldVZ1(r0) __asm__ volatile("mtc2 %0, $3" : : "r"(r0))
#define gte_ldVXY2(r0) __asm__ volatile("mtc2 %0, $4" : : "r"(r0))
#define gte_ldVZ2(r0) __asm__ volatile("mtc2 %0, $5" : : "r"(r0))
/* Depth of the translation */
#define gte_getTRZ(r0) __asm__ volatile("cfc2 %0, $7;nop" : "=r"(r0))

/* Distance of the screen */
#define gte_getH(r0) __asm__ volatile("cfc2 %0, $26" : "=r"(r0))
/* Far color */
#define gte_getFC(r0, r1, r2) __asm__ volatile("cfc2 %0, $21;cfc2 %1, $22;cfc2 %2, $23" : "=r"(r0), "=r"(r1), "=r"(r2))
#define gte_ldIR(r0, r1, r2) __asm__ volatile("mtc2 %0, $9;mtc2 %1, $10;mtc2 %2, $11" : : "r"(r0), "r"(r1), "r"(r2))
/* Rotation without the translation */
#define gte_ReadRot(r0) __asm__ volatile( \
    "cfc2 $12, $0;" \
    "cfc2 $13, $1;" \
    "sw $12, 0(%0);" \
    "sw $13, 4(%0);" \
    "cfc2 $12, $2;" \
    "cfc2 $13, $3;" \
    "cfc2 $14, $4;" \
    "sw $12, 8(%0);" \
    "sw $13, 12(%0);" \
    "sw $14, 16(%0)" \
    : : "r"(r0) : "$12", "$13", "$14", "memory")
/* Identity matrix */
#define gte_ldIdentity() __asm__ volatile( \
    "ori $12, $0, 0x1000;" \
    "ctc2 $0, $1;" \
    "ctc2 $0, $3;" \
    "ctc2 $0, $5;" \
    "ctc2 $0, $6;" \
    "ctc2 $0, $7;" \
    "ctc2 $12, $0;" \
    "ctc2 $12, $2;" \
    "ctc2 $12, $4" \
    : : : "$12")

#endif /* GTE_EXT_H */
