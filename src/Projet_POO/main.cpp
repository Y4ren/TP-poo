#include "utils.h"
#include "jdcParser.hpp"
#include "CGame.hpp"

int main(int argc, char** argv)
{

	CGame* game = new CGame(parseCharacter("./characters.jdc"), parseWeapon("./weapons.jdc"));

	cout << "Bienvenue sur le jeu de combat !" << endl;
	cout << "Mode : " << endl;
	cout << "1 - Cree les equipes de zero" << endl;
	cout << "2 - Prendre une equipe deja faite" << endl;
	cout << "Selectionnez le mode de creation d'equipe : ";
	int selectedMode = askNumber(1, 2);
	
	switch (selectedMode)
	{
	case 1:
		int numberOfCharacter;
	
		cout << endl << "veuillez rentrer le nombre de personnage par equipe (entre 1 et 6) : ";
		numberOfCharacter = askNumber(1, 6);
		game->team1 = game->createTeam(numberOfCharacter);
		game->team2 = game->createTeam(numberOfCharacter);
		break;
	case 2:
		game->presetTeam();
		break;
	default:
		break;
	}

	game->battle();

	delete game;

	return EXIT_SUCCESS; 
}

