#include <cstdlib> //pour utiliser std::srand
#include <vector>

#include "Modificateurs.hpp"

//On utilise la même fonction pour tester si c'est sur le serpent, c'est la position qui change
//On ne réécrira donc pas la fonction
//Pour que le modificateur ne soit pas sur une case occupée par le serpent
bool modif_est_sur_serpent(Position pos, Snake const& snake)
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
//Idem on utilisera celui de la nourriture (qu'on renommera est_accessible)
//Vérification de l'accessibilité au moment de placer le modificateur
//On utilise un parcours en largeur :
//On vérifie qu'il existe un chemin entre la tête du serpent et la nouvelle position du modificateur
// On explore les cases voisines et on mémorise les cases déjà visitées pour ne pas tourner en rond
bool est_accessible(Position const& depart, Position const& arrivee, Plateau const& plateau, Snake const& snake)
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


//Tester si le serpent mange le modificateur (idem food)
bool eat_modif(Position prochaine_tete, Position modif)
{
    return prochaine_tete == modif;
}


//Choix du modificateur : 
//0 = gèle, 1 = fantôme et 2 = ralentisseur
int choix_modif ()
{
    return std::rand() % 3;
}


//Génération du modificateur (prend en compte l'amélioration : murs intérieurs)
Position spawn_modif(Plateau const& plateau, Snake const& snake, Position const& pos_food)
{
    Position pos_modif;

    do
    {
        pos_modif.x = 1 + std::rand() % (plateau.width - 2);
        pos_modif.y = 1 + std::rand() % (plateau.height - 2);

    } while (modif_est_sur_serpent(pos_modif, snake) ||
             plateau.est_un_mur(pos_modif) ||
             est_accessible(snake.body[0], pos_modif, plateau, snake) == false ||
             pos_modif == pos_food);

    return pos_modif;
}


//Effet ralentisseur : il va moins vite de 100ms
void effet_ralentisseur(int& delai)
{
    delai += 100;
}