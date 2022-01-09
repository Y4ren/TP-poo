#pragma once

#include <iostream>
#include <string>

using namespace std;

class CStatistique
{
public:
	CStatistique();
	virtual ~CStatistique() {};
	//CStatistique* operator+(const CStatistique* stat);
	CStatistique operator+(const CStatistique& stat);
	CStatistique operator-(const CStatistique& stat);
	CStatistique operator+=(const CStatistique& stat);
	CStatistique operator-=(const CStatistique& stat);

	void printStat();

	int getHp() const { return hp; }
	void setHp(int value) { hp = value; }

	int getAgility() const { return agility;}
	void setAgility(int value) { agility = value; }
	
	int getSpeed() const { return speed; }
	void setSpeed(int value ) { speed = value; }

	int getStrength() const { return strength;}
	void setStrength(int value) { strength = value; }

	int getVitality() const { return vitality;}
	void setVitality(int value) { vitality = value; }

	int getWisdom() const { return wisdom;}
	void setWisdom(int value) { wisdom = value; }

	float getEvasion() const { return evasion;}
	void setEvasion(float value) { evasion = value; }

	float getSpecial() const { return special;}
	void setSpecial(float value) { special = value; }

private:
	int hp;
	int agility;
	int speed;
	int strength;
	int vitality;
	int wisdom;
	float evasion;
	float special;

};

