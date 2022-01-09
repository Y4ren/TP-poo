#pragma once
#include "CMelee.hpp"
#include "time.h"

class CDagger: public CMelee
{
public:

    CDagger();
    CDagger(CWeapon* weaponToClone) : CMelee{ weaponToClone } { };
    virtual ~CDagger(){};

    void lessDurability();


private:

};