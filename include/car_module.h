#ifndef CAR_MODULE_H
#define CAR_MODULE_H

/* Included by the tables of the cars. Nothing uses the modules, only their texts are left */

#include "module.h"
#include "train_car.h"

class CarModule : public PSxModule<CarInfo>
{
public:
    void Release() { Unregist(this); }
};

class CarPartModule : public PSxModule<CarPart>
{
public:
    void Release() { Unregist(this); }
};

#endif /* CAR_MODULE_H */
