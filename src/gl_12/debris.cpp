#include "gl_12/debris.h"

s32 Debris::Rise()
{
    switch (step)
    {
    case 0:
        scale = 6000;
        speedY = -20;
        maxSpeedY = -1;
        gravity = 0;
        speed.x = -80;
        speed.z = rand() % 120 - 60;
        step++;
        break;
    case 1:
        pos.x += speed.x;
        pos.z += speed.z;
        speedY += gravity;
        if (speedY > maxSpeedY)
        {
            speedY = maxSpeedY;
        }
        pos.y += speedY;
        scale += 600;
        if (pos.x < -1000)
        {
            step++;
        }
        break;
    case 2:
        pos.z += speed.z;
        speedY += gravity;
        if (speedY > maxSpeedY)
        {
            speedY = maxSpeedY;
        }
        pos.y += speedY;
        scale += 200;
        if (scale > 7000)
        {
            scale = 7000;
        }
        break;
    }
    return 0;
}

s32 Debris::Fall()
{
    switch (step)
    {
    case 0:
        scale = 0x400;
        speedY = 30;
        gravity = 0;
        speed.x = rand() % 4 - 2;
        speed.z = rand() % 4 - 2;
        angle = rand();
        step++;
        break;
    case 1:
        scale += 500;
        if (scale > 12000)
        {
            scale = 12000;
        }
        color -= 2;
        if (color < 30)
        {
            color = 30;
        }
        pos.x += speed.x;
        pos.z += speed.z;
        speedY += gravity;
        pos.y += speedY;
        if (pos.y > 0)
        {
            s32 n = rand() % 30 - 15;
            pos.y = 0;
            time = 15;
            step++;
            speed.z = n;
            speed.x = n;
        }
        break;
    case 2:
        angle += 88;
        pos.x += speed.x;
        pos.z += speed.z;
        pos.y += Cos(angle) * 5 >> 12;
        if (--time == 0)
        {
            return 1;
        }
        break;
    }
    return 0;
}
