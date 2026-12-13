//Comportement de l'ennemi : 
/*
1. L'ennemi apparaît après 15 secondes.
2. Il apparaît sur une case libre, sans être sur le serpent, la nourriture ou un mur.
3. Il se déplace aléatoirement dans une des quatre directions.
4. Il ne peut pas traverser les murs intérieurs ni les bordures.
5. Si sa position correspond à celle du serpent, la partie est terminée.
6. Il reste sur le plateau jusqu'à la fin de la partie.
*/



#include <cstdlib> //Pour utliser std::rand()
#include <vector>


#include "Enemy.hpp"
#include "Position.hpp"
#include "Plateau.hpp"
#include "Snake.hpp"
#include "Outils.hpp"


//Choisir la position initiale de l'ennemi
Position spawn_enemy(Plateau const& plateau, Snake const& snake,
                     Position const& food, Position const& modif,
                     bool modif_present)
{
    std::vector<Position> positions_interdites;

    positions_interdites.push_back(food);

    if (modif_present == true)
    {
        positions_interdites.push_back(modif);
    }

    return spawn_position(plateau, snake, positions_interdites);
}


//Déplacer l'ennemi aléatoirement
// 0 : haut, 1 : bas, 2 : gauche, 3 : droite
Position deplacement_enemy(Plateau const& plateau, Position const& pos_enemy)
{
    Position nv_pos_enemy;

    do 
    {
        nv_pos_enemy = pos_enemy;

        //On génère une direction aléatoire
        int dep = std::rand() % (4);

        //on décale vers le haut
        if (dep == 0)
        {
            nv_pos_enemy.y -=1;
        }

        //on décale vers le bas
        else if (dep == 1)
        {
            nv_pos_enemy.y +=1;
        }

        //on décale vers la gauche
        else if (dep == 2)
        {
            nv_pos_enemy.x -=1;
        }

        //on décale vers la droite
        else
        {
            nv_pos_enemy.x +=1;
        }
    }
    while (plateau.est_un_mur(nv_pos_enemy) == true);

    return nv_pos_enemy;
}