#pragma once

#include <vector>
#include <string>
#include <iostream>
#include <fstream>


#include "CArcher.hpp"
#include "CRogue.hpp"
#include "CMage.hpp"
#include "CWarrior.hpp"

#include "CBow.hpp"
#include "CDagger.hpp"
#include "CStaff.hpp"
#include "CSword.hpp"


using namespace std;


vector<CCharacter*> parseCharacter(string fileName);
vector<CWeapon*> parseWeapon(string fileName);