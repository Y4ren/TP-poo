#include "CCharacter.hpp"
#include "CRogue.hpp"

using namespace std;

CCharacter::CCharacter(){
    currentSpeed = 0;
    currentHp = 0;
    poisonFlag = 0;
    forceToAttack = 0;
    characterToAttack = nullptr;
    stat = new CStatistique();
    weapon = new CWeapon();
}

CCharacter::CCharacter(CCharacter* character)
{
    name = character->getName();
    classe = character->getClasse();
    currentSpeed = character->getCurrentSpeed();
    currentHp = character->getCurrentHp();
    poisonFlag = 0;

    stat = new CStatistique();
    weapon = new CWeapon();

    *stat = *(character->stat);
    *weapon = *(character->weapon);
}

int CCharacter::isAlive()
{
    return currentHp;
}

void CCharacter::heal(int value)
{
    currentHp += value;
    if (currentHp > stat->getHp()) {
        value -= currentHp - stat->getHp();
        currentHp = stat->getHp();
    }
    cout << name << " recupere " << value << " points de vie" << endl;
}

void CCharacter::cure()
{
    cout << name << " n'est plus empoisonne" << endl;
    poisonFlag = 0;
}

void CCharacter::getDamaged(int value)
{
    currentHp -= value;
    cout << name << " perd " << value << " points de vie !" << endl;

    if (currentHp <= 0) {
        currentHp = 0;
        cout << name << " tombe au combat !" << endl;
    }
}

void CCharacter::getPoisoned()
{
    if (!poisonFlag) {
        cout << name << " se fait empoisonner" << endl;
    }
    poisonFlag = 1; 
}

void CCharacter::update()
{
    if (isPoisoned()) {
        cout << name << " subit des degat d'empoisonement" << endl;
        getDamaged(stat->getHp() / 8);
    }
    forceToAttack--;
    if (forceToAttack <= 0) {
        forceToAttack = 0;
        characterToAttack = nullptr;
    }
}

int CCharacter::doMove(int selectedMove, vector<CCharacter*> allies, vector<CCharacter*> enemies)
{
    if (selectedMove == 1) {
        cout << "Ennemie disponible :" << endl;
        for (int i = 0; i < enemies.size(); i++) {
            cout << i + 1 << " - " << enemies[i]->getName() << endl;
        }

        cout << "Choisissez un ennemie : ";
        long long int selectedEnemy = askNumber(1, (int)enemies.size());

        cout << endl;

        if (CRogue* rogue = dynamic_cast<CRogue*>(enemies[selectedEnemy - 1])) {
            if (rogue->isStealth()) {
                int enemiesAlive = 0;
                for (auto enemy : enemies) {
                    if (enemies[selectedEnemy - 1] != enemy) {
                        if (enemy->isAlive()) {
                            enemiesAlive = 1;
                            break;
                        }
                    }
                }
                if (enemiesAlive) {
                    cout << rogue->getName() << " ne peut pas etre une cible" << endl;
                    return 1;
                }
            }
        }

        return basicAttack(enemies[selectedEnemy-1]);
    }
    if (selectedMove == 2) {
        cout << "Ennemie disponible :" << endl;
        for (int i = 0; i < enemies.size(); i++) {          
            cout << i + 1 << " - " << enemies[i]->getName() << endl;
        }

        cout << "Choisissez un ennemie : ";
        long long int selectedEnemy = askNumber(1, (int)enemies.size());

        cout << endl;
        
        if (CRogue* rogue = dynamic_cast<CRogue*>(enemies[selectedEnemy - 1])) {
            if (rogue->isStealth()) {
                int enemiesAlive = 0;
                for (auto enemy : enemies) {
                    if (enemies[selectedEnemy - 1] != enemy) {
                        if (enemy->isAlive()) {
                            enemiesAlive = 1;
                            break;
                        }
                    }
                }
                if (enemiesAlive) {
                    cout << rogue->getName() << " ne peut pas etre une cible" << endl;
                    return 1;
                }
            }
        }                                       

        return weaponAttack(enemies[selectedEnemy - 1]);
    }
    if (selectedMove > 2) {
        return doSpecialMove(selectedMove, allies, enemies);
    }
    return 1;
}

void CCharacter::printMoves()
{
    cout << "1 - Attaque a main nue" << endl;
    cout << "2 - Attaque avec arme" << endl;
    printSpecialMoves();
}


string CCharacter::printHp()
{
    int tenPercent = currentHp * 14 / stat->getHp();
    string result = "";

    if (isAlive())
        result += "#";
    else
        result += " ";

    for (int i = 0; i < 14; i++) {
        if (i < tenPercent)
            result += '#';
        else
            result += ' ';
    }

    return result;
}

int CCharacter::critical()
{
    return (weapon->getCriticalRate() * 100) > randomNumber(101);
}



int CCharacter::attack(CCharacter* target, int damage)
{
    if (target->isAlive()) {
        if ( !forceToAttack || target == characterToAttack) {
            if (target->evasion()) {
                cout << target->getName() << " esquive l'attaque !" << endl;
                return 0;
            }
            if (CSword* sword = dynamic_cast<CSword*>(target->weapon)) {
                if (randomNumber(0, 101) < 10) {
                    cout << target->getName() << " a pare l'attaque" << endl;
                    return 0;
                }
            }
            if (critical()) {
                cout << "COUP CRITIQUE !" << endl;
                damage *= 2;
            }
            target->getDamaged(damage);
            return 0;
        }
        else {
            cout << name << " ne peut attaquer que " << characterToAttack->getName() << endl;
        }
    }
    else {
        cout << target->getName() << " est deja mort :(" << endl;
    }
    return 1;
}

int CCharacter::basicAttack(CCharacter* target)
{
    int damage = (int)(5 * ((stat->getStrength()) / target->stat->getVitality()) * (randomNumber(95, 105) / 100.0f));
    return attack(target, damage);
}

int CCharacter::evasion(){
    return (stat->getEvasion() * 100) > randomNumber(101);
}

void CCharacter::removeWeapon(){
    *stat = *stat - *(weapon->stat);
    delete weapon; 
}

void CCharacter::equipWeapon(CWeapon* weaponToEquip){
    *stat = *stat + *(weaponToEquip->stat);
    currentSpeed += weaponToEquip->stat->getSpeed();
    currentHp += weaponToEquip->stat->getHp();

    weapon = weaponToEquip;
}