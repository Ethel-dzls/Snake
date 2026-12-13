#include <cstdlib> //pour utiliser std::srand
#include <vector>

#include "Modificateurs.hpp"
#include "Outils.hpp"


//Choix du modificateur : 
//0 = gèle, 1 = fantôme et 2 = ralentisseur
int choix_modif ()
{
    return std::rand() % 3;
}


//Génération du modificateur (prend en compte l'amélioration : murs intérieurs)
Position spawn_modif(Plateau const& plateau, Snake const& snake,
                     Position const& food)
{
    return spawn_position(plateau, snake, {food});
}


//Effet ralentisseur : il va moins vite de 100ms
void effet_ralentisseur(int& delai)
{
    delai += 100;
}