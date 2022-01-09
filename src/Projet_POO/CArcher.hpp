#pragma once
#include "CCharacter.hpp"
#include "CBow.hpp"
#include <string>

class CArcher : public CCharacter
{
public:
	CArcher();
	CArcher(CCharacter* charToClone) : CCharacter(charToClone) {
		autorizedWeapons = { "Arc", "Dague" };
		curePoisonCharge = 3;
		aiming = 0; 
	};
	virtual ~CArcher() {};

	void update();

	int nbOfSpecialMoves() { return 2; }
	int doSpecialMove(int selectedMove, vector<CCharacter*> allies, vector<CCharacter*> enemies);

	void printSpecialMoves();
	void printCharacter();

	int weaponAttack(CCharacter* target);
	int aim();
	int endAim();
	int curePoison(CCharacter* character);

private:
	int aiming;
	int curePoisonCharge;

};

