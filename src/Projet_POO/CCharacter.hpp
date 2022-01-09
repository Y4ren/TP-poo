#pragma once
#include <string>
#include <cstdlib>
#include <iostream>

#include "CStatistique.hpp"
#include "CWeapon.hpp"
#include "CSword.hpp"
#include "utils.h"

using namespace std;

class CCharacter
{
public:
	CCharacter();
	virtual ~CCharacter() {
		delete stat;
		delete weapon;
	};
	CCharacter(CCharacter* character);

	int isAlive();
	void heal(int value);
	void cure();
	void getDamaged(int value);
	void getPoisoned();
	int isPoisoned() { return poisonFlag; }

	virtual void update();

	virtual int nbOfSpecialMoves() { return 1; }
	int doMove(int selectedMove, vector<CCharacter*> allies, vector<CCharacter*> enemies);
	virtual int doSpecialMove(int selectedMove, vector<CCharacter*> allies, vector<CCharacter*> enemies) { return 1; }

	void printMoves(); 
	virtual void printSpecialMoves() {};
	virtual void printCharacter() {};
	string printHp();


	int attack(CCharacter* target, int damage);
	int basicAttack(CCharacter* target);
	virtual int weaponAttack(CCharacter* target) = 0;

	int critical();
	int evasion(); 

	void removeWeapon();
	void equipWeapon(CWeapon* weaponToEquip);

	void reduceSpeed(int value) { currentSpeed -= value; }
	void resetSpeed() { currentSpeed = stat->getSpeed(); }

	void setCurrentSpeed(int value) { currentSpeed = value; }
	int getCurrentSpeed() const { return currentSpeed; }

	void setCurrentHp(int value) { currentHp = value; }
	int getCurrentHp() const { return currentHp; }

	void setName(string value) { name = value; }
	string getName() const { return name; }

	void setClasse(string value) { classe = value; }
	string getClasse() const { return classe; }

	void setPoisonFlag(int value) { poisonFlag = value; }
	int getPoisonFlag() const { return poisonFlag; }

	void setForceToAttack(int value) { forceToAttack = value; }
	int getForceToAttack() const { return forceToAttack; }

	void setCharacterToAttack(CCharacter* value) { characterToAttack = value; }
	CCharacter* getCharacterToAttack() const { return characterToAttack; }

	CStatistique* stat;
	CWeapon* weapon;
	vector<string> autorizedWeapons;


protected:
	string name;
	string classe;

private:
	int currentHp;
	int currentSpeed;
	int poisonFlag;
	int forceToAttack;
	CCharacter* characterToAttack;
};

