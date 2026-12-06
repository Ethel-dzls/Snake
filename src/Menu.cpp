#include <iostream>

#include "Menu.hpp"

//Menu de démarrage
Plateau menu_dem ()
{
    std::cout << "Bienvenue dans le jeu du Snake" << "\n"
    << "Choisissez la taille du plateau :" <<"\n"
    << "1. Petit (15x15)" <<"\n"
    << "2. Moyen (20x20)" <<"\n"
    << "3. Grand (20x30)" <<"\n";

    int choix;

    std::cin >> choix;

    while (std::cin.fail() || (choix != 1 && choix != 2 && choix != 3) ) 
    {
        //Pour que le programme ne plante pas si l'utilisateur rentre un truc imprévu
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        
        std::cout << "Tapez 1, 2 ou 3";
        std::cin >> choix;
    }

    if (choix == 1)
    {
        return Plateau{15, 15};
    }

    else if (choix == 2)
    {
        return Plateau{20, 20};
    }

    else
    {
        return Plateau{20, 30};
    }
}