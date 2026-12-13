#pragma once

#include "Position.hpp"
#include "Plateau.hpp"
#include "Snake.hpp"

int choix_modif();

Position spawn_modif(Plateau const& plateau, Snake const& snake, Position const& food);

void effet_ralentisseur(int& delai);