#include "CWeapon.hpp"

CWeapon::CWeapon()
{
	stat = new CStatistique();
	damage = 0;
	criticalRate = 0;
}

CWeapon::CWeapon(CWeapon* weapon)
{
	name = weapon->getName();
	type = weapon->getType();
	damage = weapon->getDamage();
	criticalRate = weapon->getCriticalRate();
	
	stat = new CStatistique();
	*stat = *(weapon->stat);
}

void CWeapon::printWeapon(){
	cout << "Nom : " + getName() << endl;
	cout << "\tType : " + getType() << endl;
	cout << "\tDegat : " + to_string(getDamage()) << endl;
	cout << "\tChance de critique : " + to_string(criticalRate) << endl;

	cout << endl << "\tModification de Statistique : " << endl;
	stat->printStat();
}