#include "CSword.hpp"


CSword::CSword(){}

void CSword::lessDurability(){
    durability -= randomNumber(2,4);
    if (durability <= 0) {
        durability = 0;
        cout << "L'arme " << name << "se casse !" << endl;
    }
}