#pragma once

#include "Plateau.hpp"
#include "Snake.hpp"

bool est_sur_serpent(Position pos, Snake const& snake);

Position spawn_food(Plateau const& plateau, Snake const& snake);

bool eat_food(Position prochaine_tete, Position food);