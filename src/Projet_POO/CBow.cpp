#include "CBow.hpp"

CBow::CBow(){
    arrow = 0;
}

void CBow::useArrow(){
    arrow -= 1;
    if (arrow <= 0) {
        arrow = 0;
        cout << "l'arc n'a plus de fleche" << endl;
    }
}