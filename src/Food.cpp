#include <vector>
#include <cstdlib> //Pour utliser std::rand()

#include "Food.hpp"
#include "Outils.hpp"


//Génération de la nourriture (prend en compte l'amélioration : murs intérieurs)
Position spawn_food(Plateau const& plateau, Snake const& snake)
{
    return spawn_position(plateau, snake, {});
}