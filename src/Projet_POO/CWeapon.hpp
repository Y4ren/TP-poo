#pragma once
#include <string>
#include "CStatistique.hpp"

using namespace std;

class CWeapon
{
public: 
    CWeapon();
    virtual ~CWeapon() {
        delete stat;
    };
    CWeapon(CWeapon* weapon);

    void BonusCalcul() {};

    void printWeapon();

    void setName(string value) { name = value; }
    string getName() { return name; }
    void setType(string value) { type = value; }
    string getType() { return type; }
    void setDamage(int value) { damage = value; }
    int getDamage() { return damage; }
    void setCriticalRate(float value) { criticalRate = value; }
    float getCriticalRate() { return criticalRate; }

    CStatistique* stat;

protected: 
    string name;
    string type;

    int damage;
    float criticalRate;

};

