#include <iostream>
#include <string>
#include <vector>
#include <random>


//Structure position 
struct Position {
    int x;
    int y;

    //Pour comparer les positions entre elles
    bool operator==(const Position& other) const {
        return x == other.x && y == other.y;
    }
};


//Structure du plateau (pas fait)
struct Plateau {
    int width;
    int height;

    //x augmente vers la droite, y augmente vers le bas
    bool est_un_mur(Position pos) const {
        return pos.x == 0 || pos.x == width - 1 ||
               pos.y == 0 || pos.y == height - 1 ||
               pos.x < 0 || pos.x >= width ||
               pos.y < 0 || pos.y >= height;
    }
};


//Structure serpent : 

//Enumération des directions
enum class Direction {
    Up,
    Down,
    Left,
    Right,
};

//Structure du serpent
struct Snake {
    std::vector<Position> body{};

    //On initialise ces variables
    Direction direction {Direction::Up};
    int score{0};
};

//Serpent initial
Snake init_snake(){
    std::vector<Position> body_init{ {5, 5}, {5, 6} };
    Direction dir_init {Direction::Up};
    Snake snake_init {body_init, dir_init, 0};

    return snake_init;
}

//Calcul nouvelle position de la tête
Position nv_pos_tete(Position pos_tete, Direction dir){
    if (dir == Direction::Up){
        pos_tete.y -=1;
    }

    else if (dir == Direction::Down){
        pos_tete.y +=1;
    }

    else if (dir == Direction::Left){
        pos_tete.x -=1;
    }

    else if (dir == Direction::Right){
        pos_tete.x +=1;
    }

    return pos_tete;
}

//Déplacer le reste du corps du serpent
std::vector<Position> deplacement_corps(std::vector<Position> pos_snake, Position ancienne_pos_tete){

    if (pos_snake.size() < 2){
        return pos_snake;
    }

    //Chaque partie du corps prend la position de la précédente
    for (int i{pos_snake.size() - 1}; i >= 2 ; i--){
        pos_snake[i]=pos_snake[i - 1];
    }
    pos_snake[1]=ancienne_pos_tete;

    return pos_snake;
}


//Vérifier si le serpent se heurte à lui-même
bool verif_auto_collision(Snake const& snake) {

    Position tete = snake.body[0];

    for (int i{1}; i < snake.body.size(); i++) {

        if (tete == snake.body[i]) {
            return true;
        }
    }

    return false;
}


//Changer la direction du serpent
void changer_dir(Snake& snake, Direction nv_dir) {
    snake.direction = nv_dir;
}



//Affichage du plateau de jeu + Déplacement en temps réel

// _ et | représentent les murs
// O représente la tête du serpent
// o représente le corps du serpent
// * représente la nourriture

void draw (Plateau const& plateau, Snake const& snake, Position const& food)
{
    //Plateau vide
    std::vector<std::vector<char>> grille( plateau.height, std::vector<char>(plateau.width, ' ') );

    //Murs verticaux
    for (int j{0}; j < plateau.height; j++)
    {
        grille[j][0] = '|';
        grille[j][plateau.width - 1] = '|';
    }

    //Murs horizontaux 
    for (int i{0}; i < plateau.width; i++)
    {
        grille[0][i] = '_';
        grille[plateau.height - 1][i] = '_';
    }


    //Serpent : 
    //La tête
    grille [snake.body[0].y][snake.body[0].x] = 'O' ;
   
    //Le corps
    for (int k{1}; k < snake.body.size(); k++)
    {
        grille [snake.body[k].y][snake.body[k].x] = 'o' ;
    }


    //Nourriture :
    grille [food.y][food.x] = '*' ;


    // Affichage de la grille
    for (int j{0}; j < plateau.height; j++)
    {
        for (int i{0}; i < plateau.width; i++)
        {
            std::cout << grille[j][i];
        }

        std::cout << '\n';
    }
    
}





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



//Génération de nourriture
Position spawn_food (Plateau const& plateau, Snake const& snake)
{
    //Ne peut pas être sur un mur (le dernier élément est exclu)
    int const x_food = random_int(1, plateau.width - 1);
    int const y_food = random_int(1, plateau.height - 1);

    Position pos_food {x_food, y_food};
    
    //Pas sur le serpent
    while (est_sur_serpent(pos_food, snake) == true)
    {
        int const x_food = random_int(1, plateau.width - 2);
        int const y_food = random_int(1, plateau.height - 2);

        pos_food = Position{x_food, y_food};
    } ;

    return pos_food;
}


//Détection des collisions

//Calcul de la prochaine position de la tête du serpent
Position prochaine_tete(Snake const& snake) 
{
    return nv_pos_tete(snake.body[0], snake.direction);
}

//Vérification de la collision avec un mur 
bool collision_mur(Plateau const& plateau, Position pos) 
{
    return plateau.est_un_mur(pos);
}

//Vérifier la collision avec le corps du serpent
bool collision_serpent(Snake const& snake, Position pos) {
    for (int i{1}; i < snake.body.size(); i++) {
        if (snake.body[i] == pos) {
            return true;
        }
    }
    return false;
}


// Fin de partie

//Vérifier si le serpent mange la nourriture
bool mange_food(Position prochaine_tete, Position food) {
    return prochaine_tete == food;
}

//Faire grandir le serpent
void grandir_serpent(Snake& snake)
{
    Position nouvelle_tete = nv_pos_tete(snake.body[0], snake.direction);

    snake.body.insert(snake.body.begin(), nouvelle_tete);
    snake.score++;
}




//Menu de démarrage
Plateau menu_dem ()
{
    std::cout << "Bienvenue dans le jeu du Snake" << "\n"
    << "Choisissez la taille du plateau :" <<"\n"
    << "1. Petit (15x15)" <<"\n"
    << "2. Moyen (20x20)" <<"\n"
    << "3. Grand (30x20)" <<"\n";

    std::string choix;

    std::cin >> choix;

    while (choix != "1" && choix != "2" && choix != "3" ) 
    {
        std::cout << "Bienvenue dans le jeu du Snake" << "\n"
        << "Choisissez la taille du plateau :" <<"\n"
        << "1. Petit (15x15)" <<"\n"
        << "2. Moyen (20x20)" <<"\n"
        << "3. Grand (30x20)" <<"\n"
        << "Tapez 1, 2 ou 3";

        std::cin >> choix;
    }

    if (choix == "1")
    {
        return Plateau{15, 15};
    }

    else if (choix == "2")
    {
        return Plateau{20, 20};
    }

    else
    {
        return Plateau{30, 20};
    }
}


