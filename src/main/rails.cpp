#pragma implementation "rails.h"

#include "main/rails.h"
#include "main/matrix_stack.h"
#include "main/gte_turn.h"
#include "gte_ext.h"
#include "poly.h"
#include <inline_c.h>
#include "resource_list_code.h"

RailTable* D_800C8008 = NULL;
s32 D_800C800C = 0;

extern "C"
{
void func_80045A88(MATRIX* m, SVec* axis, s32 angle);
void func_8004DF6C(MATRIX* view, s32 x, s32 y, s32 z);
s32 func_8004E0FC(MATRIX* view, s32 radius); /* the sides of the view that it is out of */
void func_8002FBF8(MATRIX* m);
}

/* In the scratchpad */
#define CAR_POS ((Vec3*)PSX_SPAD(0x1F800000))
#define LAST_POS ((Vec3*)PSX_SPAD(0x1F80000C))
#define CAR_DIR ((SVec*)PSX_SPAD(0x1F800018))
#define ORIGIN ((Vec3*)PSX_SPAD(0x1F800020))
#define CAR_TURN ((MATRIX*)PSX_SPAD(0x1F8003DC))
#define SAVED_VIEW ((MATRIX*)PSX_SPAD(0x1F800000))
#define VERTICES ((RailVertex*)PSX_SPAD(0x1F800040))

inline RailTable::RailTable()
{
    D_800C8008 = this;
}

inline RailRide::RailRide() {}

inline RailRide::~RailRide()
{
    func_80038690(D_800C8008);
}

inline RailFile* RailRide::func_800386CC(RailTable* table, u32 id, Ground* ground)
{
    if (track.info != NULL && track.Release(D_800C8008) == NULL)
    {
        return NULL;
    }

    RailFile* result = track.Set(table, id);

    if (result != NULL && ground->map.info != NULL)
    {
        startY = track.info->start.y;
        track.info->start.y += ground->func_800355A0(track.info->start.x, track.info->start.z);
    }
    return result;
}

inline void RailRide::func_80038690(RailTable* table)
{
    if (track.info != NULL)
    {
        track.info->start.y = startY;
    }
    track.Release(table);
}

inline void RailRide::func_80038614(u32 newDistance)
{
    s32 newLap = 0;
    RailNode* point = track.info->nodes;
    RailNode* last = track.info->GetLast();

    while (newDistance >= point->length)
    {
        newDistance -= point->length;
        if (point < last)
        {
            point++;
        }
        else
        {
            newLap++;
            point = track.info->nodes;
        }
    }
    distance = newDistance;
    node = point;
    lap = newLap;
}

RailFile* RailTable::func_800371B4(RailFile* newFile)
{
    if (Add(newFile) == NULL)
    {
        return NULL;
    }

    RailNode* nodes = (RailNode*)&newFile->items[newFile->itemCount];
    s32 no = 0;
    s32 i;

    for (i = 0; i < newFile->itemCount; i++)
    {
        newFile->items[i].nodes = &nodes[no];
        no += newFile->items[i].nodeCount;
    }

    RailBox* boxes = (RailBox*)&nodes[no];

    s32 boxNo = 0;

    for (i = 0; i < newFile->itemCount; i++)
    {
        newFile->items[i].boxes = &boxes[boxNo];
        boxNo += newFile->items[i].boxCount;
    }
    return newFile;
}

static inline s32 Abs(s32 n)
{
    if (n < 0)
    {
        return -n;
    }
    return n;
}

static inline void SetSum(Vec3* to, const Vec3* a, const Vec3* b)
{
    to->x = a->x + b->x;
    to->y = a->y + b->y;
    to->z = a->z + b->z;
}

static inline void AddTo(Vec3* to, const Vec3* a)
{
    to->x += a->x;
    to->y += a->y;
    to->z += a->z;
}

static inline void SetLap(Vec3* to, const RailTrack* track, s32 lap)
{
    to->Set(track->start.x + track->step.x * lap, track->start.y + track->step.y * lap,
            track->start.z + track->step.z * lap);
}

void RailRide::func_800372C8(s32 speed, Car* cars, s32 count)
{
    u32 lastD = 0;
    RailNode* last = NULL;
    Car* car = cars + count;

    SetLap(ORIGIN, track.info, lap);

    RailNode* point = node;

    u32 d = distance + speed;

    SetSum(CAR_POS, ORIGIN, &point->pos);
    while (1)
    {
        if (point->length < d)
        {
            if (last != NULL)
            {
                last = point;
                *LAST_POS = *CAR_POS;
            }
            do
            {
                RailTrack* rails;
                RailNode* first;

                d -= point->length;
                rails = track.info;
                first = rails->nodes;
                if (point < first + rails->nodeCount - 1)
                {
                    point++;
                }
                else
                {
                    AddTo(ORIGIN, &rails->step);
                    point = first;
                    if (last == NULL)
                    {
                        lap++;
                    }
                }
            } while (point->length < d);
            SetSum(CAR_POS, ORIGIN, &point->pos);
        }
        if (last == NULL)
        {
            *LAST_POS = *CAR_POS;
            last = point;
            distance = d;
            if (point != node)
            {
                node = point;
            }
        }
        else
        {
            gte_SetRotMatrix(&last->turn);

            s32 x = car->pos.x;
            s32 y = car->pos.y;
            s32 z = car->pos.z;

            gte_ldtr(LAST_POS->x + x, LAST_POS->y + y, LAST_POS->z + z);
            if (last == point)
            {
                func_8002FCD0(0, 0, lastD + car->front);
            }
            else
            {
                CAR_DIR->vx = CAR_POS->x - LAST_POS->x + ((d * point->turn.m[2] - lastD * last->turn.m[2]) >> 12);
                CAR_DIR->vy = CAR_POS->y - LAST_POS->y + ((d * point->turn.m[5] - lastD * last->turn.m[5]) >> 12);
                CAR_DIR->vz = CAR_POS->z - LAST_POS->z + ((d * point->turn.m[8] - lastD * last->turn.m[8]) >> 12);
                func_8002FCD0(0, 0, lastD);
                func_80045A88(CAR_TURN, CAR_DIR, 0);
                gte_SetRotMatrix(CAR_TURN);
                gte_ldIR(0, 0, (s32)car->front);
                gte_rtirtr();
                gte_SetGteTrans();
            }

            Model* model = car->nodes[0];

            gte_ReadRotMatrix(&model->local);
        }
        if (cars >= car)
        {
            break;
        }
        car--;
        lastD = d;
        if (point != last)
        {
            *LAST_POS = *CAR_POS;
            last = point;
        }
        d += car->front + car->back;
    }
}


static inline s32 SubPassed(s32 rest, s32 passed)
{
    rest--;
    return rest - passed;
}

static inline s32 FindFirstX(const RailTrack* track, const RailBox* box, s32 left, s32 right)
{
    s32 low = box->first;
    s32 high = box->last + 1;

    if (box->flags & RailBox::eDownX)
    {
        if (right < box->maxX)
        {
            if (low < high)
            {
                do
                {
                    s32 middle = (low + high) / 2;

                    if (track->nodes[middle].pos.x >= right)
                    {
                        low = middle + 1;
                    }
                    else
                    {
                        high = middle;
                    }
                } while (low < high);
            }
            low--;
        }
    }
    else
    {
        if (box->minX < left)
        {
            if (low < high)
            {
                do
                {
                    s32 middle = (low + high) / 2;

                    if (left >= track->nodes[middle].pos.x)
                    {
                        low = middle + 1;
                    }
                    else
                    {
                        high = middle;
                    }
                } while (low < high);
            }
            low--;
        }
    }
    return low;
}


static inline s32 FindFirstZ(const RailTrack* track, const RailBox* box, s32 left, s32 right)
{
    s32 low = box->first;
    s32 high = box->last + 1;

    if (box->flags & RailBox::eDownZ)
    {
        if (right < box->maxZ)
        {
            if (low < high)
            {
                do
                {
                    s32 middle = (low + high) / 2;

                    if (track->nodes[middle].pos.z >= right)
                    {
                        low = middle + 1;
                    }
                    else
                    {
                        high = middle;
                    }
                } while (low < high);
            }
            low--;
        }
    }
    else
    {
        if (box->minZ < left)
        {
            if (low < high)
            {
                do
                {
                    s32 middle = (low + high) / 2;

                    if (left >= track->nodes[middle].pos.z)
                    {
                        low = middle + 1;
                    }
                    else
                    {
                        high = middle;
                    }
                } while (low < high);
            }
            low--;
        }
    }
    return low;
}

void RailTrack::func_80037820(ZTable* table, ViewPoint* view, RailShape* shape)
{
    D_800C7660->func_80030F54();
    gte_SetRotMatrix(view);
    gte_SetTransMatrix(view);

    Vec3* bounds = &view->min;
    s32 left = bounds[0].x;
    s32 near = bounds[0].z;
    s32 right = bounds[1].x;
    s32 far = bounds[1].z;
    s32 size = step.x;
    s32 last;
    s32 first;

    s32 sizeZ;

    if (Abs(size) < Abs(sizeZ = step.z))
    {
        size = sizeZ;
        last = far - (minZ + start.z);
        first = near - (maxZ + start.z);
    }
    else
    {
        last = right - (minX + start.x);
        first = left - (maxX + start.x);
    }
    if (last < 0)
    {
        last -= size;
    }
    else if (first >= 0)
    {
        first += size;
    }

    s32 other = last / size;

    first /= size;
    if (size >= 0)
    {
        last = other;
    }
    else
    {
        last = first;
        first = other;
    }

    s32 x = first * step.x + start.x;
    s32 z = first * step.z + start.z;

    left -= x;
    right -= x;
    near -= z;
    far -= z;
    while (last >= first)
    {
        if (minX < right && left < maxX && minZ < far && near < maxZ)
        {
            RailBox* box = boxes;

            while (box < &boxes[boxCount])
            {
                if (box->minX < right && left < box->maxX && box->minZ < far && near < box->maxZ)
                {
                    s32 low = box->first;
                    s32 high = box->last + 1;

                    if (box->flags & RailBox::eDownX)
                    {
                        if (right < box->maxX)
                        {
                            if (low < high)
                            {
                                do
                                {
                                    s32 middle = (low + high) / 2;

                                    if (nodes[middle].pos.x >= right)
                                    {
                                        low = middle + 1;
                                    }
                                    else
                                    {
                                        high = middle;
                                    }
                                } while (low < high);
                            }
                            low--;
                        }
                    }
                    else
                    {
                        if (box->minX < left)
                        {
                            if (low < high)
                            {
                                do
                                {
                                    s32 middle = (low + high) / 2;

                                    if (left >= nodes[middle].pos.x)
                                    {
                                        low = middle + 1;
                                    }
                                    else
                                    {
                                        high = middle;
                                    }
                                } while (low < high);
                            }
                            low--;
                        }
                    }
                    s32 begin = low;

                    low = box->first;
                    high = box->last + 1;

                    if (box->flags & RailBox::eDownZ)
                    {
                        if (far < box->maxZ)
                        {
                            if (low < high)
                            {
                                do
                                {
                                    s32 middle = (low + high) / 2;

                                    if (nodes[middle].pos.z >= far)
                                    {
                                        low = middle + 1;
                                    }
                                    else
                                    {
                                        high = middle;
                                    }
                                } while (low < high);
                            }
                            low--;
                        }
                    }
                    else
                    {
                        if (box->minZ < near)
                        {
                            if (low < high)
                            {
                                do
                                {
                                    s32 middle = (low + high) / 2;

                                    if (near >= nodes[middle].pos.z)
                                    {
                                        low = middle + 1;
                                    }
                                    else
                                    {
                                        high = middle;
                                    }
                                } while (low < high);
                            }
                            low--;
                        }
                    }
                    if (begin < low)
                    {
                        begin = low;
                    }

                    s32 rest = func_80037DB4(table, view, &nodes[begin], &nodes[box->last], first, shape);

                    s32 next = rest - 1;

                    rest = next - (box->last - begin);
                    box++;
                    if (rest > 0)
                    {
                        do
                        {
                            if (box >= &boxes[boxCount])
                            {
                                box = boxes;
                                first++;
                                left -= step.x;
                                right -= step.x;
                                near -= step.z;
                                far -= step.z;
                            }
                            s32 next = rest - 1;

                            rest = next - (box->last - box->first);
                            box++;
                        } while (rest > 0);
                    }
                }
                else
                {
                    box++;
                }
            }
        }
        first++;
        left -= step.x;
        right -= step.x;
        near -= step.z;
        far -= step.z;
    }
    D_800C7660->func_80030EFC();
}

/* Draw the rails between two nodes; vertices: of the last ones, NULL: there are none */
extern "C" RailVertex* func_80038110(RailShape* shape, ZTable* table, u32 length, RailVertex* buffer, RailVertex* last);

s32 RailTrack::func_80037DB4(ZTable* table, ViewPoint* view, RailNode* node, RailNode* end, s32 lap, RailShape* shape)
{
    Vec3* to = ORIGIN;

    to->x = start.x + step.x * lap;
    to->y = start.y + step.y * lap;
    to->z = start.z + step.z * lap;

    RailVertex* vertices = NULL;
    RailNode* last = NULL;

    gte_ReadRotMatrix(SAVED_VIEW);

    s32 lastSides = -1;
    s32 count = 0;
    Vec3* origin = ORIGIN;

    while (1)
    {
        func_8004DF6C(view, origin->x + node->pos.x, origin->y + node->pos.y, origin->z + node->pos.z);

        s32 sides = func_8004E0FC(view, 2500);

        gte_SetTransVector((s32*)PSX_SPAD(0x1F800014));
        if (count != 0)
        {
            if (lastSides & sides)
            {
                if (last >= end)
                {
                    break;
                }
            }
            else
            {
                s32 x = origin->x + last->pos.x;
                s32 y = origin->y + last->pos.y;
                s32 z = origin->z + last->pos.z;

                if (node == nodes)
                {
                    x -= step.x;
                    y -= step.y;
                    z -= step.z;
                }
                func_8004DF6C(view, x, y, z);
                end = NULL;

                RailTurn turn = last->turn;

                func_8002FBF8((MATRIX*)&turn);
                vertices = func_80038110(shape, table, last->length, VERTICES, vertices);
                gte_SetRotMatrix(SAVED_VIEW);
                gte_SetTransMatrix(SAVED_VIEW);
            }
        }
        lastSides = sides;
        last = node;
        count++;

        RailNode* first = nodes;

        if (node < first + nodeCount - 1)
        {
            node++;
        }
        else
        {
            AddTo(ORIGIN, &step);
            node = first;
        }
    }
    return count;
}

static inline POLY_FT4* NewPoly(ZTable* table, u8 code)
{
    POLY_FT4* poly = (POLY_FT4*)table->packet;

    table->packet = (u32*)(poly + 1);
    *(u32*)poly = 0x9FFFFFF;
    poly->code = code;
    return poly;
}

static inline void SetColor(POLY_FT4* poly, s32 color)
{
    *(s32*)&poly->r0 = ((s8)poly->code << 24) | color;
}

static inline void SetColor2(POLY_FT4* poly, s32 color)
{
    color |= (s8)poly->code << 24;
    *(s32*)&poly->r0 = color;
}

static inline void SetColor3(POLY_FT4* poly, s32 r, s32 g, s32 b)
{
    *(s32*)&poly->r0 = ((s8)poly->code << 24) | (b << 16) | (g << 8) | r;
}

RailVertex* func_80038110(RailShape* shape, ZTable* table, u32 length, RailVertex* buffer, RailVertex* last)
{
    u32 detail = 5;
    u32 z = 0;
    RailVertex* vertices;

    gte_ldIR(0, 0, 0x7FFF);
    gte_rtirtr();
    gte_SetGteTrans();
    do
    {
        if (last == buffer)
        {
            vertices = last + (shape->count + 2) / 3u * 3;
        }
        else
        {
            vertices = buffer;
        }

        s32 i = 0;
        s32 far0 = z - 0x7FFF;
        RailVertex* vertex = vertices;

        for (; i < shape->count; i += 3)
        {
            const s32* points = shape->points;

            gte_ldV0(points[i], far0);
            gte_ldV1(points[i + 1], far0);
            gte_ldV2(points[i + 2], far0);
            gte_rtpt();
            gte_stsxy3(&vertex[0].xy, &vertex[1].xy, &vertex[2].xy);
            gte_stsz3(&vertex[0].z, &vertex[1].z, &vertex[2].z);
            vertex += 3;
        }
        if (last != NULL)
        {
            RailVertex* far;

            if (vertices[0].z < vertices[1].z)
            {
                if (vertices[1].z < last[1].z)
                {
                    far = &last[1];
                }
                else
                {
                    far = &vertices[1];
                }
            }
            else
            {
                if (vertices[0].z < last[0].z)
                {
                    far = &last[0];
                }
                else
                {
                    far = &vertices[0];
                }
            }
            if (far->z <= 0xBFFF)
            {
                i = shape->count - 2;

                far += i;

                RailVertex* b = (RailVertex*)(i * 8 + (s32)vertices);
                RailVertex* a = (RailVertex*)(i * 8 + (s32)last);

                do
                {
                    s32 pri = table->GetPri(far->z) + D_800C800C;

                    if (pri >= 0 && pri < table->count)
                    {
                        if (pri >= table->count - 1)
                        {
                            pri = table->count - 2;
                        }

                        POLY_FT4* poly = NewPoly(table, 0x2C);

                        u32* tag = &table->GetTags()[pri];

                        addPrim(tag, poly);
                        *(s32*)&poly->x0 = a[0].xy;
                        KEEP_XY(poly->x0, a[0].xy);
                        *(s32*)&poly->x1 = a[1].xy;
                        KEEP_XY(poly->x1, a[1].xy);
                        *(s32*)&poly->x2 = b[0].xy;
                        KEEP_XY(poly->x2, b[0].xy);
                        *(s32*)&poly->x3 = b[1].xy;
                        KEEP_XY(poly->x3, b[1].xy);
                        SetColor2(poly, 0x7F7F7F);

                        s32 no;

                        switch (detail)
                        {
                        case 1:
                            no = i + (((z >> 10) - 1) & 3) * shape->count;
                            break;
                        case 2:
                            no = i + ((((z >> 11) - 1) & 1) + 4) * shape->count;
                            break;
                        case 4:
                            no = i + shape->count * 6;
                            break;
                        default:
                            no = i;
                            break;
                        }

                        s32 u = shape->uvs[no].u;
                        s32 v = shape->uvs[no].v;
                        s32 u2 = u + shape->uvs[no].w;
                        s32 v2 = v + shape->uvs[no].h;

                        poly->u0 = u;
                        poly->v0 = v;
                        poly->u1 = u2;
                        poly->v1 = v;
                        poly->u2 = u;
                        poly->v2 = v2;
                        poly->u3 = u2;
                        poly->v3 = v2;
                        poly->tpage = shape->tpages[no];
                        poly->clut = shape->cluts[no];
                    }
                    far--;
                    b--;
                    i--;
                    a--;
                } while (i >= 0);
            }
            if ((z & 0xFFF) == 0)
            {
                u32 depth = vertices[0].z;

                if (depth < 0x1000)
                {
                    detail = 1;
                }
                else if (depth < 0x4000)
                {
                    detail = 2;
                }
                else
                {
                    detail = 4;
                }
            }
            z += detail << 10;
        }
        last = vertices;
    } while (z < length);
    return vertices;
}
