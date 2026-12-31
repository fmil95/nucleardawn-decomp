#ifndef MAIN_MODEL_UNIT_H
#define MAIN_MODEL_UNIT_H

#pragma interface

/* Drawing of the polygons of a model. Every unit has the ones of one kind. The names of the classes
 * follow the ones that are in the messages of the original:
 *   number of corners
 *   light: n: none, c: one normal (constant), s: a normal in each corner (smooth)
 *   color: f: one (flat), g: one in each corner, nothing: only the texture
 *   t: with texture
 */

#include "model_unit_base.h"
#include <stdio.h>

/* The polygons in the file */
struct FaceF : FaceHead {};

struct FaceG : FaceHead
{
    u8 colors[4]; /* materials */
};

struct FaceN : FaceHead
{
    u8 normal;
    u8 pad[3];
};

struct FaceNG : FaceHead
{
    u8 normal;
    u8 pad[3];
    u8 colors[4];
};

struct FaceS : FaceHead
{
    u32 normals; /* 1 byte each */
};

struct FaceT : FaceHead
{
    u16 uv[4];
};

struct FaceGT : FaceHead
{
    u8 colors[4];
    u16 uv[4];
};

struct FaceNT : FaceHead
{
    u8 normal;
    u8 pad[3];
    u16 uv[4];
};

struct FaceST : FaceHead
{
    u32 normals;
    u16 uv[4];
};

#define UNIT_CLASS(name, face)                                                       \
    class PSxModelUnit##name : public PSxModelUnit                                   \
    {                                                                                \
    public:                                                                          \
        const face* faces;                                                           \
        PSxModelUnit##name(const FaceHead* f, s32 max);                              \
        virtual u32* RegistPacket(u32* packet, ZTable* ot, const Material* materials); \
    }

/* The kinds that the game does not have */
#define EMPTY_UNIT_CLASS(name, face)                                                 \
    class PSxModelUnit##name : public PSxModelUnit                                   \
    {                                                                                \
    public:                                                                          \
        const face* faces;                                                           \
        PSxModelUnit##name(const FaceHead* f, s32 max);                              \
        virtual u32* RegistPacket(u32* packet, ZTable* ot, const Material* materials); \
    }

#define BASE_UNIT_CLASS(name, face)                                                  \
    class PSxModelUnit##name : public PSxModelUnit                                   \
    {                                                                                \
    public:                                                                          \
        const face* faces;                                                           \
        PSxModelUnit##name(const FaceHead* f, s32 max);                              \
    }

UNIT_CLASS(3nf, FaceF);
UNIT_CLASS(3ng, FaceG);
UNIT_CLASS(3cf, FaceF);
UNIT_CLASS(3cg, FaceG);
UNIT_CLASS(3sf, FaceS);
BASE_UNIT_CLASS(3sg, FaceS);
UNIT_CLASS(3nt, FaceT);
UNIT_CLASS(3nft, FaceT);
UNIT_CLASS(3ngt, FaceGT);
UNIT_CLASS(3ct, FaceT);
UNIT_CLASS(3cft, FaceT);
EMPTY_UNIT_CLASS(3cgt, FaceT);
UNIT_CLASS(3st, FaceST);
UNIT_CLASS(3sft, FaceST);
EMPTY_UNIT_CLASS(3sgt, FaceST);
UNIT_CLASS(4nf, FaceF);
UNIT_CLASS(4ng, FaceG);
UNIT_CLASS(4cf, FaceN);
UNIT_CLASS(4cg, FaceNG);
UNIT_CLASS(4sf, FaceS);
BASE_UNIT_CLASS(4sg, FaceS);
UNIT_CLASS(4nt, FaceT);
UNIT_CLASS(4nft, FaceT);
UNIT_CLASS(4ngt, FaceGT);
UNIT_CLASS(4ct, FaceNT);
UNIT_CLASS(4cft, FaceNT);
EMPTY_UNIT_CLASS(4cgt, FaceNT);
UNIT_CLASS(4st, FaceST);
UNIT_CLASS(4sft, FaceST);
EMPTY_UNIT_CLASS(4sgt, FaceST);


#endif /* MAIN_MODEL_UNIT_H */
