#pragma once
#include "CCharacter.hpp"
#include "CDagger.hpp"
#include "utils.h"

class CRogue : public CCharacter
{
public:
	CRogue();
	CRogue(CCharacter* charToClone) : CCharacter(charToClone) {
		autorizedWeapons = { "Arc", "Dague" };
		stealthCD = 0; 
		stealth = 0;
		poisonProbability = 0.33f;
	}
	virtual ~CRogue() {};

	void update();

	int isStealth() const { return stealth; }

	int nbOfSpecialMoves() { return 1; }
	int doSpecialMove(int selectedMove, vector<CCharacter*> allies, vector<CCharacter*> enemies);

	void printSpecialMoves();
	void printCharacter();

	int weaponAttack(CCharacter* target);
	int getStealth();
	int poison(); //return 1 if the attack poison the target

	
private:
	int stealthCD;
	int stealth; //nb de tour restant à être invisible
	float poisonProbability; //probabilité d'empoisoner avec une attaque
};

