#pragma once
#include <string>
#include "CWeapon.hpp"

using namespace std;

class CMelee: public CWeapon
{
public:
    CMelee();
    CMelee(CWeapon* weaponToClone) : CWeapon{ weaponToClone } { 
        if (CMelee* meleeWeapon = dynamic_cast<CMelee*>(weaponToClone)) {
            durability = meleeWeapon->getDurability();
            initialD = meleeWeapon->getInitialD();
        }
        else {
            durability = 0;
            initialD = 0;
        }
    }
    virtual ~CMelee() {};

    virtual void lessDurability() {};
    int isBroken();

    void repair(int value);

    void setDurability(int value) { durability = value; }
    int getDurability() { return durability; }

    int getInitialD() { return initialD; }
    void setInitialD(int value) { initialD = value; }
    
protected:
    int durability;

private:
    int initialD;

};

