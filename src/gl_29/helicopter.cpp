#include "helicopter.h"
#include "event_screen.h"
#include "gte_ext.h"
#include "gunner.h"
#include "panel.h"

extern "C" void func_8002F5D0(s32 r, s32 g, s32 b);

/* Limits of the distance and the speed when it attacks */
s16 D_800E9A50[2][8] = {
    { 2800, 10000, 400, 3000, 0x1000, 0x1000, 0x400, 0x4C0 },
    { 2800, 8000, 400, 3000, 0x1000, 0x1000, 0x400, 0x100 },
};

PrimXY D_800E9A70[Target::PARTS][4] = {
    { { -260, -260 }, { 260, -260 }, { -260, 260 }, { 260, 260 } },
    { { -270, -270 }, { 270, -270 }, { -270, 270 }, { 270, 270 } },
    { { -160, -160 }, { 160, -160 }, { -160, 160 }, { 160, 160 } },
};

s16 D_800E9AA0[Target::PARTS][3] = { { 0, 0, 900 }, { 0, 0, 400 }, { 0, 0, -100 } };

inline void LoadVertex0(s32 xy, s32 z);
inline void LoadVertex1(s32 xy, s32 z);
inline void LoadVertex2(s32 xy, s32 z);

inline void CopyVec(Vec3* to, const Vec3* from) {
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

inline void SetBox(FlatPoly* poly, s32 left, s32 top, s32 right, s32 bottom) {
    poly->xy0.Set(left, top);
    poly->xy1.Set(right, top);
    poly->xy2.Set(left, bottom);
    poly->xy3.Set(right, bottom);
}

inline void SetPicture(QuadPoly* poly, s32 left, s32 top, s32 right, s32 bottom) {
    poly->uv0.u = left;
    poly->uv0.v = top;
    poly->uv1.u = right;
    poly->uv1.v = top;
    poly->uv2.u = left;
    poly->uv2.v = bottom;
    poly->uv3.u = right;
    poly->uv3.v = bottom;
}

inline s32 GetRight(Texture* t) { return t->info->GetWidth() * 4 - 1; }

inline s32 GetBottom(Texture* t) { return t->info->GetHeight() - 1; }

inline void Create(Ref<Model>& model) { model = new Model; }

Helicopter::Helicopter(Task* parent, s32 id, Vec3* newPos, s32 newPath, s32 newNo) : Task(parent, id, 2) {
    no = newNo;
    D_800E9920[newNo].alive = 1;
    Create(models[0]);
    Create(models[1]);
    Create(models[2]);
    Create(models[3]);
    models[0]->func_8004F2E0(D_800CB61C->root);
    models[1]->func_8004F2E0(models[0]);
    models[2]->func_8004F2E0(models[0]);
    models[3]->func_8004F2E0(models[0]);

    Ref<ModelNode> node;
    node = new ModelNode;
    node->model = models[0];
    D_800C8004->nodes.Add(&node->link);
    GetObjects()->func_80032024(&objects[0]);
    GetObjects()->func_80032024(&objects[1]);
    GetObjects()->func_80032024(&objects[2]);
    GetObjects()->func_80032024(&objects[3]);
    GetObjects()->func_80032024(&objects[4]);
    GetObjects()->func_80032024(&objects[5]);
    GetObjects()->func_80032024(&objects[6]);
    objects[0].node = node;
    objects[1].node = node;
    objects[2].node = node;
    objects[3].node = node;
    objects[4].node = node;
    objects[5].node = node;
    objects[6].node = node;
    objects[0].model = models[0];
    objects[1].model = models[0];
    objects[2].model = models[0];
    objects[3].model = models[3];
    objects[4].model = models[3];
    objects[5].model = models[1];
    objects[6].model = models[2];
    objects[0].resource.func_80031C04(D_800C7664, 0x14520000);
    objects[1].resource.func_80031C04(D_800C7664, 0x14520001);
    objects[2].resource.func_80031C04(D_800C7664, 0x14520002);
    objects[3].resource.func_80031C04(D_800C7664, 0x14520003);
    objects[4].resource.func_80031C04(D_800C7664, 0x14520004);
    objects[5].resource.func_80031C04(D_800C7664, 0x14520005);
    objects[6].resource.func_80031C04(D_800C7664, 0x14520007);
    swayX = swayY = swayZ = roll = 0;
    path = newPath;
    unk1A4[0] = 0;
    unk184[0] = 0;
    unk184[1] = 0;
    unk184[2] = 0;
    unk184[3] = 0;
    unk19C = 0;
    CopyVec(&pos, newPos);
    rot.Set(0, 0, 0);
    Reset();
    SetMark();
    state = 0;
}

Helicopter::~Helicopter() {
    D_800E9920[no].alive = 0;
    if (D_800E9A24->time != 0) {
        s32 count = D_800C5640->func_8001CD34(0x32000002);

        D_800C5640->func_8001CDEC(0x32000002, count + 1);
        D_800CA2E4->func_80064800(1);
    }
}

INCLUDE_ASM("../asm/gl_29/nonmatchings/gl_29/helicopter", Update__10Helicopter);

inline void MoveDot(Vec3* dot, s16 angle, s32 distance) {
    dot->x += Sin(angle) * distance >> 12;
    dot->z += Cos(angle) * distance >> 12;
}

void Helicopter::DrawDot() {
    s32 distance = SquareRoot0((pos.x - 200) * (pos.x - 200) + (pos.z + 2800) * (pos.z + 2800));

    D_800E9920[no].distance = distance;
    if (D_800E9920[no].distance < 9500 && D_800E9920[no].lastDistance >= 9500 && D_800E9A24->time != 0) {
        D_800CA2E4->func_80064050(0x269);
    }
    D_800E9920[no].lastDistance = D_800E9920[no].distance;

    distance = distance * 26 / 30000;
    if (distance < 27) {
        Vec3 dot;

        if (distance >= 14) {
            color.Set(255, 255, 0);
        } else {
            color.Set(255, 60, 50);
        }
        s32 angle = ratan2(pos.x - 200, pos.z + 2800) - 0x800;
        s32 turn = D_800E99F8 - angle;
        dot.Set(0, 0, 0);
        MoveDot(&dot, turn, distance);
        s32 x = dot.x;
        s32 z = dot.z;
        FlatPoly* poly = &dots[GetPrimTable()->buffer & 1];
        poly->SetRGB(color.r, color.g, color.b);
        SetBox(poly, x - 1, z + 86, x + 1, z + 88);
        poly->Add(GetPrimTable()->GetTag(0));
    }
}

void Helicopter::SetMark() {
    s8 u, v;
    Texture texture;

    texture.func_8002F074(D_800C765C, 0x28020008);
    s32 tpage = texture.info->tpage;
    s32 newClut = texture.info->clut;
    clut = newClut;
    s32 left = texture.info->u;
    s32 top = texture.info->v;
    u = left;
    v = top;
    s32 w = GetRight(&texture);
    s16 right = u + w;
    if (right >= 0x100) {
        right--;
    }
    s32 h = texture.info->GetHeight() - 1;
    s16 bottom = v + h;
    if (bottom >= 0x100) {
        bottom--;
    }
    s8 u1 = right;
    s8 v1 = bottom;
    SetPicture(&marks[0], u, v, u1, v1);
    marks[0].SetTPage(tpage);
    marks[0].SetSemiTrans();
    marks[0].SetClut(newClut);
    marks[0].SetRGB(0x80, 0x80, 0x80);
    marks[1] = marks[0];
    blink = 0;
}

inline void StoreXY3(PrimXY* xy) { gte_stsxy3c(xy); }

inline void Rotate(Vec3* v, Matrix* m) {
    Rotation r = *(Rotation*)m;

    func_80070270((VECTOR*)v, (MATRIX*)&r, (VECTOR*)v);
}

inline Vec3* GetTrans(Matrix* m) { return (Vec3*)m->t; }

inline void AddVec(Vec3& to, const Vec3& v) {
    to.x += v.x;
    to.y += v.y;
    to.z += v.z;
}

inline s32 Pack(PrimXY* p) { return (u16)p->x | p->y << 16; }

void Helicopter::DrawMark() {
    QuadPoly* poly = &marks[GetPrimTable()->buffer & 1];
    Matrix m;
    Matrix base;
    Vec3 v;

    func_80045694(&m, rot.vx, rot.vy, rot.vz);
    m.SetTrans(pos.x, pos.y, pos.z);
    func_8004602C(&m, swayX);
    func_8004607C(&m, swayY);
    func_80045FDC(&m, swayZ + roll);
    base.Copy(&m);

    v.Set(0, 0, 880);
    Rotate(&v, &m);
    AddVec(v, *GetTrans(&m));
    D_800E9920[no].pos[0] = v;
    v.Set(0, 0, 400);
    Rotate(&v, &m);
    AddVec(v, *GetTrans(&m));
    D_800E9920[no].pos[1] = v;
    v.Set(0, 0, -100);
    Rotate(&v, &m);
    AddVec(v, *GetTrans(&m));
    D_800E9920[no].pos[2] = v;

    PrimXY xy[8];
    Matrix part;
    s32 otz;

    D_800CA2E4->func_80059BC0(7, 0, &m, 0, 0, 1);
    LoadVertex0(0, 600);
    LoadVertex1(0, 600);
    LoadVertex2(0, 600);
    gte_rtpt();
    gte_stsxy3c(&xy[0]);
    gte_avsz3();
    gte_stszotz(&otz);
    gte_stsxy3c(&xy[0]);

    s16 x = xy[0].x;
    s16 y = xy[0].y;
    if (abs(xy[0].x) < 36 && xy[0].y < 13 && xy[0].y >= -35) {
        blink++;
        poly->SetClut(clut + ((blink << 5) & 0x40));
    } else {
        poly->SetClut(clut);
    }
    poly->xy0.Set(x - 20, y - 16);
    poly->xy1.Set(x + 20, y - 16);
    poly->xy2.Set(x - 20, y + 16);
    poly->xy3.Set(x + 20, y + 16);
    AddQuad(GetPrimTable(), poly, 150, 0);

    for (s32 i = 0; i < Target::PARTS; i++) {
        part.Copy(&base);
        func_80045E88(&part, D_800E9AA0[i][0], D_800E9AA0[i][1], D_800E9AA0[i][2]);
        D_800CA2E4->func_80059BC0(7, 0, &part, 0, 0, 1);
        func_8002F5D0(0, 0, 0);
        PrimXY* corners = D_800E9A70[i];
        LoadVertex0(Pack(&corners[0]), 0);
        gte_rtpt();
        StoreXY3(&D_800E9920[no].boxes[i][0]);
        LoadVertex0(Pack(&corners[1]), 0);
        LoadVertex1(Pack(&corners[2]), 0);
        LoadVertex2(Pack(&corners[3]), 0);
        gte_rtpt_b();
        StoreXY3(&D_800E9920[no].boxes[i][1]);
    }
}

void Helicopter::Reset() {
    color.Set(255, 255, 0);
    unk1D0 = 0;
    unk1D2 = 0;
}

inline void LoadVertex0(s32 xy, s32 z) {
    gte_ldVXY0(xy);
    gte_ldVZ0(z);
}

inline void LoadVertex1(s32 xy, s32 z) {
    gte_ldVXY1(xy);
    gte_ldVZ1(z);
}

inline void LoadVertex2(s32 xy, s32 z) {
    gte_ldVXY2(xy);
    gte_ldVZ2(z);
}

inline s32 TextureInfo::GetWidth() { return w; }

inline s32 TextureInfo::GetHeight() { return h; }

/* The compiled code differs in the order of two instructions */
INCLUDE_ASM("../asm/gl_29/nonmatchings/gl_29/helicopter", DrawMark__10Helicopter);
