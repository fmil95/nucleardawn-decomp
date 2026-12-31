#ifndef MAIN_FLAG_TABLE_H
#define MAIN_FLAG_TABLE_H

/* Included by game.h */

/* Flags of the game. The high byte of an id is the group and the low half the byte in it */
class FlagTable
{
public:
    u8* data;
    s32 count;
    u32* groups; /* offsets */

    FlagTable(); /* func_8001CE84 */
    void* operator new(size_t size) { return malloc3(size); }
    s16 func_8001CA94(u32 id, s32 bit);  /* clear a bit of a half */
    s32 func_8001CADC(u32 id, s32 bit);  /* clear a bit of a word */
    s8 func_8001CB1C(u32 id, s32 bit);   /* clear a bit of a byte */
    s32 func_8001CB64(u32 id, s32 bit);  /* test a bit of a half */
    s32 func_8001CB9C(u32 id, s32 bit);  /* test a bit of a word */
    s32 func_8001CBD8(u32 id, s32 bit);  /* test a bit of a byte */
    s16 func_8001CC10(u32 id, s32 bit);  /* set a bit of a half */
    s32 func_8001CC54(u32 id, s32 bit);  /* set a bit of a word */
    s8 func_8001CC90(u32 id, s32 bit);   /* set a bit of a byte */
    s16 func_8001CCD4(u32 id);           /* get a half */
    s32 func_8001CD04(u32 id);           /* get a word */
    s16 func_8001CD34(u32 id);           /* get a half */
    s8 func_8001CD64(u32 id);            /* get a byte */
    void func_8001CD94(u32 id, s16 val); /* set a half */
    void func_8001CDC0(u32 id, s32 val); /* set a word */
    void func_8001CDEC(u32 id, s16 val); /* set a half */
    void func_8001CE18(u32 id, s8 val);  /* set a byte */
    void* func_8001CE44(u32 id);         /* address */
    void func_8001CE6C(void* save);      /* use these flags */
};

extern FlagTable* D_800C5640;

#endif /* MAIN_FLAG_TABLE_H */
