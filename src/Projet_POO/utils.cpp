#include "utils.h"

int randomNumber(int upperBound) {
	return randomNumber(0, upperBound);
}

int randomNumber(int lowerBound, int upperBound) {
	srand((int)time(NULL));
	return rand() % (upperBound - lowerBound) + lowerBound;
}

int askNumber(int lowerBound, int upperBound)
{
    int selectedNumber = lowerBound - 1;
    while (selectedNumber < lowerBound || selectedNumber > upperBound) {
        string tmp;
        cin >> tmp;
        try {
            selectedNumber = stoi(tmp);
        }
        catch (invalid_argument) {};
        if (selectedNumber < lowerBound || selectedNumber > upperBound) {
            cout << "Veuillez rentrer un nombre valide : ";
        }
    }

    return selectedNumber;
}
