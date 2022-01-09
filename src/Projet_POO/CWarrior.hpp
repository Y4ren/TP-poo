#pragma once
#include "CCharacter.hpp"
#include "time.h"
#include "CSword.hpp"
#include "CGame.hpp"

class CWarrior : public CCharacter
{
public:
	CWarrior();		
	CWarrior(CCharacter* charToClone) : CCharacter { charToClone } { 
		autorizedWeapons = { "Epee", "Dague" };
		howlCD = 0; 
	}
	virtual ~CWarrior() {};

	void update() {
		CCharacter::update();
		howlCD--;
		if (howlCD < 0) howlCD = 0;
	}

	int nbOfSpecialMoves() { return 2; }
	int doSpecialMove(int selectedMove, vector<CCharacter*> allies, vector<CCharacter*> enemies);

	void printSpecialMoves();
	void printCharacter();

	int howl( vector<CCharacter*> enemies); //return 0 if all sounds good
	void lessHowlCD();
	int isHowlAvailable(); //return 1 if available
	int repair(CWeapon* mate);
	void parade();
	int weaponAttack(CCharacter* target);


private:
	int howlCD;
};

