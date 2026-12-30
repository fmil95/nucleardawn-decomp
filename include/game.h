#ifndef GAME_H
#define GAME_H

/* Classes and functions of the main executable that the overlays use.
 * Members that are still called func_XXXXXXXX carry their address in the name.
 * Class names are guesses unless noted otherwise. */

#include "common.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

extern "C" {
void* malloc3(u32 size);
void free3(void* ptr);
void func_8003A098(s32 voice);
int rand(void);
}

struct Vec3 {
    s32 x, y, z;

    Vec3* GetPtr() const { return (Vec3*)this; }

    void Set(s32 nx, s32 ny, s32 nz) {
        x = nx;
        y = ny;
        z = nz;
    }

    void AddY(s32 n) { y += n; }
    void SetX(const s32& n) { x = n; }
    void SetZ(const s32& n) { z = n; }

    void Set(const Vec3* v) {
        x = v->x;
        y = v->y;
        z = v->z;
    }

    void Set(const struct ShortPos* v);

    void Sub(const Vec3* a, const Vec3* b) {
        x = a->x - b->x;
        y = a->y - b->y;
        z = a->z - b->z;
    }

    void Copy(const long* v) {
        x = v[0];
        y = v[1];
        z = v[2];
    }
};

struct ShortPos {
    s16 x, y, z, w;

    s16 GetX() const { return x; }
    s16 GetY() const { return y; }
    s16 GetZ() const { return z; }
};

inline void Vec3::Set(const ShortPos* v) {
    x = v->x;
    y = v->y;
    z = v->z;
}

struct LVec : public VECTOR {
    void Set(s32 nx, s32 ny, s32 nz) {
        vx = nx;
        vy = ny;
        vz = nz;
    }
};

struct SVec;

struct Matrix : public MATRIX {
    void Identity() {
        s32* w = (s32*)this;
        w[1] = w[3] = 0;
        w[0] = w[2] = w[4] = 0x1000;
        t[0] = t[1] = t[2] = 0;
    }

    void SetTrans(s32 x, s32 y, s32 z) {
        t[0] = x;
        t[1] = y;
        t[2] = z;
    }

    void ResetRot() {
        s32* w = (s32*)this;
        w[1] = w[3] = 0;
        w[0] = w[2] = w[4] = 0x1000;
    }

    void SetTrans(Vec3* pos) { SetTrans(pos->x, pos->y, pos->z); }
    void SetTrans(const Vec3& pos) { SetTrans(pos.GetPtr()); }
    void GetTrans(Vec3* out) {
        out->x = t[0];
        out->y = t[1];
        out->z = t[2];
    }
    void SetRot(SVec* rot);
    void Copy(const Matrix* m) {
        s32* to = (s32*)this;
        const s32* from = (const s32*)m;

        to[0] = from[0];
        to[1] = from[1];
        to[2] = from[2];
        to[3] = from[3];
        to[4] = from[4];
        *(Vec3*)t = *(Vec3*)m->t;
    }
};

/* MATRIX without the translation */
struct Matrix33 {
    s16 m[3][3];

    void SetRot(SVec* rot);
};

/* Directions of three lights */
struct LightMatrix {
    s16 m[3][3];
    s16 pad;

    LightMatrix() {
        s32* w = (s32*)this;
        w[1] = w[3] = 0;
        w[0] = w[2] = w[4] = 0x1000;
    }
    void Clear(s32 i) {
        m[i][0] = 0;
        m[i][1] = 0;
        m[i][2] = 0;
    }
    void Set(s32 i, const SVECTOR* v) {
        m[i][0] = v->vx;
        m[i][1] = v->vy;
        m[i][2] = v->vz;
    }
};

struct SVec2 {
    s16 x, y;

    void Set(s32 nx, s32 ny) { x = nx; y = ny; }
    s32 GetY() const { return y; }
};

struct SVec : public SVECTOR {
    void Set(s16 nx, s16 ny, s16 nz) {
        vx = nx;
        vy = ny;
        vz = nz;
    }
    void SetAngles(s32 nx, s32 ny, s32 nz) {
        vx = nx;
        vy = ny;
        vz = nz;
    }
    void Set(Vec3* v) {
        vz = v->z;
        *(s32*)&vx = (u16)v->x | (v->y << 16);
    }
    void Copy(const SVec* v) {
        vz = v->vz;
        *(s32*)&vx = *(s32*)&v->vx;
    }
    s16 GetY() { return vy; }
    void SetY(s16 n) { vy = n; }
    void AddY(const s16& n) { vy += n; }
    void SubY(const s16& n) { vy -= n; }
    void WrapY() { vy %= 4095; }
};

/* ---- lists ---- */

#include "link.h"
#include "tree.h"

class Link : public LinkBase {
public:
    void* owner;

    Link();
    Link(void* newOwner) {
        prev = this;
        next = this;
        owner = newOwner;
    }
    ~Link() { func_800450AC(); }
    void Remove() { func_800450AC(); }
};

/* ---- reference counting ---- */

class RefObj {
public:
    s32 refCount;

    RefObj() { refCount = 0; }
    void* operator new(size_t size) { return malloc3(size); }
    void operator delete(void* ptr) {
        if (ptr != NULL) {
            free3(ptr);
        }
    }
    virtual ~RefObj() {}
};

/* Smart pointer to a RefObj. The code is shared by all pointer types, so it
 * is instantiated for the base class only. */
template <class T>
class RefPtr {
public:
    T* ptr;

    void* operator new[](size_t size) { return malloc3(size); }
    void operator delete[](void* ptr) {
        if (ptr != NULL) {
            free3(ptr);
        }
    }
    RefPtr() { ptr = NULL; }
    ~RefPtr() { Release(); }

    void Assign(T* p);
    void Release();
    void Clear() {
        if (ptr != NULL) {
            if (--ptr->refCount == 0) {
                delete ptr;
            }
            ptr = NULL;
        }
    }
};

template <class T>
class Ref : public RefPtr<RefObj> {
public:
    Ref() {}
    Ref(T* p) { Assign(p); }

    T* operator->() { return (T*)ptr; }
    operator T*() { return (T*)ptr; }

    void operator=(T* p) {
        if (p != NULL) {
            Assign(p);
        }
    }

    void operator=(const Ref<T>& other) { Assign(other.ptr); }
    void Create() { *this = new T; }
};

/* ---- resources ---- */

#include "resource_list.h"
#include "material.h"

struct ModelData;
class ZTable;

/* Draw a model; without materials: the ones of the file */
extern "C" void func_80046D5C(ModelData* model, ZTable* ot, s32 pri, const Material* materials);


#include "model_data.h"

typedef ResourceList<ModelData> ModelFile;

class ResourceTable : public ModelFile {
public:
    ResourceTable();
    ~ResourceTable();
    ModelFile* func_8003183C(void* data); /* add */
    ModelFile* func_80031D18(ModelFile* file); /* remove */
    ModelFile* func_80031CF8(u32 id);                       /* find */
    void* operator new(size_t size) { return malloc3(size); }
    void operator delete(void* ptr);
};

extern ResourceTable* D_800C7664;

class Resource : public ResourceRef<ModelData> {
public:
    Material* materials; /* own copy, NULL: the ones of the file */

    Resource();
    Resource(Material* newMaterials) { materials = newMaterials; }
    ~Resource();
    ModelFile* func_80031C04(ModelFile* table, u32 id); /* load */
    ModelFile* func_80031BB4(ModelFile* table); /* free */
    s32 func_80031B10();                           /* copy the colors: they can be changed */
    void Load(u32 id) { func_80031C04(D_800C7664, id); }
    ModelFile* Free() { return func_80031BB4(D_800C7664); }
    ModelData* GetModel();
    void SetColor(s32 part, u8 r, u8 g, u8 b) {
        if (materials != NULL) {
            ((u8*)materials)[part * 8] = r;
            ((u8*)materials)[part * 8 + 1] = g;
            ((u8*)materials)[part * 8 + 2] = b;
        }
    }
    void Draw(void* ot, s32 pri) {
        if (info != NULL) {
            func_80046D5C(info, (ZTable*)ot, pri, materials);
        }
    }
};

/* ---- models ---- */

/* Place in the tree of models */
class ModelLink {
public:
    ChainNode node;
    class Model* owner;

    ModelLink(class Model* newOwner) { owner = newOwner; }
};

class Model : public RefObj {
public:
    s32 unk08;
    Matrix unk0C;
    Matrix local;
    ModelLink link;

    Model();
    virtual ~Model();
    void func_8004F26C();             /* leave the parent */
    s32 func_8004F2E0(Model* parent); /* set the parent */
    void func_8004F0E0(MATRIX* out, Model* base); /* matrix relative to base */
};

inline Matrix* GetLocal(Model* model) { return &model->local; }
inline Model* GetOwner(ModelLink* link) { return link->owner; }

inline Model* GetParent(Model* model) {
    ModelLink* parent = (ModelLink*)model->link.node.parent;

    return parent != NULL ? GetOwner(parent) : NULL;
}

#include "model_node.h"

class DrawObj;

struct ObjList {
    u8 unk00[8];
    u16 unk08;
    u16 flags;
    u8 unk0C[0x24];
    Link link;

    void Hide() { flags |= 8; flags &= ~2; }
    void Show() { flags |= 2; flags &= ~8; }

    void func_80032024(DrawObj* obj); /* insert */
};

class DrawObj : public Link {
public:
    Resource resource;
    Ref<Model> model;
    Ref<ModelNode> node;
    s32 unk1C;
    u32 flags; /* 1: visible */

    DrawObj();
    void* operator new[](size_t size) { return malloc3(size); }
    void operator delete[](void* ptr) {
        if (ptr != NULL) {
            free3(ptr);
        }
    }
    void Show() { flags |= 1; }
    void Hide() { flags &= ~1; }
    void AddTo(ObjList* list) { list->func_80032024(this); }
    void SetModel(const Ref<Model>& m) { model = m; }
    void ClearModel() { model.Clear(); }
    void ClearNode() { node.Clear(); }
};

template <class T>
struct List {
    Link glows;
    Link link;

    void Add(T* node);
    void AddGlow(T* node);
};

template <class T>
void List<T>::Add(T* node) {
    link.func_80044FE8(node);
}

template <class T>
void List<T>::AddGlow(T* node) {
    glows.func_80044FE8(node);
}

/* ---- tasks ---- */

#include "task.h"

/* ---- matrices ---- */

extern "C" {
void func_8002FBF8(MATRIX* m); /* multiply to the GTE matrix */
void func_80045F20(MATRIX* m); /* store the GTE matrix */
void func_80045FDC(MATRIX* m, s32 angle); /* rotate z */
void func_8004602C(MATRIX* m, s32 angle); /* rotate x */
void func_80045F84(MATRIX* m, s32 x, s32 y, s32 z); /* turn */
void func_800460CC(MATRIX* m, s32 x, s32 y, s32 z); /* scale */
void func_80045694(MATRIX* m, s32 x, s32 y, s32 z);  /* rotation matrix from angles */
void func_800452A4(MATRIX* m, s32 x, s32 y, s32 z);
void func_80045E88(MATRIX* m, s32 x, s32 y, s32 z);  /* translate */
void func_8004607C(MATRIX* m, s32 angle); /* rotate y */
VECTOR* func_80070270(VECTOR* in, MATRIX* m, VECTOR* out);
}

inline void Matrix33::SetRot(SVec* rot) { func_80045694((MATRIX*)this, rot->vx, rot->vy, rot->vz); }
inline void Matrix::SetRot(SVec* rot) { func_80045694(this, rot->vx, rot->vy, rot->vz); }

/* Sine table, 0 to 90 degrees */
extern s16 D_800C8C08[];

inline s32 Sin(s32 angle) {
    angle &= 0xFFF;
    if (angle <= 0x400) {
        return D_800C8C08[angle];
    } else if (angle <= 0x800) {
        return D_800C8C08[0x800 - angle];
    } else if (angle <= 0xC00) {
        return -D_800C8C08[angle - 0x800];
    } else {
        return -D_800C8C08[0x1000 - angle];
    }
}

inline s32 Cos(s32 angle) {
    angle &= 0xFFF;
    if (angle <= 0x400) {
        return D_800C8C08[0x400 - angle];
    } else if (angle <= 0x800) {
        return -D_800C8C08[angle - 0x400];
    } else if (angle <= 0xC00) {
        return -D_800C8C08[0xC00 - angle];
    } else {
        return D_800C8C08[angle - 0xC00];
    }
}

/* Moves a position along the ground */
inline void Move(Vec3* pos, s16 angle, s32 distance) {
    pos->x += Sin(angle) * distance >> 12;
    pos->z += Cos(angle) * distance >> 12;
}

/* ---- scenario ---- */

class Collider;

/* Attack a collider was hit with */
struct HitInfo {
    s8 wasHit;
    s8 range;     /* 4: normal */
    s16 weapon;
    s16 damage;
    s16 angle;    /* where it came from */
    Vec3 place;   /* of the attacker */
    s32 part;     /* that was hit, -1: any */
    Vec3* pos;    /* of the collider */
    s16* area;

    HitInfo();    /* func_80078CA4 */
    void SetOwner(Vec3* newPos, s16* newArea) {
        pos = newPos;
        area = newArea;
    }
    s32 GetRange() { return range; }
    s32 GetDamage() { return damage; }
};

/* Voices of a sound that follows an object */
struct Voice {
    s16 no; /* -1: none */
    s16 unk02;

    Voice() { no = -1; unk02 = -1; }
    ~Voice() { if (no != -1) func_8003A098(no); }

    void* operator new(size_t size) { return malloc3(size); }
};

#include "collider.h"

struct Player {
    u8 unk00[0x24];
    s16 motion;
    u8 unk26[0x16];
    s32 unk3C;
    u8 unk40[4];
    class Skeleton* unk44;
    class Skeleton* unk48;
    Vec3 pos;
    u8 unk58[0xC];
    SVec rot;
    u8 unk6C[0xC];
    Collider collider;
    u8 unkD0[0xB0];
    struct {
        u8 unk00[0xA];
        s16 unk0A;
    }* unk180;
    u8 unk184[0x10];
    s16 sector; /* part of the area */
    u8 unk196[0x14];
    s16 height;
    u8 unk1AC[0x24];
    s32 unk1D0;
    s32 unk1D4; /* flags */
    s32 action;
    u8 unk1DC[4];
    s32 unk1E0;
    u8 unk1E4[8];
    s32 time; /* in the step */
    s32 step; /* of the action */
    u8 unk1F4[8];
    s16 unk1FC;
    s16 unk1FE;
    u8 unk200[4];
    s16 unk204;
    s16 unk206;
    s16 nextArea;
    s16 nextAngle;
    Vec3 nextPos;
    u8 unk218[0x30];
    s8 unk248;
    u8 unk249[7];
    struct {
        u8 unk00[0x1C];
        u8 state;

        s32 IsVisible() {
            u8 n = state;
            s32 result = 0;

            if (n != 0) {
                result = n != 1;
            }
            return result;
        }
    }* light;
    u8 unk254[0x20];
    s16 unk274;
    u8 unk276[0x24];
    s16 routeIndex;
    s16 routeStart; /* number of its first point */
    u8 unk29E[2];
    s16* route; /* points of the area; ends with -1 */
    s16 unk2A4;
    u8 unk2A6[6];
    s32 unk2AC;

    void func_80087714(s16 area, s16 type, Vec3* pos, s16 angle);
};

/* Runs the script of a stage; its error messages call it "Scenario" */
class Scenario {
public:
    u8 unk00[0x10];
    s16 unk10;
    s16 step;     /* step the script is testing, -1: any */
    u8 unk14[2];
    s16 event;
    s16 mode;
    u8 unk1A[0xA];
    s16 unk24;
    u8 unk26[6];
    s32 frame; /* counts the frames */
    s32 unk30;
    s32 unk34;
    u8 unk38[0x10];
    Task* unk48; /* parent of the objects */
    s32 unk4C;
    u8 unk50[2];
    s16 cameraArea;
    Matrix camera;
    s8 unk74;
    s8 unk75;
    s8 unk76;
    u8 unk77[0xE1];
    s32 unk158;
    s32 unk15C;
    u8 unk160[0x1C];
    s32 unk17C;
    s32 unk180;
    u8 unk184[0xDC];
    Player* unk260;
    u8 unk264[0x44];
    struct {
        u8 unk00[0x58];
        struct {
            u8 unk00[0x30];
            struct {
                u8 unk00[0x16C];
                struct {
                    u8 unk00[0x18];
                    Model* model;
                }* unk16C;
            }* unk30;
        }* unk58;
    }* unk2A8;
    u8 unk2AC[0xE4];
    s32 unk390;
    s32 unk394;
    u8 unk398[0x30];
    s8 unk3C8;
    u8 unk3C9[3];

    Scenario(Task* parent, s32 id, s32 isDemo); /* func_8005911C */
    ~Scenario();                               /* func_8005952C */
    void* operator new(size_t size) { return malloc3(size); }
    void func_800657AC(); /* close */
    s32 func_800657FC();
    void func_80067140(s32 area, s32 door, s32, s32);
    void func_800676B8();
    void func_8005F018(s32);
    void func_8005FAD0(s32, s32);
    s32 func_800638D4(s32);
    s32 func_80063910(s32);
    s32 func_8006393C(s32, s32, s32);
    void func_80063A48(s32, s32);
    s32 func_80063A78(s32);
    s32 func_80063BD0(class ColliderBase* collider);
    s32 func_80063C58();
    s32 func_80064480();
    void func_80061600(s32);
    void func_80061690(s32);
    void func_8005F2AC(s32);
    s32 func_80063D14();
    void func_80063D4C(s32);
    void func_80063D84(s32, s32);
    void func_80063B0C(s32, s32, s32);
    void func_8006521C();
    void func_80065A54(void* enemy, s8* state); /* talk to an enemy */
    void func_80063E4C(s32 sound, Voice* voice, s32 area, Vec3* pos, s32);
    void func_80063ECC(s32 sound, s32 area, Vec3* pos, s32);
    void func_80063F30(s32 sound, s32, Vec3* pos);
    void func_80063F90(s32 sound, s32 volume, s32 area, Vec3* pos);
    void func_80064524(Matrix* m, s32 area, Matrix* out, s32 newArea); /* from one area to another */
    s32 func_80064644(s32 area, s32);
    s32 func_8006467C(s32 area, s32);
    s32 func_8005997C(ColliderBase* collider, s32); /* part of the area it is in */
    void func_8005973C(s32 area, s32 from, s32 fromArea, s32 to, struct WalkPath* path); /* find a route */
    void func_80064020(s32 sound, s32 volume);
    void func_80064050(s32);
    void func_800635D0(s32);
    void func_800636E8(s32);
    void func_80063664(s32);
    void func_80064800(s32);
    s32 func_800643C8();
    s32 func_800647BC(s32);
    void func_80066E94(const s16* path, s32, s32, s32, s32 angle, Vec3* pos, s32);
    void func_80062EF8(s32, s32, s32);
    void func_800639C0(s32);
    void func_80066434(s32, s32);
    void func_8006413C(s32);
    void func_800643F4(s32);
    void func_800645D0(MATRIX*, MATRIX*, s32);
    void func_8006473C(s32, s32, s32, s32);
    s32 func_800647CC(s32);
    s32 func_80061F14(s32, s32, s32);
    s32 func_800647C4(s32, s32);
    s32 func_800647E4(s32);
    s32 func_80064A50();
    s32 func_80064A68(s32);
    void func_80064CD0(s32, s32, s32, s32, s32, s32, s32);
    void func_80064D8C(const void*);
    s32 func_80064D94(s32, s32, s32);
    s32 func_80064E64(s32, s32);
    s32 func_80064F28(s32, s32);
    s32 func_80064F7C(s32, s32, s32);
    s32 func_800650BC(s32, s32, s32);
    s32 func_8006515C(s32, s32);
    void func_80065280(s32);
    void func_80065334(s32, s32);
    void func_80065358(s32, s32);
    s32 func_800653E8(s32, s32, s32);
    void func_800659D8();
    void func_800659EC(const char** lines, s32 duration);
    void func_80063B5C(s32, s32);
    void func_80065960();
    void func_80065BCC(s32, s32, Vec3* pos, s32, s32, s32);
    void func_80066174(s32);
    s32 func_80066194(s32);
    void func_800661B4(s32, const char* const* text);
    void func_80066F7C(s32, s32);
    void func_80065AD4(const char* const* text, s32);
    void func_80065C70(s32, s32, s32);
    s32 func_80065E14(s32);
    void func_80065E7C(s32);
    void func_80065ECC(s32);
    void func_80066038(s32, s32, Vec3* pos, s32, s32, s32);
    void func_800664DC(s32);
    void func_80066FFC(const void*, s32, s32, s32, s32);
    s32 func_8006ADEC();
    s32 func_8006BC58();
    void func_80065F7C(s32, s32, s32, s32, s32, s32);
    void func_80065B9C(s32);
    void func_80065CD4(s32, s32, s32);
    void func_80065F18(s32, s32, s32);
    void func_8006647C(s32);
    s32 func_8006676C(s32, s32, s32, s32);
    void func_8006697C(s32, s32, s32, s32);
    void func_80066954(s32);
    void func_800668FC(s32 r, s32 g, s32 b); /* light of the objects */
    void func_80064A20(s32);
    void func_80064450(s32);
    void func_800E1488(s32 n);
    void func_80066ADC(s32, s32);
    s32 func_80066840(); /* part of the area where the player is */
    void func_80066BD0(s32, s32);
    void func_80066DA0(const s16* path, s32, s32, s32, s32, s32);
    void func_80066CC4(s32, s32);
    void func_800670CC(s32);
    void func_80067208(s32, s32);
    void func_800672E8(s32, s32, s32);
    void func_800673E8(s32);
    void func_80069A98(s32);
    void func_80063AD4(s32);
    void func_8006C164(s32);
    s32 func_80069C04(); /* health of the player */
    void func_80069BB4();
    s16* func_80063054(); /* sounds of the enemies */
    void func_8006A168(s32, s32);
    void func_8006A574();
    void func_8006A5A0();
    void func_8006A5CC(s32 time);
    void func_8006A6F8(s32 time);
    s32 func_8006771C(s32, s32, MATRIX* m, Resource* resources);
    s32 func_800677F0(s32, s32, MATRIX* m, Resource* resources, s32 count);
    s32 func_800678A0(s32 area, s32, Vec3* pos, s32, s32, s32); /* priority of a point, <0: not visible */
    s16 func_80067920(s32, MATRIX* m);
    s32 func_800675A0();
    void func_800675E8(s32);
    s32 func_8006AD3C();
    s32 func_8006376C(s32);
    s32 func_80063C2C();
    void func_8006A7A4(s32, s32);
    s32 func_800658A8();
    void func_8005EDE8();
    void func_8005EB9C(const void* from, const void* to, s32);
    void func_80065DC8(s32 flag);
    void func_80065D78(s32 flag);
    void func_80066A9C(s32 x, s32 y, s32 z, s32, s32, s32);
    void func_8006B218(s32, s32, s32, s32);
    void func_8006B230(s32, s32, s32, s32);
    void func_8006B23C(s32, s32, s32, s32, s32, s32, s32, s32);
    void func_8006B274(s32);
    void func_8006B27C(s32);
    s32 func_8006C398();
    void func_800661D8(s32 file);
    void func_8006622C(s32, const char* const* text, s32, s32, s32);
    void func_800669B8(s32);
    void func_800669C0(s32, s32, s32, s32, s32);
    void func_800668D4(s32); /* of the camera */
    void func_800668E4(s32, s32 n);
    void func_80067688(s32, s32, s32, s32);
    s8 func_8006746C();
    void func_800654F0();
    s32 func_80064AE0();
    s32 func_80064B68();
    void func_80064B94(s32);
    void func_80067570(s32);
    void func_80062E08(s32, s32, s32);
    s32 func_80063A8C();
    void func_8006A108(s32, s32);
    void func_80064C1C(s32, s32, s32);
    s32 func_800617B8(const char* const* text, s32);
    void func_80061954(s32, s32, s32);
    s32 func_8006692C();
    void func_8005CE44();
    void func_800660DC(s32, s32, Vec3* pos, SVec* rot, s32, s32, s32);
    s32 func_8006501C(s32, s32);
    void func_80063500(s32);
    void func_8005A920(s32, s32, s32, s32, s32);
    void func_800637D4(s32, s32);
    void SetCamera(s32 area, Matrix* m) {
        cameraArea = area;
        camera.Copy(m);
    }
    Task* GetObjects() { return unk48; }
    void func_80063E08(Voice* voice);
    void func_80063FF8(s32 sound, Voice* voice);
    void func_8005A364(s32, Vec3* pos, s32, s16*, s16*, s32, s32);
    s32 func_80064424();
    s32 func_80062204();
    s32 func_80064EB8(s32, s32, s32);
    void func_8006A614();
    void func_8006A650();
    s32 func_8006A9D8(s32, s32);
    void func_8006AAC8(s32);
    s32 func_8006BCE0(s32 type, s32 no);
    void func_8005AA1C(s32, s32);
    void func_8005E5F0();
    s32 func_80064DD0(s32, s32);
    void func_800644F0(Vec3* pos, s32 area, Vec3* out, s32);
    void func_8005A6C4(s32, s32, const s16*, s32);
    void func_80066534(s32);
    void func_80066580();
    s32 func_80064E08(s32 door, s32 area);
    s32 func_80064EF0(s32 door, s32 area, s32);
    s32 func_80067AD4(s32 area, s32); /* flags of the view of another area */
    s32 func_80067A00(s32 area, Vec3* pos); /* the place is out of view */
    s32 func_80067B58(); /* the area stays loaded */
    s32 func_800677C0(s32, s32, MATRIX* m, s32, s32);
    s32 func_80059BC0(s32 area, s32, MATRIX* m, s32, s32, s32); /* prepare the GTE to draw, <0: not visible */
    void func_80064580(MATRIX*, MATRIX*, s32);
    ShortPos* func_800646FC(s32 area, s32 sector); /* middle of a part of an area */
};

extern Scenario* D_800CA2E4;

/* Inline tests and commands the stage scripts are written with */
inline void SetStep(s32 n) { D_800CA2E4->step = n; }
inline s32 IsStep() { return D_800CA2E4->func_80064424() == D_800CA2E4->step || D_800CA2E4->step == -1; }
inline s32 IsEnd() { return D_800CA2E4->mode == 2 || (D_800CA2E4->event == 12 && D_800CA2E4->step != -1); }
inline s32 IsStepStart() { return D_800CA2E4->mode == 0 || (D_800CA2E4->event == 10 && D_800CA2E4->step != -1); }
inline s32 IsStepMain() { return D_800CA2E4->mode == 1 || (D_800CA2E4->event == 11 && D_800CA2E4->step != -1); }
inline s32 IsCommand(s32 n) { return D_800CA2E4->func_800643C8() == n; }
inline s32 GetLevel() { return D_800CA2E4->func_80064A50(); } /* difficulty */
/* unk1D4 of the player */
struct PlayerFlags {
    u8 unk0;
    u8 isLocked : 1;
};

inline s32 CanLockPlayer() {
    s32 result = 0;
    Player* player = D_800CA2E4->unk260;

    if (player->unk1D0 == 3 && !((PlayerFlags*)&player->unk1D4)->isLocked) {
        result = 1;
    }
    return result;
}
inline s32 IsAlarm() { return D_800CA2E4->func_80063A78(9) && D_800CA2E4->unk260->unk1D0 == 3; }
inline s32 IsAction(s32 n) { return D_800CA2E4->func_8006676C(n, -1, -1, -1); }

/* ---- game flags ---- */

#include "flag_table.h"

/* ---- textures ---- */

struct TextureInfo {
    u8 mode; /* 0: 4 bit, 1: 8 bit, 2: 16 bit */
    u16 clut;
    u16 tpage;
    u8 u, v;
    s16 w, h;

    s32 GetWidth();
    s32 GetHeight();
    /* Place in the video memory */
    s32 GetX() { return (u >> (2 - mode)) + ((tpage << 6) & 0x3FF); }
    s32 GetY() { return v + ((tpage << 4) & 0x100); }
};

typedef ResourceList<TextureInfo> TextureFile;

class TextureTable : public TextureFile {
public:
    TextureTable();
    ~TextureTable();
    void* operator new(size_t size) { return malloc3(size); }
    void operator delete(void* ptr) {
        if (ptr != NULL) {
            free3(ptr);
        }
    }
    TextureFile* func_8002F164(TextureFile* file); /* remove */
    TextureFile* func_8002F184(u32 id);                          /* the same */
    /* Add; the pictures in the format of the SDK, with "EOF" behind, go to the video memory */
    TextureFile* func_8002F1A4(void* data, u32* pictures);
};

extern TextureTable* D_800C765C;

class Texture : public ResourceRef<TextureInfo> {
public:
    Texture();
    ~Texture();
    TextureFile* func_8002F074(TextureFile* table, u32 id); /* load */
    TextureFile* func_8002F054(TextureFile* table);         /* free */
    s16 GetWidth() { return info->w << (2 - info->mode); }
    s16 GetHeight() { return info->h; }
    s32 GetClut() { return info->clut; }
    s32 GetClut(s32 no) { return info->clut + (no << 6); }
    void Load(u32 id) { func_8002F074(D_800C765C, id); }
};

/* ---- primitives ---- */

class PolyFT4 : public POLY_FT4 {
public:
    void Init(u8 newCode, u32 len) {
        *(u32*)&tag = (len << 24) | 0xFFFFFF;
        code = newCode;
    }
    PolyFT4() { Init(0x2C, 9); }
    void* operator new[](size_t size) { return malloc3(size); }
    void operator delete[](void* ptr) { free3(ptr); }

    void SetRGB(s32 r, s32 g, s32 b) { r0 = r; g0 = g; b0 = b; }
    void SetTPage(s32 n) { tpage = n; }
    void SetClut(s32 n) { clut = n; }
    void SetUV0(s32 u, s32 v) { u0 = u; v0 = v; }
    void SetUV1(s32 u, s32 v) { u1 = u; v1 = v; }
    void SetUV2(s32 u, s32 v) { u2 = u; v2 = v; }
    void SetUV3(s32 u, s32 v) { u3 = u; v3 = v; }
    void SetXY0(s32 x, s32 y) { x0 = x; y0 = y; }
    void SetXY1(s32 x, s32 y) { x1 = x; y1 = y; }
    void SetXY2(s32 x, s32 y) { x2 = x; y2 = y; }
    void SetXY3(s32 x, s32 y) { x3 = x; y3 = y; }
};

/* Double buffered ordering table */
class OrderTableBase {
public:
    u8 unk00[0xA];
    u16 buffer;

    virtual ~OrderTableBase();
};

class OrderTable : public OrderTableBase {
public:
    s32 unk10[3];
    u32* ot[2];
    s32 unk24;

    OrderTable(s32 pri, s32 len, s32);
    s32 func_80046ACC(s32 z); /* <0: too far */
    u32* func_80046B18(s32 z); /* tag of the depth, NULL: too far */
    u32* GetTag(s32 pri) { return &ot[buffer & 1][pri]; }
    virtual ~OrderTable();
    void func_80046990(s32, u32 addr);
    void* operator new(size_t size) { return malloc3(size); }
};

/* Position and lens of the camera of a world */
struct ViewPoint : public Matrix {
    SVec sides[4];  /* normals of the planes at the sides of the view */
    Vec3 min;       /* box around the part of the world that is visible */
    Vec3 max;
    Vec3 middle;    /* the positions are relative to it */
    Vec3 pos;
    s32 left;       /* sides at the far plane */
    s32 top;
    s32 right;
    s32 bottom;
    u16 nearZ;
    u16 farZ;
    u32 distance;

    ViewPoint();
    void func_8004D644(u32 zoom, u32 distance, s32 nearZ, s32 farZ); /* lens */
    void SetZoom(s32 zoom) { func_8004D644(zoom, distance, nearZ, farZ); }
};

struct World {
    u8 unk00[0x1C];
    Model* camera;
    ObjList objects;
    OrderTable table;
    OrderTable back; /* drawn before the rest */
    List<Link> nodes;
    u8 unkC4[8];
    ViewPoint view;
    u8 unk154[4];
    s32 fade; /* object that fades the screen */
    u8 unk15C[0x290];
    s32 fade2; /* another one, drawn in front */
    u8 unk3F0[0x290];
    OrderTable front; /* drawn after the rest */

    World(s32 near, s32 far, s32, s32, Task* parent, s32 id);
    void* operator new(size_t size) { return malloc3(size); }
};

#include "vibrator.h"

extern World* D_800C8004;

extern "C" s32 func_80037130(World* world);
extern "C" s32 func_80037138(World* world);
extern "C" void func_8004EBD0(void* fade, s32 from, s32 to, s32 frames, s32, s32, s32, s32);

inline ObjList* GetObjects() { return &D_800C8004->objects; }
inline OrderTable* GetScreenTable() { return &D_800C8004->table; }

/* ---- files and disc ---- */

#include "disc_drive.h"
#include "file_loader.h"

/* ---- debugging ---- */

#include "debug_printer.h"

/* It prints nothing in this version */
inline void PrintDebug(s32, const char*, ...) {}

/* ---- pads ---- */

#include "pads.h"

inline void DrawModel(void* ot, Resource* model, s32 pri) {
    if (model->info != NULL) {
        func_80046D5C(model->info, (ZTable*)ot, pri, model->materials);
    }
}

#include "screen.h"
#include "flat_poly.h"
#include "play_camera.h"

inline void GetCameraPos(Vec3* out) {
    PlayCamera* camera = D_800CC5FC;

    out->x = camera->pos.x;
    out->y = camera->pos.y;
    out->z = camera->pos.z;
}
inline void GetCameraAngles(SVec* out) { out->Copy(&D_800CC5FC->rot); }
#include "main_program.h"

/* ---- collision ---- */

struct Cylinder {
    Vec3 pos;
    s16 radius;
    s16 height;
};

class BoxPlatform;

/* Nearest thing on a line */
struct LineHit {
    s32 distance;
    s16 unk04;
    s16 unk06;
    s32 unk08;
    s32 unk0C;
    s32 unk10;
    s32 unk14;
    Vec3 pos;
    ColliderBase* unk24;
    s32 unk28;

    void Reset() {
        unk08 = 0;
        unk10 = 0;
        unk14 = 0;
        unk0C = 0;
        distance = 0x7FFFFFFF;
        unk04 = -1;
        unk06 = -1;
    }
    void Clear() {
        Reset();
        unk28 = 0;
        unk24 = NULL;
    }
    LineHit() {
        Reset();
        Clear();
    }
    s32 GetKind() { return unk24 != NULL ? unk24->kind : -1; } /* -1: nothing */
    s32 IsKind(s32 n) {
        s32 result = 0;

        if (unk24 != NULL) {
            result = unk24->kind == n;
        }
        return result;
    }
};

/* Model of an area */
class ModelRef {
public:
    Model* ptr;

    ModelRef() { ptr = NULL; }
    ~ModelRef() { Release(); }
    void Release(); /* func_80077BE0 */
    operator Model*() { return ptr; }
    Model* operator->() { return ptr; }
};

class CollisionManager {
public:
    ColliderList* areas;
    ColliderList* colliders; /* the player and the enemies */
    ColliderList* unk08;
    ColliderList* platforms;
    ColliderList* unk10;
    ColliderList* unk14;
    ColliderList* unk18[3];
    ColliderList* unk24;
    ColliderList* unk28;
    ColliderList* boxes;
    ModelRef models[32]; /* of the areas */
    s16 isInside; /* walls are only searched close to the line */
    s16 unkB2;
    /* what func_80072B40 works with */
    struct {
        s32 area;
        Vec3* from;
        Vec3* to;
        LineHit* hit;
        ColliderBase* self;
        s32 mask;
        ColliderBase* result;
    } line;
    /* func_80074050 */
    struct {
        ColliderBase* body;
        s16 angle;
        s32 range;
        LineHit* hit;
        s32 mask;
        s32 result;
    } push;
    /* func_800717A8 */
    struct {
        s32 area;
        Vec3* pos;
        s32 depth;
        LineHit* hit;
        s32 result;
    } floor;

    void SetLine(s32 area, Vec3* from, Vec3* to, LineHit* hit, ColliderBase* self, s32 mask) {
        line.area = area;
        line.from = from;
        line.to = to;
        line.hit = hit;
        line.self = self;
        line.mask = mask;
    }
    void SetPush(ColliderBase* body, s16 angle, s32 range, LineHit* hit, s32 mask) {
        push.body = body;
        push.angle = angle;
        push.range = range;
        push.hit = hit;
        push.mask = mask;
    }
    Model* GetModel(s32 no) { return models[no]; }

    void func_80075E7C(MATRIX* m, MATRIX* out, s32 area); /* to the position in the world */
    void func_80076044(MATRIX* m, MATRIX* out, s32 area); /* from the position in the world */
    void func_800758C4(MATRIX* m, s32 area, MATRIX* out, s32 newArea); /* from one area to another */
    void func_80075BD4(Vec3* pos, s32 area, Vec3* out, s32 newArea); /* to the position in another area */
    s32 func_80076830(ColliderBase* collider, LineHit* hit); /* floor */
    void func_800769EC(ColliderBase* collider); /* remove */
    void func_80076A0C(ColliderBase* collider); /* add to unk28 */
    void func_80076A58(ColliderBase* collider); /* remove */
    void func_80076A78(ColliderBase* collider); /* add to unk24 */
    void func_80076AC4(ColliderBase* collider); /* remove */
    void func_80076AE4(ColliderBase* collider); /* add to unk10 */
    void func_80076CE0(ColliderBase* collider); /* add to unk14 */
    ~CollisionManager(); /* func_80071510 */
    void operator delete(void* ptr) {
        if (ptr != NULL) {
            free3(ptr);
        }
    }
    void func_8007666C(const s32& area, Vec3* from, Vec3* to, LineHit* hit, ColliderBase* self, const s32& mask); /* set the line */
    void func_80076C74(ColliderBase* collider); /* remove */
    s32 func_80076948(const s32& area, Vec3* pos, const s32& range, LineHit* hit);
    ColliderBase* func_8007669C(const s32& area, Vec3* from, Vec3* to, LineHit* hit, ColliderBase* self, const s32& mask);
    s32 func_800769B0(s32 area, Vec3* pos, s16 range, LineHit* hit); /* floor under a point */
    void func_80076D2C(ColliderBase* collider); /* remove it */
    void func_80076D4C(ColliderBase* collider); /* add the one of an area */
    void func_80076B9C(Platform* platform); /* remove */
    void func_80076BBC(Platform* platform); /* add */
    void func_80076B30(BoxPlatform* collider); /* remove */
    void func_80076B50(BoxPlatform* collider); /* add */
    void func_80076C08(Collider* collider); /* remove */
    void func_80076C28(Collider* collider); /* add */
    void func_80076C94(ColliderBase* collider); /* add */
    Collider* func_80076704(const s32& area, Cylinder* cylinder, const s16& height, const s16& range, Collider* self);
};

extern CollisionManager* D_800CB61C;

template <class T>
inline void RefPtr<T>::Release() {
    if (ptr != NULL) {
        if (--ptr->refCount == 0) {
            delete ptr;
        }
        ptr = NULL;
    }
}

#endif /* GAME_H */
