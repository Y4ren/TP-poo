#include "CWarrior.hpp"

CWarrior::CWarrior()
{
	autorizedWeapons = { "Epee", "Dague" };
	howlCD = 0;
}

int CWarrior::weaponAttack(CCharacter* target){
	if (CMelee* meleeWeapon = dynamic_cast<CMelee*>(weapon)) {
		if (!meleeWeapon->isBroken()) {
			int damage = (int)(10 * ((2*stat->getStrength() + weapon->getDamage()) / target->stat->getVitality()) * (randomNumber(85, 100) / 100.0));
			if (!attack(target, damage)) {
				meleeWeapon->lessDurability();
				return 0;
			}
		}
		else {
			cout << "Son arme est casse, il ne peut pas attaquer avec." << endl;
		}
	}
	return 1;
}

void CWarrior::parade(){
	if (CSword* swordWeapon = dynamic_cast<CSword*>(weapon)) {
		stat->setEvasion(stat->getEvasion() + 0.1f);
	}
}

int CWarrior::doSpecialMove(int selectedMove, vector<CCharacter*> allies, vector<CCharacter*> enemies)
{
	if (selectedMove == 3) {
		return howl(enemies);
	}
	if (selectedMove == 4) {
		cout << "Allie disponible :" << endl;
		for (int i = 0; i < allies.size(); i++) {
			cout << i + 1 << " - " << allies[i]->getName() << " : " << allies[i]->weapon->getName() << endl;
		}
		cout << "Selectionnez un allie : ";
		long long int selectedAlly = askNumber(1, (int)allies.size());

		cout << endl;

		if (!allies[selectedAlly - 1]->isAlive())
		{
			cout << "ca ne sert a rien d'enchanter l'arme d'un mort" << endl;
			return 1;
		}

		return repair(allies[selectedAlly - 1]->weapon);
	}
	return 1;
}

void CWarrior::printSpecialMoves()
{
	cout << "3 - Hurlement			- Cooldown : " << to_string(howlCD) << endl;
	cout << "4 - reparer une arme" << endl;
}


void CWarrior::printCharacter(){
	
	cout << name << endl;
	cout << classe << endl;
	cout << "\tCapacite special :" << endl;
	cout << "\t\tLes epees lui donne un bonus d'esquive" << endl;
	cout << "\t\tIl peut pousser un hurlement qui oblige ses enemies a l'attaquer pendant 1 a 2 tours - CD 4 tours" << endl;
	cout << "\t\tIl peut reparer une arme (entre +15 et +3 de durabilite) et reparer une arme cassee (retour a 1 de durabilite)" << endl << endl;
	cout << "\tStatistique : " << endl;
	stat->printStat();

}

int CWarrior::howl(vector<CCharacter*> enemies)	{
	if (howlCD == 0) {
		for (auto enemy : enemies) {
			if (enemy->isAlive()) {
				enemy->setForceToAttack(randomNumber(2, 4));
				enemy->setCharacterToAttack(this);
			}
		}
		howlCD = 4;
		cout << name << " provoque l'equipe adverse >:(" << endl;
		return 0;

	}
	else { 
		cout << " La competence \"hurlement\" n'est pas disponible" << endl;
	}
	return 1;
}

int CWarrior::repair(CWeapon* weaponToRepair){

	if (CMelee* meleeWeapon = dynamic_cast<CMelee*>(weaponToRepair)) {
		if (meleeWeapon->getDurability() != meleeWeapon->getInitialD()) {
			if (meleeWeapon->isBroken()) {
				meleeWeapon->repair(1);
			}
			else {
				meleeWeapon->repair(randomNumber(1, 15));
			}
			cout << "Arme repare avec succes !" << endl;
			return 0;
		}
		else {
			cout << "L'arme est deja entierrement repare" << endl;
		}
	}
	else {
		cout << "L'arme cible (" << weaponToRepair->getType() << ") n'est pas reparable" << endl;
	}
	return 1;

}