#include <vector>

#include "Snake.hpp"
#include "Plateau.hpp"


//Serpent initial
Snake init_snake(Plateau const& plateau)
{
    std::vector<Position> body_init{ {plateau.width / 2, plateau.height - 3}, {plateau.width / 2, plateau.height - 2} };
    Direction dir_init {Direction::Up};
    Snake snake_init {body_init, dir_init, 0};

    return snake_init;
}


//Calcul de la nouvelle position de la tête
Position nv_pos_tete(Position pos_tete, Direction dir)
{
    if (dir == Direction::Up)
    {
        pos_tete.y -=1;
    }

    else if (dir == Direction::Down)
    {
        pos_tete.y +=1;
    }

    else if (dir == Direction::Left)
    {
        pos_tete.x -=1;
    }

    else if (dir == Direction::Right)
    {
        pos_tete.x +=1;
    }

    return pos_tete;
}


//Déplacer le reste du corps du serpent
std::vector<Position> deplacement_corps(std::vector<Position> pos_snake, Position ancienne_pos_tete)
{
    if (pos_snake.size() < 2)
    {
        return pos_snake;
    }

    //Chaque partie du corps prend la position de la précédente
    for (int i{static_cast<int>(pos_snake.size()) - 1}; i >= 2; i--)
    {
        pos_snake[i]=pos_snake[i - 1];
    }
    pos_snake[1]=ancienne_pos_tete;

    return pos_snake;
}


//Vérifier si le serpent se heurte à lui-même
bool verif_auto_collision(Snake const& snake) 
{
    Position tete = snake.body[0];

    for (int i{1}; i < snake.body.size(); i++) 
    {
        if (tete == snake.body[i]) 
        {
            return true;
        }
    }
    return false;
}


//Changer la direction du serpent
void changer_dir(Snake& snake, Direction nv_dir) 
{
    snake.direction = nv_dir;
}


//Calcul de la prochaine position de la tête du serpent
Position prochaine_tete(Snake const& snake) 
{
    return nv_pos_tete(snake.body[0], snake.direction);
}

//Vérifier la collision avec le corps du serpent
bool collision_serpent(Snake const& snake, Position pos) 
{
    //- 1 car la tête peut aller sur la case de l'ancienne position de la queue
    for (int i{1}; i < static_cast<int>(snake.body.size()) - 1; i++) 
    {
        if (snake.body[i] == pos) 
        {
            return true;
        }
    }
    return false;
}


//Faire grandir le serpent
void grandir_serpent(Snake& snake)
{
    Position nouvelle_tete = nv_pos_tete(snake.body[0], snake.direction);

    snake.body.insert(snake.body.begin(), nouvelle_tete);
    snake.score++;
}


//Murs extérieurs traversables
void teleportation (Position& nv_pos_tete, Plateau const& plateau)
{
    //Traverse le mur de gauche
    if (nv_pos_tete.x == 0)
    {
        nv_pos_tete.x = plateau.width - 2;
    }

    //Traverse le mur de droite
    if (nv_pos_tete.x == plateau.width - 1)
    {
        nv_pos_tete.x = 1;
    }

    //Traverse le mur du haut
    if (nv_pos_tete.y == 0)
    {
        nv_pos_tete.y = plateau.height - 2;
    }

    //Traverse le mur du bas
    if (nv_pos_tete.y == plateau.height - 1)
    {
        nv_pos_tete.y = 1;
    }
}