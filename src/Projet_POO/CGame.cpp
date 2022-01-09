#include "CGame.hpp"
#include <stdlib.h>


CGame::CGame(vector<CCharacter*> tmpCharacters, vector<CWeapon*> tmpWeapons)
{
    weapons = tmpWeapons;
    characters = tmpCharacters;
}

int CGame::isTeamDead(vector<CCharacter*> team) {
    for (auto member : team) {
        if (member->isAlive()) {
            return 0;
        }
    }
    return 1;
}

void CGame::printTeams() {
    string head = "  - Equipe 1 -                                                    - Equipe 2 -  ";
    cout << head << endl;
    for (int i = 0; i < team1.size(); i++) {
        string tmp1 = "[" + team1[i]->printHp() + "] - "  + team1[i]->getName();
        string hp = team2[i]->printHp();
        reverse(hp.begin(), hp.end());
        string tmp2 = team2[i]->getName() + " - [" + hp + "]";
        int padding = (int)(head.size() - tmp1.size() - tmp2.size());

        cout << tmp1;
        for (int j = 0; j < padding; j++) {
            cout << " ";
        }
        cout << tmp2 << endl;
    }
    cout << endl;
}

void CGame::turn() {
    //on cherche qui à la plus petite vitesse
    int lowestSpeed = team1[0]->stat->getSpeed();
    CCharacter* charToPlay = team1[0];

    for (auto team : { team1 , team2 }) {
        for (auto member : team) {
            if (member->isAlive()) {
                if (member->getCurrentSpeed() < lowestSpeed) {
                    lowestSpeed = member->getCurrentSpeed();
                    charToPlay = member;
                }
            }
        }
    }
    if (!charToPlay) exit(0);

    charToPlay->resetSpeed();
    //on soustrait sa vitesse au autre perso
    for (auto team : { team1 , team2 }) {
        for (auto member : team) {
            if (member->isAlive()) {
                if (member != charToPlay) {
                    member->reduceSpeed(lowestSpeed);
                }
            }
        }
    }

    int teamFlag = 0;
    for (auto member : team1) {
        if (charToPlay == member) {
            teamFlag = 1;
            break;
        }
    }


    cout << endl;
    system("pause");

    system("cls");

    printTeams();

    charToPlay->update();
    
    cout << endl << "C'est le tour de " << charToPlay->getName() << " (equipe "<< (teamFlag ? "1" : "2") << ")" << endl;

    int failure = 1;
    int nbOfMoves = 2 + charToPlay->nbOfSpecialMoves();

    while (failure) {
        cout << "Action disponible :" << endl;
        charToPlay->printMoves();
        cout << "Selectionnez une action : ";

        int selectedMove = askNumber(1, nbOfMoves);

        cout << endl;

        if (teamFlag)
            failure = charToPlay->doMove(selectedMove, team1, team2);
        else
            failure = charToPlay->doMove(selectedMove, team2, team1);
        cout << endl;
    }
}

void CGame::battle() {
    while (1) {
        if (isTeamDead(team1)) {
            cout << "L'equipe 1 a perdu" << endl;
            return;
        }
        if (isTeamDead(team2)) {
            cout << "L'equipe 2 a perdu" << endl;
            return;
        }
        turn();
    }
}

vector<CCharacter*> CGame::createTeam(int nbCharacterPerTeam){
    
    if (nbCharacterPerTeam <= 0) {
        return {};
    }

    vector<CCharacter*> team;
    vector<CCharacter*> listCharacters;
    for(auto it : characters){
        listCharacters.push_back(createCharacter(it));
    }
    
	vector<CWeapon*> listWeapons;
    for(auto it : weapons){
        listWeapons.push_back(createWeapon(it));
    }

    vector<CWeapon*> tmp;


    while (nbCharacterPerTeam != 0) {
        int validation = 0, increment;
        int charIndex, weaponIndex;
        tmp.clear();

        while (!validation) {
            increment = 0;
            system("cls");
            for (auto character : listCharacters) {
                cout << increment << " - " << character->getName() << endl;
                increment++;
            }
            cout << "Choisissez un personnage : ";
            charIndex = askNumber(0, (int)listCharacters.size());

            system("cls");
            listCharacters[charIndex]->printCharacter();
            while (1) {
                cout << "Valider ? (O/N) : ";
                string ON;
                cin >> ON;
                if (ON == "O") {                   
                    validation = 1;
                    break;
                }
                if (ON == "N") {
                    break;
                }
                else {
                    cout << "Valeur incorect" << endl;
                }
            }
        }

        validation = 0;

        while (!validation) {
            increment = 0;
            system("cls");
            for (auto weapon : listWeapons) {
                for (auto autorizedWeapon : listCharacters[charIndex]->autorizedWeapons) {
                    if (weapon->getType() == autorizedWeapon) {
                        cout << increment << " - " << weapon->getName() << endl;
                        increment++;
                        tmp.push_back(createWeapon(weapon));
                    }
                }
            }
            cout << "Choisissez une arme : " << endl;
            weaponIndex = askNumber(0, (int)tmp.size());
            system("cls");
            tmp[weaponIndex]->printWeapon(); 
            while (1) {
                cout << "Valider ? (O/N) : "; 
                string ON; 
                cin >> ON;
                if (ON == "O") { 
                    validation = 1;
                    break;
                }
                if (ON == "N") {
                    break;
                }
                else {
                    cout << "Valeur incorect" << endl;
                }
            }
           
        }
        team.push_back(createCharacterWithWeapon(listCharacters[charIndex], tmp[weaponIndex]));
        for (int i = 0; i < listWeapons.size(); i++) {
            if (listWeapons[i]->getName() == tmp[weaponIndex]->getName()) {
                listWeapons.erase(listWeapons.begin() + i);
                break;
            }
        }
        listCharacters.erase(listCharacters.begin() + charIndex);
        nbCharacterPerTeam--;
    }
    return team;
}

void CGame::presetTeam()
{
    team1.push_back(createCharacterWithWeapon(characters[0], weapons[0]));
    team1.push_back(createCharacterWithWeapon(characters[1], weapons[1]));
    team1.push_back(createCharacterWithWeapon(characters[2], weapons[2]));
    team1.push_back(createCharacterWithWeapon(characters[4], weapons[3]));
    team2.push_back(createCharacterWithWeapon(characters[3], weapons[6]));
    team2.push_back(createCharacterWithWeapon(characters[5], weapons[4]));
    team2.push_back(createCharacterWithWeapon(characters[6], weapons[7]));
    team2.push_back(createCharacterWithWeapon(characters[7], weapons[5]));

}

CCharacter* CGame::createCharacter(CCharacter* charToClone) {
	string classe = charToClone->getClasse();
	if (classe == "Guerrier") return dynamic_cast<CCharacter*>(new CWarrior(charToClone));
	if (classe == "Mage") return dynamic_cast<CCharacter*>(new CMage(charToClone));
	if (classe == "Archer") return dynamic_cast<CCharacter*>(new CArcher(charToClone));
	if (classe == "Voleur") return dynamic_cast<CCharacter*>(new CRogue(charToClone));
	else return nullptr;
}

CWeapon* CGame::createWeapon(CWeapon* weaponToClone) {
    string type = weaponToClone->getType();
    if (type == "Epee") return dynamic_cast<CWeapon*>(new CSword(weaponToClone));
    if (type == "Dague") return dynamic_cast<CWeapon*>(new CDagger(weaponToClone));
    if (type == "Baton") return dynamic_cast<CWeapon*>(new CStaff(weaponToClone));
    if (type == "Arc") return dynamic_cast<CWeapon*>(new CBow(weaponToClone));
    else return nullptr;
}

CCharacter* CGame::createCharacterWithWeapon(CCharacter* charToClone, CWeapon* weaponToClone) {
	CCharacter* newChar = createCharacter(charToClone);
    CWeapon* newWeapon = createWeapon(weaponToClone);
	newChar->equipWeapon(newWeapon);
	return newChar;
}