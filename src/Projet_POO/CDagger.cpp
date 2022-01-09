#include "CDagger.hpp"


CDagger::CDagger(){
}

void CDagger::lessDurability(){
    durability --;
    if (durability <= 0) {
        durability = 0;
        cout << "L'arme " << name << "se casse !" << endl;
    }
}