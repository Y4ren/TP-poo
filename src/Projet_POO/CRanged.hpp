#pragma once

#include <string>
#include "CWeapon.hpp"

using namespace std;

class CRanged: public CWeapon
{
    public:
    CRanged();
    CRanged(CWeapon* weaponToClone) : CWeapon{ weaponToClone } { };
    virtual ~CRanged(){};

    private:

};

