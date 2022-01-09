#pragma once
#include <vector>
#include <cstdlib>
#include <string>

#include "CArcher.hpp"
#include "CRogue.hpp"
#include "CMage.hpp"
#include "CWarrior.hpp"

#include "CBow.hpp"
#include "CDagger.hpp"
#include "CStaff.hpp"
#include "CSword.hpp"

using namespace std;

class CGame
{
public:
	CGame(vector<CCharacter*> tmpCharacters, vector<CWeapon*> tmpWeapons);
	~CGame() {
		team1.clear();
		team2.clear();
		characters.clear();
		weapons.clear();
	};

	vector<CCharacter*> createTeam(int nbCharacterPerTea);

	void printTeams();

	void battle();
	void turn();
	int isTeamDead(vector<CCharacter*> team);

	void presetTeam();

	void loadTeam(int numCharacter, vector<CCharacter*> team);
	void loadTeam(int numCharacter, int numWeapon, vector<CCharacter*> team);

	CCharacter* createCharacter(CCharacter* charToClone);
	CWeapon* createWeapon(CWeapon* weaponToClone);
	CCharacter* createCharacterWithWeapon(CCharacter* charToClone, CWeapon* weapon);

	vector<CCharacter*> team1;
	vector<CCharacter*> team2;

private:
	vector<CCharacter*> characters;
	vector<CWeapon*> weapons;
};

