#pragma once

#include <string>
#include "CRanged.hpp"

using namespace std;

class CBow: public CRanged
{
public:

    CBow();
    CBow(CWeapon* weaponToClone) : CRanged { weaponToClone } { 
        if (CBow* bowWeapon = dynamic_cast<CBow*>(weaponToClone)) {
            arrow = bowWeapon->getArrow();
        }
        else {
            arrow = 0;
        }
    };
    virtual ~CBow(){};

    void useArrow();
    int isArrowLeft() const { return arrow; }

    void setArrow(int value) { arrow = value; }
    int getArrow() const { return arrow; }

private:
    int arrow;

};