#include "jdcParser.hpp"
#include <stdlib.h>

vector<CCharacter*> parseCharacter(string fileName) {
	ifstream charFile(fileName);
	if (!charFile) {
		cout << "Impossible d'ouvrir le fichier :" << fileName << endl;
		exit(1);
	}

	vector<CCharacter*> characters = {};

	string line;
	while (getline(charFile, line)) {
		if (line != "Character") continue;
		getline(charFile, line);

		CCharacter* newCharacter;
		string classe = line;
		classe.erase(classe.begin(), classe.begin() + classe.rfind('\t') + 1);

		if (classe == "Guerrier") {
			newCharacter = new CWarrior();
		}
		else if (classe == "Mage") {
			newCharacter = new CMage();
		}
		else if (classe == "Archer") {
			newCharacter = new CArcher();
		}
		else if (classe == "Voleur") {
			newCharacter = new CRogue();
		}
		else {
			cout << "Classe inconnue :" << classe << endl;
			exit(1);
		}
		newCharacter->setClasse(classe);

		getline(charFile, line);
		do {
			string attribute = line;
			string value = line;
			
			attribute.erase(attribute.begin());
			attribute.erase(attribute.begin() + attribute.find('\t'), attribute.end());
			
			value.erase(value.begin(), value.begin() + value.rfind('\t') + 1);

			if (attribute == "Nom") {
				newCharacter->setName(value);
			}
			else if (attribute == "Vitesse") {
				newCharacter->stat->setSpeed(stoi(value));
				newCharacter->setCurrentSpeed(stoi(value));
			}
			else if (attribute == "Attaque") {
				newCharacter->stat->setStrength(stoi(value));
			}
			else if (attribute == "Intelligence") {
				newCharacter->stat->setWisdom(stoi(value));
				if (CMage* mage = dynamic_cast<CMage*>(newCharacter)) {
					mage->setMana(stoi(value) * 10);
				}
			}
			else if (attribute == "HP") {
				newCharacter->stat->setHp(stoi(value));
				newCharacter->setCurrentHp(stoi(value));
			}
			else if (attribute == "Defense") {
				newCharacter->stat->setVitality(stoi(value));
			}
			else if (attribute == "Dodge") {
				newCharacter->stat->setEvasion(stof(value));
			}
			else if (attribute == "Agilite") {
				newCharacter->stat->setAgility(stoi(value));
			}
			else if (attribute == "special") {
				newCharacter->stat->setSpecial(stof(value));
			}
			getline(charFile, line);
		} while (line != "EndCharacter");
		characters.push_back(newCharacter);
	}
	return characters;
}

vector<CWeapon*> parseWeapon(string fileName) {
	ifstream weaponFile(fileName);
	if (!weaponFile) {
		cout << "Impossible d'ouvrir le fichier :" << fileName << endl;
	}

	vector<CWeapon*> weapons = {};

	string line;
	while (getline(weaponFile, line)) {
		if (line != "Weapon") continue;
		getline(weaponFile, line);

		//on crée un nouveau personnage 
		CWeapon* newWeapon;
		string type = line;
		type.erase(type.begin(), type.begin() + type.rfind('\t') + 1);

		if (type == "Baton") {
			newWeapon = new CStaff();
		}
		else if (type == "Epee") {
			newWeapon = new CSword();
		}
		else if (type == "Arc") {
			newWeapon = new CBow();
		}
		else if (type == "Dague") {
			newWeapon = new CDagger();
		}
		else {
			cout << "Type d'arme inconnue :" << type << endl;
			exit(1);
		}
		newWeapon->setType(type);

		getline(weaponFile, line);
		do {
			string attribute = line;
			string value = line;

			attribute.erase(attribute.begin());
			attribute.erase(attribute.begin() + attribute.find('\t'), attribute.end());

			value.erase(value.begin(), value.begin() + value.rfind('\t') + 1);

			if (attribute == "Nom") {
				newWeapon->setName(value);
			}
			else if (attribute == "Degat") {
				newWeapon->setDamage(stoi(value));
			}
			else if (attribute == "Critique") {
				newWeapon->setCriticalRate(stof(value));
			}
			else if (attribute == "Durabilite") {
				if (CMelee* meleeWeapon = dynamic_cast<CMelee*>(newWeapon)) {
					meleeWeapon->setDurability(stoi(value));
					meleeWeapon->setInitialD(stoi(value));
				} else {
					cout << newWeapon->getType() << " ne peut pas avoir de la durabilite." << endl;
					exit(1);
				}
			}
			else if (attribute == "Cout") {
				if (CStaff* staffWeapon = dynamic_cast<CStaff*>(newWeapon)) {
					staffWeapon->setManaCost(stoi(value));
				}
				else {
					cout << newWeapon->getType() << " ne peut pas avoir un cout en mana." << endl;
					exit(1);
				}
			}
			else if (attribute == "Fleche") {
				if (CBow* bowWeapon = dynamic_cast<CBow*>(newWeapon)) {
					bowWeapon->setArrow(stoi(value));
				}
				else {
					cout << newWeapon->getType() << " ne peut pas avoir de fleches." << endl;
					exit(1);
				}
			}
			else if (attribute == "Vitesse") {
				newWeapon->stat->setSpeed(stoi(value));
			}
			else if (attribute == "Attaque") {
				newWeapon->stat->setStrength(stoi(value));
			}
			else if (attribute == "Intelligence") {
				newWeapon->stat->setWisdom(stoi(value));
			}
			else if (attribute == "HP") {
				newWeapon->stat->setHp(stoi(value));
			}
			else if (attribute == "Defense") {
				newWeapon->stat->setVitality(stoi(value));
			}
			else if (attribute == "Dodge") {
				newWeapon->stat->setEvasion(stof(value));
			}
			else if (attribute == "Agilite") {
				newWeapon->stat->setAgility(stoi(value));
			}
			else if (attribute == "special") {
				newWeapon->stat->setSpecial(stof(value));
			}
			getline(weaponFile, line);
		} while (line != "EndWeapon");
		weapons.push_back(newWeapon);
	}
	return weapons;
}