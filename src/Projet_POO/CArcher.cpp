#include "CArcher.hpp"

CArcher::CArcher()
{
	autorizedWeapons = { "Arc", "Dague" };
	curePoisonCharge = 3;
}

void CArcher::update()
{
	CCharacter::update();
}

int CArcher::doSpecialMove(int selectedMove, vector<CCharacter*> allies, vector<CCharacter*> enemies)
{
	if (selectedMove == 3) {
		return aim();
	}
	if (selectedMove == 4) {
		cout << "Allie disponible :" << endl;
		for (int i = 0; i < allies.size(); i++) {
			cout << i + 1 << " - " << allies[i]->getName() << endl;
		}

		cout << "Choisissez un allie : ";
		int selectedAlly = askNumber(1, (int)allies.size());

		cout << endl;

		return curePoison(allies[selectedAlly - 1]);
	}
	return 1;
}

void CArcher::printSpecialMoves()
{
	cout << "3 - Viser" << endl;
	cout << "4 - Soigner du poison - charge restante : " << curePoisonCharge << endl;
}

void CArcher::printCharacter(){
	
	cout << name << " : " << endl;
	cout << "\t" << classe << endl;
	cout << "\tCapacite special :" << endl;
	cout << "\t\tViser" << endl;
	cout << "\t\tSoigner du poison - 3 charges" << endl << endl;
	cout << "\tStatistique : " << endl;
	stat->printStat();
}

int CArcher::weaponAttack(CCharacter* target){
	int damage = (int)(8 * ((1.5 * stat->getAgility() + weapon->getDamage()) / target->stat->getVitality()) * (randomNumber(95, 105) / 100.0));


	if (CBow* bowWeapon = dynamic_cast<CBow*>(weapon)) {
		if (bowWeapon->isArrowLeft()) {
			int tmp = attack(target, damage);
			if (!tmp) {
				if (aiming) endAim();
				bowWeapon->useArrow();

			}
			return tmp;
		}
		else {
			cout << "l'arc n'a plus de fleche" << endl;
			return 1;
		}
	}
	else {
		return attack(target, damage);
	}
	

}

int CArcher::curePoison( CCharacter* character ){
	
	if(curePoisonCharge > 0){
		if (character->isAlive()) {
			if (character->isPoisoned()) {
				curePoisonCharge--;
				character->cure();
				return 0;
			}
			else {
				cout << "le joueur " << character->getName() << " n'est pas empoisonne" << endl;
			}
		}
		else {
			cout << character->getName() << "est mort, ne peut pas le soigner" << endl;
		}
	}
	else { 
		cout << "il n'y a plus de charge disponible pour soigner" << endl;
	}
	return 1;
}

int CArcher::aim() {
	if (CBow* bowWeapon = dynamic_cast<CBow*>(weapon)) {
		if (!aiming) {
			stat->setAgility(stat->getAgility() * 3);
			aiming = 1;
			cout << name << " vise" << endl;
			return 0;
		}
		else {
			cout << "Deja en train de viser" << endl;
		}
	}
	else {
		cout << name << " n'est pas equipe d'un arc" << endl;
	}
		
	return 1;
}

int CArcher::endAim(){
	if(aiming) {
		stat->setAgility(stat->getAgility() / 3);
		aiming = 0;
		cout << name << " a decoche sa fleche, et arrete de viser" << endl;
			return 0;
	}
	else {
		cout << "Ne vise pas" << endl;
	}
	return 1;
}
