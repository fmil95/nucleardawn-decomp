#include "main/geometry.h"
#include "main/system.h"

Geometry* D_800C762C = NULL;

Geometry::~Geometry()
{
    D_800C762C = NULL;
}

Geometry::Geometry()
{
    InitGeom();
}
