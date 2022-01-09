#include "CMelee.hpp"

CMelee::CMelee(){
    durability = 0;
    initialD = 0;
}

int CMelee::isBroken(){
    return !durability;
}

void CMelee::repair(int value)
{
    durability += value;
    if (durability > initialD) durability = initialD;
}
