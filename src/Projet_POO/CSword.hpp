#pragma once

#include "CMelee.hpp"
#include "utils.h"
using namespace std;

class CSword: public CMelee
{
    public:
    CSword();
    CSword(CWeapon* weaponToClone) : CMelee { weaponToClone } { };
    virtual ~CSword() {};
    void lessDurability();

    private:

};