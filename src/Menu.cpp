#include <iostream>
#include <string>

#include "Menu.hpp"

//Menu de démarrage
Plateau menu_dem ()
{
    std::cout << "Bienvenue dans le jeu du Snake" << "\n"
    << "Choisissez la taille du plateau :" <<"\n"
    << "1. Petit (15x15)" <<"\n"
    << "2. Moyen (20x20)" <<"\n"
    << "3. Grand (30x20)" <<"\n";

    std::string choix;

    std::cin >> choix;

    while (choix != "1" && choix != "2" && choix != "3" ) 
    {
        std::cout << "Tapez 1, 2 ou 3";

        std::cin >> choix;
    }

    if (choix == "1")
    {
        return Plateau{15, 15};
    }

    else if (choix == "2")
    {
        return Plateau{20, 20};
    }

    else
    {
        return Plateau{30, 20};
    }
}