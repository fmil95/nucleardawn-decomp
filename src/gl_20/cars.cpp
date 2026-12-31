#include "gl_20/cars.h"
#include "gl_20/rail_table.h"
#include "main/event_screen.h"
#include "gte_ext.h"

#ifdef PLATFORM_PC
/* The main program calls them, so they have to be somewhere */
void (PlayerTrain::*nd_free_all)() = &PlayerTrain::FreeAll;
void (PlayerTrain::*nd_reload)(s32) = &PlayerTrain::Reload;
#endif

void Car::Init(const CarInfo* info, s32 newArea, World* world, s32 bank)
{
    Free();
    area = newArea;
    nodeCount = 1;
    while (info->nodes[nodeCount].up >= 0)
    {
        nodeCount++;
    }
    nodes = new Ref<Model>[nodeCount];
    nodes[0].Create();
    nodes[0]->func_8004F2E0(world->camera);
    for (u32 i = 1; i < nodeCount; i++)
    {
        nodes[i].Create();
        nodes[i]->func_8004F2E0(nodes[i - info->nodes[i].up]);
        func_80045694(&nodes[i]->local, info->nodes[i].rx, info->nodes[i].ry, info->nodes[i].rz);
        nodes[i]->local.SetTrans(info->nodes[i].x, info->nodes[i].y, info->nodes[i].z);
    }
    root.Create();
    root->model = nodes[0];
    world->nodes.Add(&root->link);
    pos.Set(info->nodes);
    back = info->unk10;
    front = info->unk12;
    farCount = 0;
    nearCount = 0;
    while (info->farParts[farCount].model != 0)
    {
        farCount++;
    }
    while (info->nearParts[nearCount].model != 0)
    {
        nearCount++;
    }
    s32 n = farCount;
    if (n != 0)
    {
        farParts = new DrawObj[n];
        do
        {
            n--;
            farParts[n].resource.Load((bank | info->farParts[n].model) - 1);
            farParts[n].unk1C = info->farParts[n].pri * 2;
            farParts[n].node = root;
            farParts[n].AddTo(&world->objects);
            farParts[n].SetModel(nodes[info->farParts[n].node]);
        } while (n != 0);
    }
    n = nearCount;
    if (n != 0)
    {
        nearParts = new DrawObj[n];
        do
        {
            n--;
            nearParts[n].resource.Load((bank | info->nearParts[n].model) - 1);
            nearParts[n].unk1C = info->nearParts[n].pri * 2;
            nearParts[n].node = root;
            nearParts[n].AddTo(&world->objects);
            nearParts[n].SetModel(nodes[info->nearParts[n].node]);
        } while (n != 0);
    }
    if (info->shape != 0)
    {
        HitShape shape;

        shape.Load(D_800CA5B8, info->shape);
        collider = D_800CA2F4[area]->collider;
        collider->func_80076D98(&shape);
        collider->SetOwner(area);
        D_800CB61C->func_80076D4C(collider);
    }
    else
    {
        collider = NULL;
    }
}

void Car::Free()
{
    if (collider != NULL && D_800CA2F4[area] != NULL)
    {
        Matrix m;

        m.Identity();
        collider->SetMatrix(&m);
        collider->SetModelMatrix(&m);
        collider->Disable();
    }
    if (nearCount != 0)
    {
        delete[] nearParts;
        nearCount = 0;
    }
    if (farCount != 0)
    {
        delete[] farParts;
        farCount = 0;
    }
    root.Clear();
    if (nodes != NULL)
    {
        delete[] nodes;
    }
    nodes = NULL;
}

inline Vec3* GetTrans(MATRIX* m) { return (Vec3*)m->t; }

inline s32 GetViewZ()
{
    s32 z;

    gte_getTRZ(z);
    return z;
}

/* Shows the parts for the distance of the car */
void Car::ShowParts(MATRIX* view)
{
    s32 isFar;
    s32 isNear;
    DrawObj* part;
    DrawObj* end;

    SetView(view);
    func_8004DF6C(view, *GetTrans(&nodes[0]->local));
    if (func_8004E19C(view, 3292))
    {
        s32 z = GetViewZ();

        if (z < 10800)
        {
            isNear = 1;
            isFar = 0;
        }
        else if (z <= 24000)
        {
            isNear = 0;
            isFar = 1;
        }
        else
        {
            isNear = 0;
            isFar = 0;
        }
    }
    else
    {
        isNear = 0;
        isFar = 0;
    }
    part = farParts;
    end = part + farCount;
    if (isFar)
    {
        for (; part < end; part++)
        {
            DrawObj* p = part;
            p->Show();
        }
    }
    else
    {
        for (; part < end; part++)
        {
            DrawObj* p = part;
            p->Hide();
        }
    }
    part = nearParts;
    end = part + nearCount;
    if (isNear)
    {
        for (; part < end; part++)
        {
            DrawObj* p = part;
            p->Show();
        }
    }
    else
    {
        for (; part < end; part++)
        {
            DrawObj* p = part;
            p->Hide();
        }
    }
}

void Car::MoveCollider(Matrix* m)
{
    if (collider != NULL)
    {
        collider->SetMatrix(m);
        collider->SetModelMatrix(m);
        collider->SetRadius(6000);
        collider->SetHeight(3200);
        collider->SetAngle(0);
        collider->Enable();
    }
}

s32 PlayerTrain::Update()
{
    ride.func_800372C8(speed, cars, count);
    UpdateCars();
    if (GetFlag(3))
    {
        ride.track.info->func_80037820((ZTable*)&D_800C8004->objects, &D_800C8004->view, D_800E0DE8[kind]);
    }
    if (GetFlag(4))
    {
        if (time <= 0)
        {
            D_800C5640->func_8001CE18(0x6A0, 2);
            return 2;
        }
        time--;
        if (speed < 600)
        {
            speed++;
        }
    }
    else if (D_800C5640->func_8001CD64(0x6A0))
    {
        time = 400;
        flags |= 0x10;
    }
    for (s32 i = doorCount; i > 0;)
    {
        i--;
        doors[i].Update();
    }
    return 0;
}

#define ADD_DOOR(no, node, flag, frame, closed, open, isTurned)                          \
    for (s32 i = count; i > 0;)                                                          \
    {                                                                                    \
        i--;                                                                             \
        s32 area = cars[i].area;                                                         \
        if (area == no)                                                                  \
        {                                                                                \
            doors[doorCount].Init(&cars[i], node, flag, frame, closed, open, isTurned);  \
            doorCount++;                                                                 \
            break;                                                                       \
        }                                                                                \
    }

void PlayerTrain::AddDoors()
{
    doorCount = 0;
    ADD_DOOR(3, 0, 0x668, 0x08060038, 0x08060039, 0x0806003A, 0)
    ADD_DOOR(5, 0, 0x669, 0x08060038, 0x08060039, 0x0806003A, 0)
    ADD_DOOR(6, 1, 0x66A, 0x0806003C, 0x0806003E, 0x08060040, 0)
    ADD_DOOR(8, 1, 0x66A, 0x0806003C, 0x0806003E, 0x0806003F, 1)
    ADD_DOOR(10, 0, 0x66B, 0x08060038, 0x08060039, 0x0806003A, 0)
}

void PlayerTrain::AddDoors2()
{
    doorCount = 0;
    ADD_DOOR(3, 0, 0x668, 0x08090036, 0x08090037, 0x08090038, 0)
    ADD_DOOR(5, 0, 0x669, 0x08090036, 0x08090037, 0x08090038, 0)
    ADD_DOOR(6, 1, 0x66A, 0x0809003A, 0x0809003C, 0x0809003E, 0)
    ADD_DOOR(8, 1, 0x66A, 0x0809003A, 0x0809003C, 0x0809003D, 1)
    ADD_DOOR(10, 0, 0x66B, 0x08090036, 0x08090037, 0x08090038, 0)
}

inline Car::Car()
{
    farCount = 0;
    nearCount = 0;
    nodes = NULL;
    collider = NULL;
}

inline Car::~Car() { Free(); }

inline Cars::Cars(Task* parent, s32 id, const CarInfo** infos, s32 a, s32 newKind, World* world, Ground* ground, s32 firstArea, s32 bank)
    : Task(parent, id, 2)
{
    s32 n = 0;

    while (infos[n] != NULL)
    {
        n++;
    }
    count = n;
    cars = new Car[n];
    while (n != 0)
    {
        n--;
        cars[n].Init(infos[n], firstArea + n, world, bank);
    }
    ride.func_800386CC(D_800C8008, a, ground);
    ride.func_80038614(0);
    kind = newKind;
    speed = 400;
}

OtherTrain::OtherTrain(Task* parent, s32 id, const CarInfo** infos, s32 a, World* world, Ground* ground, s32 firstArea)
    : Cars(parent, id, infos, a, 0, world, ground, firstArea, 0x08070000)
{
    if (D_800C5640->func_8001CD64(0x6A0))
    {
        ride.func_80038614(0);
    }
    else
    {
        ride.func_80038614(0xF230);
    }
    offset = 0;
}

s32 OtherTrain::Update()
{
    ride.func_800372C8(speed + offset / 32, cars, count);
    UpdateCars();
    if (GetFlag(3))
    {
        if (--speed == 0)
        {
            return 2;
        }
    }
    else if (D_800C5640->func_8001CD64(0x6A0) == 0)
    {
        flags |= 8;
    }
    return 0;
}

s32 LastCars::Update()
{
    ride.func_800372C8(speed + offset / 32, cars, count);
    UpdateCars();
    return D_800C5640->func_8001CD64(0x69F) ? 2 : 0;
}

inline void AddPart(DrawObj* part, Car* car, s32 model)
{
    part->resource.Load(model);
    part->unk1C = 0;
    part->node = car->farParts->node;
    car->farParts->func_80044FE8(part);
}

/* Hangs the model on a node, but turned around */
inline void HangTurned(Ref<Model>& model, Car* car, s32 node)
{
    Ref<Model> turned;

    turned = new Model;
    turned->func_8004F2E0(car->GetNode(node));
    func_80045694(&turned->local, 0, 0x800, 0);
    turned->local.SetTrans(0, 0, 0);
    model->func_8004F2E0(turned);
}

void CarDoor::Init(Car* car, s32 node, s32 newFlag, s32 frame, s32 closed, s32 open, s32 isTurned)
{
    Ref<Model> hinge;

    hinge = new Model;
    if (isTurned & 1)
    {
        HangTurned(hinge, car, node);
    }
    else
    {
        hinge->func_8004F2E0(car->GetNode(node));
    }
    AddPart(&parts[0], car, frame);
    parts[0].model = car->GetNode(node);
    AddPart(&parts[1], car, closed);
    parts[1].model = car->GetNode(node);
    AddPart(&parts[2], car, open);
    parts[2].model = hinge;
    flag = newFlag;
    if (D_800C5640->func_8001CD64(flag))
    {
        angle = -0x400;
        parts[0].Hide();
        parts[1].Show();
        parts[2].Show();
    }
    else
    {
        angle = 0;
        parts[0].Show();
        parts[1].Hide();
        parts[2].Hide();
    }
    func_80045694(&hinge->local, 0, 0, angle);
    hinge->local.SetTrans(-360, -800, 2820);
    area = car->GetArea();
    speed = 0;
}

void CarDoor::Free()
{
    for (s32 i = 3; i > 0;)
    {
        i--;
        parts[i].ClearModel();
        parts[i].ClearNode();
        parts[i].resource.Free();
        parts[i].Remove();
    }
}

void CarDoor::Update()
{
    if (speed != 0)
    {
        angle += speed;
        if (angle >= 0)
        {
            angle = 0;
            speed = 0;
            parts[0].Show();
            parts[1].Hide();
            parts[2].Hide();
        }
        else if (angle <= -0x400)
        {
            angle = -0x400;
            speed = 0;
        }
        func_80045694(&parts[2].model->local, 0, 0, angle);
    }
    else
    {
        if (angle == 0)
        {
            if (D_800C5640->func_8001CD64(flag))
            {
                speed = -0x20;
                parts[0].Hide();
                parts[1].Show();
                parts[2].Show();
                D_800CA2E4->func_80064050(0x13);
            }
        }
        else if (angle == -0x400)
        {
            if (D_800C5640->func_8001CD64(flag) == 0)
            {
                speed = 0x20;
            }
        }
    }
}

/* Takes the shape with an id from its table */
inline HitTable* HitShape::Find(HitTable* first, u32 id)
{
    HitTable* table = GetBankTable(first, id & 0xFFFF0000);

    id &= 0xFFFF;
    if (table != NULL && id < table->count)
    {
        table->users++;
        ptr = &table->shapes[id];
        return table;
    }
    return NULL;
}

inline HitTable* HitShape::Free(HitTable* first)
{
    if (ptr != NULL)
    {
        HitTable* table = GetShapeTable(first, ptr);

        if (table != NULL)
        {
            table->users--;
            ptr = NULL;
            return table;
        }
    }
    return NULL;
}

inline LastCars::LastCars(Task* parent, s32 id, const CarInfo** infos, s32 a, World* world, Ground* ground, s32 firstArea)
    : Cars(parent, id, infos, a, 0, world, ground, firstArea, 0x08080000)
{
    ride.func_80038614(0x60E0);
    offset = 0;
}

inline PlayerTrain::PlayerTrain(Task* parent, s32 id, const CarInfo** newInfos, s32 a, s32 newKind, World* world, Ground* ground, s32 newFirstArea, s32 bank)
    : Cars(parent, id, newInfos, a, newKind, world, ground, newFirstArea, bank)
{
    infos = newInfos;
    firstArea = newFirstArea;
    if (bank == 0x08060000)
    {
        AddDoors();
    }
    else
    {
        AddDoors2();
    }
}

inline CarDoor::CarDoor() {}

inline Cars::~Cars() { delete[] cars; }

inline void PlayerTrain::FreeDoors()
{
    for (s32 i = doorCount; i > 0;)
    {
        i--;
        doors[i].Free();
    }
}
