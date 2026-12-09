/*Comportement de l'ennemi : 
1. L'ennemi apparaît après 15 secondes
2. Il apparaît sur une case libre, sans être sur le serpent, la nourriture ou un mur
3. Il se déplace aléatoirement dans une des quatre directions
4. Il ne peut pas traverser les murs intérieurs ni les bordures
5. Si sa position correspond à celle du serpent, la partie est terminée
6. Il reste sur le plateau jusqu'à la fin de la partie */



#include <cstdlib> //Pour utliser std::rand()
#include <vector>


#include "Enemy.hpp"
#include "Position.hpp"
#include "Plateau.hpp"
#include "Snake.hpp"

//Pour l'instant je fais avec de nouvelles fonctions mais qui font la même chose que d'autres mais j'optimisera ça plus tard



//Pour que l'ennemi ne soit pas sur une case occupée par le serpent
bool sur_serpent(Position pos_init_enemy, Snake const& snake)
{
    for (int k{0}; k < snake.body.size(); k++)
    {
        if (snake.body[k] == pos_init_enemy)
        {
            return true;
        }
    }

    return false;
}


bool ennemi_accessible(Position const& depart, Position const& arrivee, Plateau const& plateau, Snake const& snake)
{
    //Contient les cases qui doivent être encore explorées
    std::vector<Position> a_verifier;
    //Contient les cases déjàs explorées
    std::vector<Position> visites;

    a_verifier.push_back(depart);
    visites.push_back(depart);

    for (int i = 0; i < a_verifier.size(); i++)
    {
        Position pos = a_verifier[i];

        if (pos == arrivee)
        {
            return true;
        }

        // Les quatre cases voisines
        Position voisins[4] = {
            {pos.x, pos.y - 1},
            {pos.x, pos.y + 1},
            {pos.x - 1, pos.y},
            {pos.x + 1, pos.y}
        };

        for (int j = 0; j < 4; j++)
        {
            Position voisin = voisins[j];

            bool deja_visite = false;
            bool sur_serpent = false;

            // Verifier si la case a deja ete visitee
            for (Position visite : visites)
            {
                if (voisin == visite)
                {
                    deja_visite = true;
                }
            }

            // Verifier si la case est occupee par le corps du serpent
            for (int k = 1; k < snake.body.size(); k++)
            {
                if (voisin == snake.body[k])
                {
                    sur_serpent = true;
                }
            }

            if (deja_visite == false && sur_serpent == false &&
                plateau.est_un_mur(voisin) == false)
            {
                a_verifier.push_back(voisin);
                visites.push_back(voisin);
            }
        }
    }
    return false;
}


//Choisir la position initiale de l'ennemi
Position spawn_enemy(Plateau const& plateau, Snake const& snake, Position const& food, Position const& modif, bool modif_present)
{
    Position pos_init_enemy;

    do
    {
        pos_init_enemy.x = 1 + std::rand() % (plateau.width - 2);
        pos_init_enemy.y = 1 + std::rand() % (plateau.height - 2);

    } while (sur_serpent(pos_init_enemy, snake) == true ||
             plateau.est_un_mur(pos_init_enemy) == true ||
             ennemi_accessible(snake.body[0], pos_init_enemy, plateau, snake) == false ||
             pos_init_enemy == food ||
             (modif_present == true && pos_init_enemy == modif));

    return pos_init_enemy;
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


//Vérifier si l'ennemi touche le serpent
bool collision_enemy(Position const& pos_enemy, Snake const& snake)
{
    for (int k{0}; k < snake.body.size(); k++)
    {
        if (snake.body[k] == pos_enemy)
        {
            return true;
        }
    }

    return false;
}	