#include "CMage.hpp"

CMage::CMage()
{
	healCD = 0;
	enchantCD = 0;
	mana = 0;
	autorizedWeapons = { "Dague", "Baton" };
}

CMage::CMage(CCharacter* charToClone) : CCharacter{ charToClone } { 
	healCD = 0; 
	enchantCD = 0; 
	if (CMage* mage = dynamic_cast<CMage*>(charToClone)) {
		mana = mage->getMana();
	}
	autorizedWeapons = { "Dague", "Baton" };
}


int CMage::doSpecialMove(int selectedMove, vector<CCharacter*> allies, vector<CCharacter*> enemies)
{
	if (selectedMove == 3) {
		return manaRegen();
	} 
	if (selectedMove == 4) {
		cout << "Allies disponible :" << endl;
		for (int i = 0; i < allies.size(); i++) {
			cout << i + 1 << " - " << allies[i]->getName() << endl;
		}
		cout << "Selectionne un allie : ";
		long long int selectedAlly = askNumber(1, (int)allies.size());

		cout << endl;

		return healAlly(allies[selectedAlly - 1]);
	} 
	if (selectedMove == 5) {
		cout << "Allies disponible :" << endl;
		for (int i = 0; i < allies.size(); i++) {
			cout << i + 1 << " - " << allies[i]->getName() << " : " << allies[i]->weapon->getName() << endl;
		}

		cout << "Selectionne un allie : ";
		long long int selectedAlly = askNumber(1, (int)allies.size());

		cout << endl;
		if (!allies[selectedAlly - 1]->isAlive())
		{
			cout << "ca ne sert a rien d'enchanter l'arme d'un mort" << endl;
			return 1;
		}
		return enchant(allies[selectedAlly - 1]->weapon);
	}
	return 1;
}

void CMage::printSpecialMoves()
{
	cout << "3 - Regeneration de Mana         - Mana restant : " << mana << endl;
	cout << "4 - Soigner un personnage        - Cout en Mana : 5  - Cooldown : " << healCD << endl;
	cout << "5 - Enchanter une arme de melee  - Cout en Mana : 7  - Cooldown : " << enchantCD << endl;
}

void CMage::printCharacter(){
	
	cout << name  << " : " << endl;
	cout << "\t" << classe << endl;
	cout << "\tCapacite special :" << endl;
	cout << "\t\tPossede un jauge de mana" << endl;
	cout << "\t\tSoigne entre 30 et 90 point de vie si il combat avec un baton - cout 5 , CD 4 tours" << endl;
	cout << "\t\tPeut se regenerer entre 5 et 10 point de mana" << endl;
	cout << "\t\tPeut enchanter une arme de melee - cout 7 mana , CD 3 tours " << endl << endl;
	cout << "\tStatistique : " << endl;
	cout << "\t\tMana : " << mana << endl;
	stat->printStat();

}


int CMage::weaponAttack(CCharacter* target){
	if (CStaff* staffWeapon = dynamic_cast<CStaff*>(weapon)) {
		if (useMana(staffWeapon->getManaCost())) {
			return 1;
		}
	}
	int damage = (int)(7 * ((3*stat->getWisdom() + weapon->getDamage()) / target->stat->getVitality()) * (randomNumber(95, 105) / 100.0));
	return attack(target, damage);
}


int CMage::useMana(int value){
	if (value < mana) {
		mana -= value;
		return 0;
	}
	else {
		cout << "Mana insuffisant" << endl;
	}
	return 1;
}

int CMage::manaRegen (){
	int rdm = randomNumber(5, 11);
	mana += rdm;
	cout << name << " a regenere " << rdm << " points de mana" << endl;
	return 0;
}

int CMage::healAlly(CCharacter* ally){
	if (CStaff* staffWeapon = dynamic_cast<CStaff*>(weapon)) {
		if(mana >= 5){
			if (!healCD) {
				if (ally->isAlive()) {
					useMana(5);
					int rdm = randomNumber(30, 91);
					ally->heal(rdm);
					healCD = 4;
					return 0;
				}
				else {
					cout << "Ne peut pas soigner un allie mort" << endl;
				}
			}
			else {
				cout << "Capacite en rechargement" << endl;
			}
		}
		else {
			cout << "Mana insuffisant" << endl;
		}
	}
	else {
		cout << "Le mage ne peut pas soigner si il ne possede pas un baton " << endl;
	}
	return 1;
}

int CMage::enchant(CWeapon* weaponToEnchant){
	if (CMelee* meleeWeapon = dynamic_cast<CMelee*>(weaponToEnchant)) {
		if(mana >= 7 ){
			if(!enchantCD){
				meleeWeapon->setDamage( (int)(meleeWeapon->getDamage() * 1.5f));
				enchantCD = 3;
				cout << meleeWeapon->getName() << " a ete enchante" << endl;
				return 0;
			}
			else { 
				cout << "la competence n'est pas disponible" << endl; 
			}
		}
		else{ 
			cout << "Mana insuffisant" << endl; 
		}
	}
	else { 
		cout << "l'arme choisie n'est pas une arme de melee" << endl ; 
	}
	return 1;
}

