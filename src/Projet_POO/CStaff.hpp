#pragma once

#include "CRanged.hpp"

using namespace std;

class CStaff: public CRanged
{
public:
    CStaff();
    CStaff(CWeapon* weaponToClone) : CRanged{ weaponToClone } {
        if (CStaff* staffWeapon = dynamic_cast<CStaff*>(weaponToClone)) {
            manaCost = staffWeapon->getManaCost();
        }
        else {
            manaCost = 0;
        }
    }
    virtual ~CStaff() {};

    void setManaCost(int value) { manaCost = value; }
    int getManaCost() { return manaCost; }

private:
    int manaCost;
};
