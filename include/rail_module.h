#ifndef RAIL_MODULE_H
#define RAIL_MODULE_H

/* Included by the tables of the rails. Nothing uses the module, only its texts are left */

#include "module.h"
#include "train_car.h"
#include "main/rails.h"

class RailModule : public PSxModule<RailShape>
{
public:
    void Release() { Unregist(this); }
};

#endif /* RAIL_MODULE_H */
