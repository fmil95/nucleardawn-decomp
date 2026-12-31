#include "gl_09/item_screen.h"

struct Point
{
    s16 x;
    s16 y;
    s16 z;
};

s32 D_800E8C38[ItemScreen::ITEMS] = {
    0x2AF8002D, 0x2AF80030, 0x2AF8001D, 0x2AF80019, 0x2AF80028,
    0x2AF80028, 0x2AF80028, 0x2AF80028, 0x2AF8003F, 0x2AF8002E,
};
/* Places and angles of the items */
Point D_800E8C60 = { 225, 98, 1848 };
Point D_800E8C68 = { -98, -1496, 850 };
Point D_800E8C70 = { -273, 255, 2208 };
Point D_800E8C78 = { 0, -476, -1020 };
Point D_800E8C80 = { 10, 100, 683 };
Point D_800E8C88 = { 2048, 224, 1900 };
Point D_800E8C90 = { -65, -241, 1688 };
Point D_800E8C98 = { -711, 1024, 1292 };
Point D_800E8CA0[4] = { { -78, 531, 3400 }, { -44, 502, 3400 }, { -7, 516, 3400 }, { 10, 564, 3400 } };
Point D_800E8CB8[4] = { { 0, -1024, 512 }, { 0, -1364, 682 }, { -68, -1024, 512 }, { 0, -1024, 512 } };
Point D_800E8CD0 = { -209, 519, 2816 };
Point D_800E8CD8 = { 173, -608, -170 };
Point D_800E8CE0 = { -84, 210, 1752 };
Point D_800E8CE8 = { -2410, -2686, 1564 };
Point D_800E8CF0 = { 0, 0, 0 }; /* angles of the item that is drawn */
s32 D_800E8CF8 = 0;             /* state after the picture appeared */

ItemScreen::ItemScreen(s32 type, s32* resultPtr) : EventScreen(type, resultPtr)
{
    this->type = type;
    this->resultPtr = resultPtr;
    result = 0;
    for (s32 i = 0; i < ITEMS; i++)
    {
        isVisible[i] = 0;
    }
    itemPos[0].x = D_800E8C60.x;
    itemPos[0].y = D_800E8C60.y;
    itemPos[0].z = D_800E8C60.z;
    itemPos[1].x = D_800E8C70.x;
    itemPos[1].y = D_800E8C70.y;
    itemPos[1].z = D_800E8C70.z;
    itemPos[2].x = D_800E8C80.x;
    itemPos[2].y = D_800E8C80.y;
    itemPos[2].z = D_800E8C80.z;
    itemPos[3].x = D_800E8C90.x;
    itemPos[3].y = D_800E8C90.y;
    itemPos[3].z = D_800E8C90.z;
    itemPos[4].x = D_800E8CA0[0].x;
    itemPos[4].y = D_800E8CA0[0].y;
    itemPos[4].z = D_800E8CA0[0].z;
    itemPos[5].x = D_800E8CA0[1].x;
    itemPos[5].y = D_800E8CA0[1].y;
    itemPos[5].z = D_800E8CA0[1].z;
    itemPos[6].x = D_800E8CA0[2].x;
    itemPos[6].y = D_800E8CA0[2].y;
    itemPos[6].z = D_800E8CA0[2].z;
    itemPos[7].x = D_800E8CA0[3].x;
    itemPos[7].y = D_800E8CA0[3].y;
    itemPos[7].z = D_800E8CA0[3].z;
    itemPos[8].x = D_800E8CD0.x;
    itemPos[8].y = D_800E8CD0.y;
    itemPos[8].z = D_800E8CD0.z;
    itemPos[9].x = D_800E8CE0.x;
    itemPos[9].y = D_800E8CE0.y;
    itemPos[9].z = D_800E8CE0.z;
    itemRot[0].x = D_800E8C68.x;
    itemRot[0].y = D_800E8C68.y;
    itemRot[0].z = D_800E8C68.z;
    itemRot[1].x = D_800E8C78.x;
    itemRot[1].y = D_800E8C78.y;
    itemRot[1].z = D_800E8C78.z;
    itemRot[2].x = D_800E8C88.x;
    itemRot[2].y = D_800E8C88.y;
    itemRot[2].z = D_800E8C88.z;
    itemRot[3].x = D_800E8C98.x;
    itemRot[3].y = D_800E8C98.y;
    itemRot[3].z = D_800E8C98.z;
    itemRot[4].x = D_800E8CB8[0].x;
    itemRot[4].y = D_800E8CB8[0].y;
    itemRot[4].z = D_800E8CB8[0].z;
    itemRot[5].x = D_800E8CB8[1].x;
    itemRot[5].y = D_800E8CB8[1].y;
    itemRot[5].z = D_800E8CB8[1].z;
    itemRot[6].x = D_800E8CB8[2].x;
    itemRot[6].y = D_800E8CB8[2].y;
    itemRot[6].z = D_800E8CB8[2].z;
    itemRot[7].x = D_800E8CB8[3].x;
    itemRot[7].y = D_800E8CB8[3].y;
    itemRot[7].z = D_800E8CB8[3].z;
    itemRot[8].x = D_800E8CD8.x;
    itemRot[8].y = D_800E8CD8.y;
    itemRot[8].z = D_800E8CD8.z;
    itemRot[9].x = D_800E8CE8.x;
    itemRot[9].y = D_800E8CE8.y;
    itemRot[9].z = D_800E8CE8.z;
}

inline s32 GetAnswer(MessageBox* box) { return box->answer; }
inline s32 IsAnswered(MessageBox* box) { return GetAnswer(box) == 0 || GetAnswer(box) == 1; }

void ItemScreen::Step()
{
    s16 freeSlots = 0;
    s32 found = 0;
    s32 kind = 61;
    s32 oldState = state;
    s16* items;

    if ((s8)D_800C5640->func_8001CD64(0x35) == 0)
    {
        items = (s16*)D_800C5640->func_8001CE44(140);
    }
    else
    {
        items = (s16*)D_800C5640->func_8001CE44(0x2A4);
    }
    for (s16 i = 0; i < 8; i++)
    {
        if ((items[i] & 0xFF00) == 0xFF00)
        {
            freeSlots++;
        }
    }

    switch (state)
    {
    case 0:
        if (type == 0 || type == 7)
        {
            func_800BE364(14);
        }
        else
        {
            func_800BE364(3);
            D_800C8000->func_80035C20(275);
        }
        picture->func_800BE764(pictureAddr);
        if (type == 0)
        {
            D_800E8CF8 = 100;
            text = D_800E7AA8;
            isVisible[0] = 1;
        }
        else if (type == 1)
        {
            D_800E8CF8 = 100;
            text = D_800E7B08;
            isVisible[2] = 1;
            isVisible[1] = 1;
        }
        else if (type == 2)
        {
            D_800E8CF8 = 100;
            text = D_800E7AD8;
            isVisible[1] = 1;
        }
        else if (type == 3)
        {
            D_800E8CF8 = 100;
            text = D_800E7B5C;
            isVisible[3] = 1;
            isVisible[4] = 1;
            isVisible[5] = 1;
        }
        else if (type == 4)
        {
            D_800E8CF8 = 100;
            text = D_800E7B5C;
            isVisible[3] = 1;
            isVisible[4] = 1;
            isVisible[5] = 1;
            isVisible[6] = 1;
            isVisible[7] = 1;
        }
        else if (type == 5)
        {
            D_800E8CF8 = 100;
            text = D_800E7B34;
            isVisible[3] = 1;
        }
        else if (type == 6)
        {
            D_800E8CF8 = 100;
            text = D_800E7B90;
            isVisible[8] = 1;
        }
        else if (type == 7)
        {
            D_800E8CF8 = 100;
            text = D_800E7BE8;
            isVisible[9] = 1;
            isVisible[0] = 1;
        }
        state++;
        /* fallthrough */
    case 1:
    {
        s16 brightness = 255 - count * 16;
        if (brightness < 0)
        {
            brightness = 0;
        }
        func_800BE164(brightness);
        if (count >= 16)
        {
            state = D_800E8CF8;
        }
        break;
    }
    case 100:
    {
        if (type == 5 && freeSlots < 2)
        {
            if (freeSlots != 0)
            {
                text = D_800E7C18;
            }
            else
            {
                text = D_800E7BC0;
            }
            result = 0;
            state = 102;
        }
        else if (type == 3 || type == 4 || type == 6)
        {
            if (type == 6)
            {
                kind = 3;
            }
            if (freeSlots == 0)
            {
                for (s32 i = 0; i < 8; i++)
                {
                    if ((u16)items[i] >> 8 == kind && (s32)((u16)items[i] & 0xFF) < 225)
                    {
                        found++;
                    }
                }
                if (found == 0)
                {
                    text = D_800E7BC0;
                    result = 0;
                    state = 102;
                }
                else
                {
                    state++;
                }
            }
            else
            {
                state++;
            }
        }
        else if (freeSlots == 0)
        {
            text = D_800E7BC0;
            result = 0;
            state = 102;
        }
        else
        {
            state++;
        }
        MessageBox* box = messageBox;
        box->func_800BEC2C(-128, 64, 2, 14, text, 0);
        break;
    }
    case 101:
        if (messageBox->answer == 0)
        {
            messageBox->func_800BF9D4();
            if (type == 0)
            {
                result = 1;
            }
            else if (type == 1)
            {
                result = 2;
            }
            else if (type == 2)
            {
                result = 3;
            }
            else if (type == 3)
            {
                result = 4;
            }
            else if (type == 4)
            {
                result = 5;
            }
            else if (type == 5)
            {
                result = 6;
            }
            else if (type == 6)
            {
                result = 7;
            }
            else if (type == 7)
            {
                result = 8;
            }
            else
            {
                result = 0;
            }
            state = 900;
        }
        else if (messageBox->answer == 1)
        {
            messageBox->func_800BF9D4();
            result = 0;
            state = 900;
        }
        break;
    case 102:
        if (IsAnswered(messageBox))
        {
            messageBox->func_800BF9D4();
            result = 0;
            state = 900;
        }
        break;
    case 900:
    {
        s16 brightness = count * 16;
        if (brightness >= 256)
        {
            brightness = 255;
        }
        func_800BE164(brightness);
        if (count >= 17)
        {
            picture->data = 0;
            SetScreenResult(this, result);
            state++;
        }
        break;
    }
    }
    for (s32 i = 0; i < ITEMS; i++)
    {
        D_800E8CF0.x = itemRot[i].x;
        D_800E8CF0.y = itemRot[i].y;
        D_800E8CF0.z = itemRot[i].z;
        DrawItem(&itemPos[i], D_800E8C38[i], isVisible[i]);
    }
    count++;
    if (state != oldState)
    {
        count = 0;
    }
}

void ItemScreen::DrawItem(Vec3* pos, s32 modelId, s32 visible)
{
    if (visible)
    {
        Resource model;
        Matrix base;
        base.Identity();
        func_8004D9D4(&view, &base, 0);
        Matrix m;
        m.Identity();
        func_8004602C(&m, D_800E8CF0.y);
        func_8004607C(&m, D_800E8CF0.x);
        func_80045FDC(&m, D_800E8CF0.z);
        m.SetTrans(pos->x, pos->y, pos->z);
        SetView(&view);
        func_8004DF6C(&view, *(Vec3*)m.t);
        func_8002FBF8(&m);
        model.func_80031C04(D_800C7664, modelId);
        DrawModel(ot, &model, 0);
    }
}

ItemScreen::~ItemScreen()
{
}
