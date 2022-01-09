#pragma once
#include "CCharacter.hpp"
#include "CStaff.hpp"
#include "time.h"
#include "CDagger.hpp"
#include "CSword.hpp"

class CMage : public CCharacter
{
public:
	CMage();
	CMage(CCharacter* charToClone);
	virtual ~CMage() {};

	void update() {
		CCharacter::update();
		healCD--;
		if (healCD < 0) healCD = 0;
		enchantCD--;
		if (enchantCD < 0) enchantCD = 0;

	}

	int nbOfSpecialMoves() { return 3; }
	int doSpecialMove(int selectedMove, vector<CCharacter*> allies, vector<CCharacter*> enemies);

	void printSpecialMoves();
	void printCharacter();

	int weaponAttack(CCharacter* target);

	int useMana(int value);
	int manaRegen();
	int healAlly(CCharacter* ally);
	int enchant(CWeapon* weaponToEnchant); // 0 if all is good

	void setMana(int value) { mana = value; }
	int getMana() const { return mana; }

private:
	int healCD;
	int enchantCD;
	int mana;
};

