#pragma implementation
#include "main/map_input.h"
#include "main/sound_player.h"
#include "gl_00/print_camera.h"

s32 MapInput::Update()
{
    u16 buttons = D_800C7634->pads->trigger;

    if (buttons & 0x40)
    {
        if (D_800CDEA0->unk82 == 4)
        {
            D_800CDEA0->page = 7;
            D_800C8000->func_80035C20(8);
            D_800CDEA0->unk95 = 1;
        }
        else
        {
            D_800CDEA0->page = D_800CDEA0->unk82 + 1;
            D_800C8000->func_80035C20(10);
        }
        result = 2;
    }
    else if (buttons & 0x20)
    {
        D_800CDEA0->page = 7;
        result = 2;
        D_800CDEA0->unk95 = 1;
        D_800C8000->func_80035C20(15);
    }
    else if (buttons & 0x1000)
    {
        if (D_800CDEA0->unk82 > 0)
        {
            D_800CDEA0->unk82--;
        }
        D_800C8000->func_80035C20(9);
    }
    else if (buttons & 0x4000)
    {
        if (D_800CDEA0->unk82 < 4)
        {
            D_800CDEA0->unk82++;
        }
        D_800C8000->func_80035C20(9);
    }
    return result;
}

MapInput::~MapInput()
{
    D_800CDEA0->unk80 = 0;
}

MapInput::MapInput(Task* parent) : Task(parent, 0, eEnabled)
{
    D_800CDEA0->unk80 = 1;
    result = 0;
}
