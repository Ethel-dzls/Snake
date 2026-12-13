#pragma once

#include "Position.hpp"
#include "Snake.hpp"
#include "Plateau.hpp"

Position spawn_enemy(Plateau const& plateau, Snake const& snake, Position const& food, Position const& modif, bool modif_present);

Position deplacement_enemy(Plateau const& plateau, Position const& pos_enemy);