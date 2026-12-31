#ifndef GL_19_AMBIENCE_H
#define GL_19_AMBIENCE_H

#include "main/area_light.h"

/* Volumes of the sounds of the areas, by part of the area */
extern u8 D_800E56E0[];
extern u8 D_800E56EC[];
extern u8 D_800E56F0[];
extern u8 D_800E56F4[];
extern u8 D_800E56FC[];

/* Lights of the areas */
extern AreaLightInfo D_800E5700[];
extern AreaLightInfo D_800E5728[];
extern AreaLightInfo D_800E5734[];
extern AreaLightInfo D_800E5748[];
extern AreaLightInfo D_800E575C[];

#endif /* GL_19_AMBIENCE_H */
