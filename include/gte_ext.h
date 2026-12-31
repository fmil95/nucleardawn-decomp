#ifndef GTE_EXT_H
#define GTE_EXT_H

#ifdef PLATFORM_PC
#include "nd_gte.h"
#else

/* GTE register access that inline_c.h of this SDK does not have; the game loads vertices from registers with it */

#define gte_ldVXY0(r0) __asm__ volatile("mtc2 %0, $0" : : "r"(r0))
#define gte_ldVZ0(r0) __asm__ volatile("mtc2 %0, $1" : : "r"(r0))
#define gte_ldVXY1(r0) __asm__ volatile("mtc2 %0, $2" : : "r"(r0))
#define gte_ldVZ1(r0) __asm__ volatile("mtc2 %0, $3" : : "r"(r0))
#define gte_ldVXY2(r0) __asm__ volatile("mtc2 %0, $4" : : "r"(r0))
#define gte_ldVZ2(r0) __asm__ volatile("mtc2 %0, $5" : : "r"(r0))
/* Depth of the translation */
#define gte_getTRZ(r0) __asm__ volatile("cfc2 %0, $7;nop" : "=r"(r0))

/* The same without the nop */
#define gte_getTRZ0(r0) __asm__ volatile("cfc2 %0, $7" : "=r"(r0))
#define gte_getTRXY(r0, r1) __asm__ volatile("cfc2 %0, $5;cfc2 %1, $6" : "=r"(r0), "=r"(r1))
#define gte_getTR(r0, r1, r2) __asm__ volatile("cfc2 %0, $5;cfc2 %1, $6;cfc2 %2, $7" : "=r"(r0), "=r"(r1), "=r"(r2))
/* Result of a product */
#define gte_getMAC(r0, r1, r2) __asm__ volatile("mfc2 %0, $25;mfc2 %1, $26;mfc2 %2, $27" : "=r"(r0), "=r"(r1), "=r"(r2))
#define gte_getMAC1(r0) __asm__ volatile("mfc2 %0, $25;nop" : "=r"(r0))
#define gte_getMAC2(r0) __asm__ volatile("mfc2 %0, $26;nop" : "=r"(r0))
#define gte_getMAC3(r0) __asm__ volatile("mfc2 %0, $27;nop" : "=r"(r0))

#define gte_getMAC1_now(r0) __asm__ volatile("mfc2 %0, $25" : "=r"(r0))
#define gte_getMAC2_now(r0) __asm__ volatile("mfc2 %0, $26" : "=r"(r0))
#define gte_getMAC3_now(r0) __asm__ volatile("mfc2 %0, $27" : "=r"(r0))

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
/* Without the two nops before: the registers were loaded long ago */
#define gte_rtpt_now() __asm__ volatile("c2 0x0280030")
#define gte_rtv0_now() __asm__ volatile("c2 0x0486012")
#define gte_rtv1_now() __asm__ volatile("c2 0x048E012")
#define gte_rtv2_now() __asm__ volatile("c2 0x0496012")
#define gte_getIR(r0, r1, r2) __asm__ volatile("mfc2 %0, $9;mfc2 %1, $10;mfc2 %2, $11" : "=r"(r0), "=r"(r1), "=r"(r2))
#define gte_getIR12(r0, r1) __asm__ volatile("mfc2 %0, $9;mfc2 %1, $10" : "=r"(r0), "=r"(r1))
#define gte_ldV0(r0, r1) __asm__ volatile("mtc2 %0, $0;mtc2 %1, $1" : : "r"(r0), "r"(r1))
#define gte_ldV1(r0, r1) __asm__ volatile("mtc2 %0, $2;mtc2 %1, $3" : : "r"(r0), "r"(r1))
#define gte_ldV2(r0, r1) __asm__ volatile("mtc2 %0, $4;mtc2 %1, $5" : : "r"(r0), "r"(r1))
#define gte_getIR3(r0) __asm__ volatile("mfc2 %0, $11" : "=r"(r0))
#define gte_ldRot(r0, r1, r2, r3, r4) __asm__ volatile( \
    "ctc2 %0, $0\n\tctc2 %1, $1\n\tctc2 %2, $2\n\tctc2 %3, $3\n\tctc2 %4, $4" : : "r"(r0), "r"(r1), "r"(r2), "r"(r3), "r"(r4))
/* The result of a product becomes the translation */
#define gte_MoveToTrans() __asm__ volatile( \
    "mfc2 $12, $25;mfc2 $13, $26;mfc2 $14, $27;ctc2 $12, $5;ctc2 $13, $6;ctc2 $14, $7" : : : "$12", "$13", "$14")
/* Only the wait */
#define gte_wait() __asm__ volatile("nop;nop")
/* The wait comes after the command: used when it is mixed with other work */
#define gte_rtir_wait() __asm__ volatile("c2 0x049E012;nop")
#define gte_rtps_now() __asm__ volatile("c2 0x0180001")
#define gte_nclip_now() __asm__ volatile("c2 0x1400006")
#define gte_ncs_now() __asm__ volatile("c2 0x0C8041E")
#define gte_nct_now() __asm__ volatile("c2 0x0D80420")
#define gte_nccs_now() __asm__ volatile("c2 0x108041B")
#define gte_ncct_now() __asm__ volatile("c2 0x118043F")
/* Corners on the screen, from memory */
#define gte_ldSXY(r0, r1, r2) __asm__ volatile( \
    "lwc2 $12, 0(%0);lwc2 $13, 0(%1);lwc2 $14, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_ldsxy0_mem(r0) __asm__ volatile("lwc2 $12, 0(%0)" : : "r"(r0))
/* Depth of only one corner, into memory */
#define gte_stsz1(r0) __asm__ volatile("swc2 $17, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsz2(r0) __asm__ volatile("swc2 $18, 0(%0)" : : "r"(r0) : "memory")
/* The color without light, from the place of a matrix */
#define gte_SetBackColorNow(r0) __asm__ volatile( \
    "lw $8, 20(%0);lw $9, 24(%0);lw $10, 28(%0);ctc2 $8, $13;ctc2 $9, $14;ctc2 $10, $15" \
    : : "r"(r0) : "$8", "$9", "$10")
/* Three points in a row, with the wait for the command */
#define gte_ldv3c_wait(r0) __asm__ volatile( \
    "lwc2 $0, 0(%0);lwc2 $1, 4(%0);lwc2 $2, 8(%0);lwc2 $3, 12(%0);lwc2 $4, 16(%0);lwc2 $5, 20(%0);nop" \
    : : "r"(r0))
/* Depths of the corners */
#define gte_getSZ1(r0) __asm__ volatile("mfc2 %0, $17;nop" : "=r"(r0))
#define gte_getSZ2(r0) __asm__ volatile("mfc2 %0, $18;nop" : "=r"(r0))
#define gte_getSZ3(r0) __asm__ volatile("mfc2 %0, $19;nop" : "=r"(r0))
#define gte_getOPZ(r0) __asm__ volatile("mfc2 %0, $24;nop" : "=r"(r0))
/* Color into a primitive: the first one, the one of the 4th corner */
#define gte_strgb_0(r0) __asm__ volatile("swc2 $22, 4(%0)" : : "r"(r0) : "memory")
#define gte_strgb_g4(r0) __asm__ volatile("swc2 $22, 28(%0)" : : "r"(r0) : "memory")
#define gte_strgb_gt4(r0) __asm__ volatile("swc2 $22, 40(%0)" : : "r"(r0) : "memory")
#define gte_ldRGB(r0) __asm__ volatile("mtc2 %0, $6" : : "r"(r0))
/* The result becomes the translation */
#define gte_SetGteTrans() __asm__ volatile( \
    "mfc2 $12, $25;" \
    "mfc2 $13, $26;" \
    "mfc2 $14, $27;" \
    "ctc2 $12, $5;" \
    "ctc2 $13, $6;" \
    "ctc2 $14, $7" \
    : : : "$12", "$13", "$14")
/* The words of the rotation that have a column */
#define gte_ReadRotX(r0) __asm__ volatile( \
    "cfc2 $12, $0;cfc2 $13, $1;cfc2 $14, $3;sw $12, 0(%0);sw $13, 4(%0);sw $14, 12(%0)" \
    : : "r"(r0) : "$12", "$13", "$14", "memory")
#define gte_ReadRotY(r0) __asm__ volatile( \
    "cfc2 $12, $0;cfc2 $13, $2;cfc2 $14, $3;sw $12, 0(%0);sw $13, 8(%0);sw $14, 12(%0)" \
    : : "r"(r0) : "$12", "$13", "$14", "memory")
#define gte_ReadRotZ(r0) __asm__ volatile( \
    "cfc2 $12, $1;cfc2 $13, $2;cfc2 $14, $4;sw $12, 4(%0);sw $13, 8(%0);sw $14, 16(%0)" \
    : : "r"(r0) : "$12", "$13", "$14", "memory")
/* Translation, one by one */
#define gte_getTRX(r0) __asm__ volatile("cfc2 %0, $5;nop" : "=r"(r0))
#define gte_getTRY(r0) __asm__ volatile("cfc2 %0, $6;nop" : "=r"(r0))
/* Translation, into its place of a matrix */
#define gte_ReadTrans(r0) __asm__ volatile( \
    "cfc2 $12, $5;cfc2 $13, $6;cfc2 $14, $7;sw $12, 20(%0);sw $13, 24(%0);sw $14, 28(%0)" \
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

#endif /* PLATFORM_PC */

#endif /* GTE_EXT_H */
