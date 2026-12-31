#include "gl_26/burst.h"

Burst::Burst(Matrix* m, s8 area, s8 kind) : Task(D_800CA374, 0x91, 2)
{
    u32 models[] = { 0xC010000, 0xC010004, 0xC010005 };

    matrix.Copy(m);
    this->kind = kind;
    this->area = area;
    model.func_80031C04(D_800C7664, models[kind]);
    switch (this->kind)
    {
    case LIGHT:
        time = 7;
        scale = 5000;
        brightness = 127;
        break;
    case PIECE1:
    case PIECE2:
        time = 10;
        scale = 6000;
        speedX = (rand() - 0x3FFF) % 150;
        speedY = -(rand() % 80);
        speedZ = (rand() - 0x3FFF) % 150;
        break;
    }
}

inline void SetColor(Resource* model, s8 n)
{
    ModelData* data = model->GetModel();

    ((s8*)data->color)[0] = n;
    ((s8*)data->color)[1] = n;
    ((s8*)data->color)[2] = n;
}

void Burst::Move()
{
    switch (kind)
    {
    case LIGHT:
    {
        scale += 3000;
        ModelData* data = model.GetModel();
        s32 n = brightness;
        ((s8*)data->color)[0] = n;
        ((s8*)data->color)[1] = n;
        ((s8*)data->color)[2] = n;
        brightness -= 18;
        break;
    }
    case PIECE1:
    case PIECE2:
        matrix.t[0] += speedX;
        matrix.t[1] += speedY;
        matrix.t[2] += speedZ;
        func_80045F84(&matrix, 330, 330, 330);
        break;
    }
}

s32 Burst::Update()
{
    if (--time < 0)
    {
        return 2;
    }
    Move();

    Matrix m = matrix;
    func_800460CC(&m, scale, scale, scale);
    s32 pri = D_800CA2E4->func_800677F0(area, 0, &m, &model, 1);
    if (pri >= 0)
    {
        DrawModel((u8*)D_800C74D4->world + 0x20, &model, pri);
    }
    return 0;
}

Burst::~Burst() {}

inline ModelData* Resource::GetModel() { return info; }
