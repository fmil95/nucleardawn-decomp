#ifndef GL_18_AMBIENCE_H
#define GL_18_AMBIENCE_H

#include "main/area_light.h"

/* Volumes of the sounds of the areas, by part of the area */
extern u8 D_800E7048[];
extern u8 D_800E704C[];
extern u8 D_800E7054[];
extern u8 D_800E705C[];

/* Lights of the areas */
extern AreaLightInfo D_800E7060[];
extern AreaLightInfo D_800E706C[];
extern AreaLightInfo D_800E7078[];
extern AreaLightInfo D_800E7084[];

#endif /* GL_18_AMBIENCE_H */
