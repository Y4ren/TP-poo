#include "CStatistique.hpp"

CStatistique::CStatistique()
{
	hp = 0;
	agility = 0;
	speed = 0;
	strength = 0;
	vitality = 0;
	wisdom = 0;
	evasion = 0;
	special = 0;
}


CStatistique CStatistique::operator+(const CStatistique& stat)
{
	CStatistique newStat = CStatistique();
	newStat.setHp(hp + stat.getHp());
	newStat.setAgility(agility + stat.getAgility());
	newStat.setSpeed(speed + stat.getSpeed());
	newStat.setStrength(strength + stat.getStrength());
	newStat.setSpecial(special + stat.getSpecial());
	newStat.setWisdom(wisdom + stat.getWisdom());
	newStat.setVitality(vitality + stat.getVitality());
	newStat.setEvasion(evasion + stat.getEvasion());
	return newStat;
}

CStatistique CStatistique::operator-(const CStatistique& stat)
{
	CStatistique newStat = CStatistique();
	newStat.setHp(hp - stat.getHp());
	newStat.setAgility(agility - stat.getAgility());
	newStat.setSpeed(speed - stat.getSpeed());
	newStat.setStrength(strength - stat.getStrength());
	newStat.setSpecial(special - stat.getSpecial());
	newStat.setWisdom(wisdom - stat.getWisdom());
	newStat.setVitality(vitality - stat.getVitality());
	newStat.setEvasion(evasion - stat.getEvasion());
	return newStat;
}

void CStatistique::printStat(){

	if (hp) cout << "\t\tHP : " + to_string(hp) << endl; 
	if (vitality) cout << "\t\tDefense : " + to_string(vitality) << endl;
	if (strength) cout << "\t\tAttaque : " + to_string(strength) << endl;
	if (wisdom) cout << "\t\tIntelligence : " + to_string(wisdom) << endl;
	if (agility) cout << "\t\tAgilite: " + to_string(agility) << endl;
	if (speed) cout << "\t\tVitesse : " + to_string(speed) << endl;
	if (evasion) cout << "\t\tDodge : " + to_string(evasion) << endl;
	if (special) cout << "\t\tSpecial: " + to_string(special) << endl;
	cout << endl;
}