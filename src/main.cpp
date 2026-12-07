#include <chrono> //pour gérer les durées, vitesse du jeu
#include <iostream> 
#include <thread> //pour mettre le programme en pause (sleep_for)
#include <optional> //si une touche a été préssée ou non
#include <cstdlib> //pour utiliser std::srand
#include <ctime> //pour utiliser std::time

#include <terminal_ctrl.hpp> //pour gérer le terminal et récupérer les touches du clavier

#include "Snake.hpp"
#include "Plateau.hpp"
#include "Food.hpp"
#include "Menu.hpp"

int main() {
    //On initialise le générateur aléatoire
    std::srand(std::time(nullptr));

    //Initialisation des éléments du jeu

    //On initialise le plateau

    //Murs extérieurs
    //On demande si l'utilisateur veut des dimensions personnalisées
    std::cout << "Voulez-vous choisir vos propres dimensions ?" << "\n"
    << "1. Oui" << "\n"
    << "2. Non, choisir parmi celles proposees" << "\n";
    
    int choix_d;
    std::cin >> choix_d;
    
    while (std::cin.fail() || (choix_d !=1 && choix_d != 2))
    {
        //Pour que le programme ne plante pas si l'utilisateur rentre un truc imprévu
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        
        std::cout << "Tapez 1 pour oui et 2 pour non" << "\n";
        std::cin >> choix_d;   
    }


    //On demande si l'utilisateur veut des murs intérieurs
    std::cout << "Voulez-vous des murs intérieurs ?" << "\n"
    << "1. Oui" << "\n"
    << "2. Non" << "\n";
    
    int obstacles;
    std::cin >> obstacles;

    while (std::cin.fail() || (obstacles !=1 && obstacles != 2))
    {
        //Pour que le programme ne plante pas si l'utilisateur rentre un truc imprévu
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        
        std::cout << "Tapez 1 pour oui et 2 pour non" << "\n";
        std::cin >> obstacles;   
    }


    Plateau plateau;

    //Plateau avec murs intérieurs :
    if (obstacles == 1)
    {
        //Choix du niveau de difficulté
        std::cout << "Quel niveau de difficulté voulez-vous ?" << "\n"
        << "1. Facile" << "\n"
        << "2. Moyen" << "\n"
        << "3. Difficile" << "\n";    
            
        int niveau;
        std::cin >> niveau;
            
        while (std::cin.fail() || (niveau !=1 && niveau != 2 && niveau !=3))
        {
            //Pour que le programme ne plante pas si l'utilisateur rentre un truc imprévu
            std::cin.clear();
            std::cin.ignore(1000, '\n');
                
            std::cout << "Tapez 1, 2 ou 3 : " << "\n";
            std::cin >> niveau;   
        }
        
        //Dimensions personnalisées :
        if (choix_d == 1)
        {
            plateau = choix_dim();
            mur_interieurs_aleatoires(plateau, niveau);
        }

        //Dimensions du menu
        else 
        {
            plateau = menu_dem();
            mur_interieurs(plateau, niveau);
        }
    }

    
    //Plateau sans murs intérieurs : 
    else
    {
        //Dimensions personnalisées 
        if (choix_d == 1)
        {
            plateau = choix_dim();
        }

        //Dimensions du menu
        else 
        {
            plateau = menu_dem();
        }
    }

    
    //On initialise le serpent
    Snake snake = init_snake(plateau);

    //On initialise la nourriture
    Position food = spawn_food(plateau, snake);

    // Active le mode "raw" du terminal sous Linux et MacOS pour lire les touches sans appuyer sur Entrée. Sous Windows, ne fait rien car _getch() lit déjà les touches directement
    // Ce mode raw est automatiquement désactivé à la fin du programme
    terminal_ctrl::RawModeGuard raw_mode {};
    terminal_ctrl::save_default_attributes();

    // Cache le curseur pour éviter les clignotements pendant le redessin.
    terminal_ctrl::set_cursor_visibility(false);


    //Pour savoir si la partie est en pause ou non
    bool pause = false;

    //Etat du jeu
    bool running {true};

    while (running == true) 
    {
        // Efface l'écran et replace le curseur en haut à gauche
        terminal_ctrl::clear_screen();
        terminal_ctrl::set_cursor_position(1, 1);

        //Affiche le plateau
        draw(plateau, snake, food);
        //Affiche le score 
        std::cout << "Score : " << snake.score << '\n';
        std::cout << "Appuyez sur Echap pour quitter\n";


        //Si le jeu est en pause
        if (pause == true)
        {
            std::cout << "PAUSE - Appuyez sur ESPACE pour reprendre\n";
        }


        //Pour éviter un démi-tour en plusieurs étapes dans 1 seule frame
        Direction ancienne_direction = snake.direction;

        // Vide toutes les touches en attente sans bloquer la boucle de jeu
        while (std::optional<terminal_ctrl::KeyCode> const key 
            { terminal_ctrl::get_key_non_blocking() }) 
        {
            //Quitter le jeu
            if (*key == terminal_ctrl::KeyCode::KEY_ESCAPE) 
            {
                running = false;
            }

            //Mettre en pause 
            if (*key == terminal_ctrl::KeyCode::KEY_SPACE) 
            {
                pause = !pause;
            }

            //Si le jeu n'est pas en pause
            if (pause == false) 
            {
                //Déplacer vers le haut sans demi-tour
                if (*key == terminal_ctrl::KeyCode::KEY_UP && ancienne_direction != Direction::Down) 
                {
                    changer_dir(snake, Direction::Up);
                }

                //Déplacer vers le bas sans demi-tour
                if (*key == terminal_ctrl::KeyCode::KEY_DOWN && ancienne_direction != Direction::Up) 
                {
                    changer_dir(snake, Direction::Down);
                }

                //Déplacer vers la gauche sans demi-tour
                if (*key == terminal_ctrl::KeyCode::KEY_LEFT && ancienne_direction != Direction::Right) 
                {
                    changer_dir(snake, Direction::Left);
                }

                //Déplacer vers la droite sans demi-tour
                if (*key == terminal_ctrl::KeyCode::KEY_RIGHT && ancienne_direction != Direction::Left) 
                {
                    changer_dir(snake, Direction::Right);
                }
            }
        }

        if (running == false)
        {
            break;
        }

        //Si le jeu n'est pas en pause
        if (pause == false)
        {
            //Déplacer le serpent et gérer les collisions

            //Calcul de la prochaine position de la tête
            Position nv_tete = prochaine_tete(snake);

            //Vérification des collisions
            if (collision_mur(plateau, nv_tete) == true || collision_serpent(snake, nv_tete) == true)
            {
                running = false;
            }

            //S'il y a pas collision
            else {
                //Gestion de la nourriture et déplacement s'il mange
                if (eat_food(nv_tete, food) == true)
                {
                    //Vérification de la collision pour la queue (non vérifiée dans le cas où il grandit)
                    if (snake.body [snake.body.size() - 1] == nv_tete)
                    {
                        running = false;
                    }
                    
                    else 
                    {
                        grandir_serpent(snake); //fait aussi augmenter le score
                        food = spawn_food(plateau, snake);
                    }
                }

                //Déplacement du serpent s'il ne mange pas
                else 
                {
                    //Sauvegarde de l'ancienne position de la tête
                    Position ancienne_pos_tete = snake.body[0];
                    //Déplacement du corps
                    snake.body = deplacement_corps(snake.body, ancienne_pos_tete);
                    //On place la tête à sa nouvelle position
                    snake.body[0] = nv_tete;
                }
            }  
        }

        // Simule une frame avec une pause: ajustez la durée pour changer la vitesse du jeu
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }

    terminal_ctrl::restore_default_attributes();
    // Restaure le curseur et efface l'écran avant de quitter
    terminal_ctrl::set_cursor_visibility(true);
    terminal_ctrl::clear_screen();

    std::cout << "Game Over !\n";
}