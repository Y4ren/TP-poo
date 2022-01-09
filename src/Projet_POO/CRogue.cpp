#include "CRogue.hpp"

CRogue::CRogue()
{				   
	autorizedWeapons = { "Arc", "Dague" };
	stealthCD = 0;
	stealth = 0;
	poisonProbability = 0.33f;
}

void CRogue::update()
{
	CCharacter::update();
	stealthCD--;
	if (stealthCD < 0) stealthCD = 0;
	stealth--;
	if (stealth < 0) stealth = 0;
}

int CRogue::doSpecialMove(int selectedMove, vector<CCharacter*> allies, vector<CCharacter*> enemies)
{
	if (selectedMove == 3) {
		return getStealth();
	}
	return 1;
}

void CRogue::printSpecialMoves()
{
	cout << "3 - Se rendre furtif      - Cooldown : " << stealthCD << endl;
}

void CRogue::printCharacter(){
	
	cout << name << " : " << endl;
	cout << "\t" << classe << endl;
	cout << "\tCapacite special :" << endl;
	cout << "\t\tSes attaque on un chance d'empoisonner l'enemie si il est equipe d'une dague" << endl;
	cout << "\t\tIl peut devenir invisible pendant 1 a 2 tours - CD 4 tours" << endl << endl;
	cout << "\tStatistique : " << endl;
	stat->printStat();

}

int CRogue::weaponAttack(CCharacter* target){
	int damage = (int)(7 * ((2*stat->getAgility() + weapon->getDamage())/ target->stat->getVitality()) * (randomNumber(95, 105) / 100.0f));
	if (poison())
		target->getPoisoned();
	int tmp = attack(target, damage);
	if (CMelee* melee = dynamic_cast<CMelee*>(weapon)) {
		melee->lessDurability();
	}
	return tmp;
}

int CRogue::getStealth(){
	if(!stealthCD){
		stealth = randomNumber(1,3);
		stealthCD = 4;
		cout << name << " se rend furtif" << endl;
		return 0;
	}
	else { 
		cout << "la competence \"Se rendre furtif\" n'est pas disponible"; 
	}
	return 1;
}

int CRogue::poison(){
	if (CDagger* dagger = dynamic_cast<CDagger*>(weapon)) {
		return (randomNumber(0, 101) / 100.0) < poisonProbability;
	}
	return 0;
}