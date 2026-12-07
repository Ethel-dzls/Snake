#include <vector>
#include <cstdlib> //Pour utliser std::rand()

#include "Food.hpp"


//Pour que la nourriture ne soit pas sur une case occupée par le serpent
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


//Amélioration :
//Vérification de l'accessibilité au moment de placer la nourriture
//On utilise un parcours en largeur :
//On vérifie qu'il existe un chemin entre la tête du serpent et la nouvelle position de la nourriture
// On explore les cases voisines et on mémorise les cases déjà visitées pour ne pas tourner en rond
bool nourriture_accessible(Position const& depart, Position const& arrivee, Plateau const& plateau, Snake const& snake)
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


//Génération de la nourriture (prend en compte l'amélioration : murs intérieurs)
Position spawn_food(Plateau const& plateau, Snake const& snake)
{
    Position pos_food;

    do
    {
        pos_food.x = 1 + std::rand() % (plateau.width - 2);
        pos_food.y = 1 + std::rand() % (plateau.height - 2);

    } while (est_sur_serpent(pos_food, snake) ||
             plateau.est_un_mur(pos_food) ||
             nourriture_accessible(snake.body[0], pos_food, plateau, snake) == false);

    return pos_food;
}


//Tester si le serpent mange la nourriture
bool eat_food(Position prochaine_tete, Position food)
{
    return prochaine_tete == food;
}



