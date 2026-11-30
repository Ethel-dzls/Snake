#include <cstdlib>

#include "Food.hpp"

//Pour que le nourriture ne soit pas sur une case occupée par le serpent
bool est_sur_serpent(Position pos, Snake const& snake)
{
    for (int k{0}; k < snake.body.size(); k++)
    {
        if (snake.body[k] == pos)
        {
            return true;
        }
    }

    return false;
}

//Génération de la nourriture
Position spawn_food(Plateau const& plateau, Snake const& snake)
{
    Position pos_food;

    do {
        //Pour ne pas mettre la nourriture sur un mur
        pos_food.x = 1 + std::rand() % (plateau.width - 2);
        pos_food.y = 1 + std::rand() % (plateau.height - 2);

    } 
    //Pour ne pas mettre la nourriture sur le serpent
    while (est_sur_serpent(pos_food, snake));

    return pos_food;
}

//Tester si le serpent mange la nourriture
bool eat_food(Position prochaine_tete, Position food)
{
    return prochaine_tete == food;
}