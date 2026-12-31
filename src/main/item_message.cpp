#include "main/item_message.h"
#include "pan_table.h"

s32 D_800CA410 = 0;

s32 MessageScreen::Update()
{
    s32 result = MessageWindow::Update();

    if (result != 0)
    {
        D_800CA410 = answer;
    }
    printer->func_800397BC();
    return result;
}

MessageScreen::~MessageScreen()
{
    delete printer;
    delete table;
}

void MessageScreen::func_80069790(const char** text, s32, s32 lineCount)
{
    D_800CA410 = 0;
    table = new PanTable(((DrawNode*)&D_800C8004->objects)->priority - 2, 0x200, 0x10, 0x28, 0x200);
    table->flags |= 2;
    table->flags &= ~8;
    printer = new DebugPrinter((OrderTable*)table);
    printer->mask |= 0xFFFF;
    func_800963C4(0, 1, text, 0, (OrderTable*)table, 0, lineCount);
}

MessageScreen::MessageScreen(const char** text, s32 unused) : Screen(1)
{
    func_80069790(text, unused, 2);
}

MessageScreen::MessageScreen(const char** text, s32 unused, s32 lineCount) : Screen(1)
{
    func_80069790(text, unused, lineCount);
}
