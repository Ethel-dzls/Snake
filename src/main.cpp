#include <chrono> //pour gérer les durées, vitesse du jeu
#include <iostream> 
#include <vector>
#include <thread> //pour mettre le programme en pause (sleep_for)
#include <optional> //si une touche a été préssée ou non
#include <cstdlib> //pour utiliser std::srand
#include <ctime> //pour utiliser std::time

#include <terminal_ctrl.hpp> //pour gérer le terminal et récupérer les touches du clavier

#include "Snake.hpp"
#include "Plateau.hpp"
#include "Food.hpp"
#include "Menu.hpp"
#include "Modificateurs.hpp"
#include "Scores.hpp"
#include "Enemy.hpp"
#include "Outils.hpp"


int main() {
    //On initialise le générateur aléatoire
    std::srand(std::time(nullptr));

    //On présente le jeu à l'utilisateur
    std::cout << "Bienvenue dans Snake !" << "\n"
    << "Le but du jeu est de faire grandir votre serpent (O pour la tete et o pour le corps) en mangeant la nourriture (*)."<< "\n"
    << "Attention aux murs interieurs (#) et a l'ennemi (X) : les toucher entraine la fin de la partie !" << "\n"
    << "Des bonus peuvent egalement apparaitre :" << "\n"
    << "- G : empeche le serpent de grandir lorsqu'il mange." << "\n"
    << "- F : permet de traverser les murs interieurs et le corps du serpent." << "\n"
    << "- R : ralentit la vitesse du serpent." << "\n" << "\n"
    << "Commandes :" << "\n"
    << "- Appuyez sur Echap pour quitter." << "\n"
    << "- Appuyez sur Espace pour mettre le jeu en pause." << "\n" << "\n";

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
    std::cout << "Voulez-vous des murs interieurs ?" << "\n"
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
    int niveau = 0;

    //Plateau avec murs intérieurs :
    if (obstacles == 1)
    {
        //Choix du niveau de difficulté
        std::cout << "Quel niveau de difficulte voulez-vous ?" << "\n"
        << "1. Facile" << "\n"
        << "2. Moyen" << "\n"
        << "3. Difficile" << "\n";    
            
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


    //Vitesse réglable
    std::cout << "Quel delai voulez-vous (minimum 50 et maximum 1000)" << "\n"
    << "(150ms correspond a une vitesse classique)" << "\n"
    << "(Attention plus la valeur est petite, plus le serpent est rapide)" << "\n";
    
    int vitesse;
    std::cin >> vitesse;
    
    while (std::cin.fail() || (vitesse < 50 || vitesse > 1000))
    {
        //Pour que le programme ne plante pas si l'utilisateur rentre un truc imprévu
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        
        std::cout << "Rentrez un entier entre 50 et 1000 : " << "\n";
        std::cin >> vitesse;   
    }


    // Choix des contrôles
    std::cout << "Choisissez vos controles :" << "\n"
            << "1. Fleches directionnelles" << "\n"
            << "2. ZQSD" << "\n";

    int choix_controles;
    std::cin >> choix_controles;

    while (std::cin.fail() || (choix_controles != 1 && choix_controles != 2))
    {
        std::cin.clear();
        std::cin.ignore(1000, '\n');

        std::cout << "Tapez 1 pour les fleches ou 2 pour ZQSD" << "\n";
        std::cin >> choix_controles;
    }

    
    //On initialise le serpent
    Snake snake = init_snake(plateau);

    //On initialise la nourriture
    Position food = spawn_food(plateau, snake);
    //Si aucune position n'est possible
    if (food.x == -1 && food.y == -1)
    {
        std::cout << "Aucune position disponible pour la nourriture." << "\n";
        return 0;
    }

    //On initalise l'ennemi
    Position enemy{0, 0};
    bool enemy_present = false;
    std::chrono::steady_clock::time_point apparition_enemy = std::chrono::steady_clock::now() + std::chrono::seconds(15);

    //On initialise les modificateurs
    int type_modif = -1;
    Position modif{0, 0};
    bool modif_present = false;

    int modif_actif = -1;
    std::chrono::steady_clock::time_point fin_modif;

    // On efface l'écran avant de commencer la partie
    terminal_ctrl::clear_screen();
    terminal_ctrl::set_cursor_position(1, 1);

    //On dessine le plateau initial
    std::vector<std::vector<char>> ancienne_grille = draw_init(plateau, snake, food, niveau);

    // Premier délai avant apparition
    std::chrono::steady_clock::time_point prochain_spawn_modif = std::chrono::steady_clock::now() + std::chrono::seconds(10 + std::rand() % 11);


    // Active le mode "raw" du terminal sous Linux et MacOS pour lire les touches sans appuyer sur Entrée. Sous Windows, ne fait rien car _getch() lit déjà les touches directement
    // Ce mode raw est automatiquement désactivé à la fin du programme
    terminal_ctrl::RawModeGuard raw_mode {};
    terminal_ctrl::save_default_attributes();

    // Cache le curseur pour éviter les clignotements pendant le redessin.
    terminal_ctrl::set_cursor_visibility(false);


    //Pour savoir si la partie est en pause ou non
    bool pause = false;
    //On stocke le temps du début de la pause
    std::chrono::steady_clock::time_point debut_pause;


    //Temps entre chaque frame
    int delai = vitesse;

    //Etat du jeu
    bool running {true};

    while (running == true) 
    {
        //Si le jeu est en pause
        if (pause == true)
        {
            terminal_ctrl::set_cursor_position(1, plateau.height + 2);
            std::cout << "PAUSE - Appuyez sur ESPACE pour reprendre\n";
        }

        // Vide toutes les touches en attente sans bloquer la boucle de jeu
        while (std::optional<terminal_ctrl::KeyCode> const key 
            { terminal_ctrl::get_key_non_blocking() }) 
        {
            //Quitter le jeu
            if (*key == terminal_ctrl::KeyCode::KEY_ESCAPE) 
            {
                running = false;
            }

            //Mettre en pause et stopper le temps du jeu
            if (*key == terminal_ctrl::KeyCode::KEY_SPACE)
            {
                if (pause == false)
                {
                    pause = true;
                    debut_pause = std::chrono::steady_clock::now();
                }
                else
                {
                    pause = false;

                    if (modif_actif != -1)
                    {
                        //On décale le temps de jeu sans compter la pause
                        fin_modif += std::chrono::steady_clock::now() - debut_pause;
                    }

                    // On décale aussi la prochaine apparition du modificateur
                    prochain_spawn_modif += std::chrono::steady_clock::now() - debut_pause;

                    // On décale aussi l'apparition de l'ennemi
                    if (enemy_present == false)
                    {
                        apparition_enemy += std::chrono::steady_clock::now() - debut_pause;
                    }
                }
            }

            //Si le jeu n'est pas en pause
            if (pause == false) 
            {
                //Si le joueur a choisi les flèches directionnelles
                if (choix_controles == 1)
                {
                    //Déplacer vers le haut sans demi-tour
                    if (*key == terminal_ctrl::KeyCode::KEY_UP && snake.direction != Direction::Down) 
                    {
                        changer_dir(snake, Direction::Up);
                    }

                    //Déplacer vers le bas sans demi-tour
                    if (*key == terminal_ctrl::KeyCode::KEY_DOWN && snake.direction != Direction::Up) 
                    {
                        changer_dir(snake, Direction::Down);
                    }

                    //Déplacer vers la gauche sans demi-tour
                    if (*key == terminal_ctrl::KeyCode::KEY_LEFT && snake.direction != Direction::Right) 
                    {
                        changer_dir(snake, Direction::Left);
                    }

                    //Déplacer vers la droite sans demi-tour
                    if (*key == terminal_ctrl::KeyCode::KEY_RIGHT && snake.direction != Direction::Left) 
                    {
                        changer_dir(snake, Direction::Right);
                    }
                }

                //Si le joueur a choisi ZQSD
                else
                {
                    //Déplacer vers le haut sans demi-tour
                    if ( (*key == terminal_ctrl::KeyCode::KEY_Z || *key == terminal_ctrl::KeyCode::KEY_z) && snake.direction != Direction::Down) 
                    {
                        changer_dir(snake, Direction::Up);
                    }

                    //Déplacer vers le bas sans demi-tour
                    if ( (*key == terminal_ctrl::KeyCode::KEY_S || *key == terminal_ctrl::KeyCode::KEY_s) && snake.direction != Direction::Up) 
                    {
                        changer_dir(snake, Direction::Down);
                    }

                    //Déplacer vers la gauche sans demi-tour
                    if ( (*key == terminal_ctrl::KeyCode::KEY_Q || *key == terminal_ctrl::KeyCode::KEY_q) && snake.direction != Direction::Right) 
                    {
                        changer_dir(snake, Direction::Left);
                    }

                    //Déplacer vers la droite sans demi-tour
                    if ( (*key == terminal_ctrl::KeyCode::KEY_D || *key == terminal_ctrl::KeyCode::KEY_d) && snake.direction != Direction::Left) 
                    {
                        changer_dir(snake, Direction::Right);
                    }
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
            // Apparition d'un nouveau modificateur
            if (modif_present == false && modif_actif == -1 &&
                std::chrono::steady_clock::now() >= prochain_spawn_modif)
            {
                type_modif = choix_modif();
                modif = spawn_modif(plateau, snake, food);

                if (modif.x != -1 || modif.y != -1)
                {
                    modif_present = true;
                }

                // Prévoir la prochaine tentative
                prochain_spawn_modif = std::chrono::steady_clock::now()
                    + std::chrono::seconds(10 + std::rand() % 11);
            }


            // Apparition de l'ennemi après 15 secondes
            if (enemy_present == false &&
                std::chrono::steady_clock::now() >= apparition_enemy)
            {
                enemy = spawn_enemy(plateau, snake, food, modif, modif_present);
                
                if (enemy.x != -1 || enemy.y != -1)
                {
                    enemy_present = true;
                }
                //Si aucune position n'est disponible, l'ennemi ne sera pas ajouté à la partie
                else
                {
                    // Pour pas le faire à chaque frame
                    apparition_enemy = std::chrono::steady_clock::time_point::max();
                }
            }


            //Déplacer le serpent et gérer les collisions

            //Calcul de la prochaine position de la tête
            Position nv_tete = prochaine_tete(snake);
            teleportation(nv_tete, plateau);

            // Vérification de la collision avec l'ennemi
            if (enemy_present == true && nv_tete == enemy)
            {
                running = false;
            }

            //Si le serpent a mangé le modificateur
            if (modif_present == true && mange_position(nv_tete, modif) == true)
            {
                modif_actif = type_modif;
                fin_modif = std::chrono::steady_clock::now() + std::chrono::seconds(20);
                modif_present = false;
                
                if (type_modif == 2)
                {
                    effet_ralentisseur(delai);
                }

                prochain_spawn_modif = std::chrono::steady_clock::now() + std::chrono::seconds(10 + std::rand() % 11);
            }

            //Pour que l'effet dure 20 secondes
            if (modif_actif != -1 && std::chrono::steady_clock::now() >= fin_modif)
            {
                if (modif_actif == 2)
                {
                    delai = vitesse;
                }
                modif_actif = -1;
            }

            //Vérification des collisions avec l'effet fantôme
            if (modif_actif != 1)
            {
                // Le fantôme traverse les murs intérieurs et son corps
                if (collision_mur(plateau, nv_tete) == true || collision_serpent(snake, nv_tete) == true)
                {
                    running = false;
                }
            }

            //S'il y a pas collision
            if (running != false) 
            {
                //Gestion de la nourriture et déplacement s'il mange
                if (mange_position(nv_tete, food) == true)
                {
                    if (snake.body[snake.body.size() - 1] == nv_tete && modif_actif != 0)
                    {
                        running = false;
                    }

                    else 
                    {
                        // Si le serpent possède l'effet Gèle
                        if (modif_actif == 0)
                        {
                            snake.score++;

                            Position ancienne_pos_tete = snake.body[0];
                            snake.body = deplacement_corps(snake.body, ancienne_pos_tete);
                            snake.body[0] = nv_tete;
                        }

                        // Sinon, il grandit normalement
                        else
                        {
                            grandir_serpent(snake);
                        }

                        // On génère une nouvelle nourriture
                        food = spawn_food(plateau, snake);
                        //Si aucun emplacement disponible
                        if (food.x == -1 && food.y == -1)
                        {
                            running = false;
                        }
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

            // Déplacement de l'ennemi
            if (enemy_present == true && running == true)
            {
                enemy = deplacement_enemy(plateau, enemy);

                // Vérification de la collision avec le serpent
                if (est_sur_serpent(enemy, snake) == true)
                {
                    running = false;
                }
            }

            //Pour qu'il n'y ait pas d'erreur si jamais il y a un élément qu'on n'a pas pu placer (dont de coordonnées (-1, -1))
            if (running == true)
            {
               //On modifie ce qui a changé uniquement
                draw(ancienne_grille, plateau, snake, food, modif, type_modif, modif_present, enemy, enemy_present, niveau);
            }
            
        }
        

        // Simule une frame avec une pause: ajustez la durée pour changer la vitesse du jeu
        std::this_thread::sleep_for(std::chrono::milliseconds(delai));
    }

    terminal_ctrl::restore_default_attributes();
    // Restaure le curseur et efface l'écran avant de quitter
    terminal_ctrl::set_cursor_visibility(true);
    terminal_ctrl::clear_screen();

    std::cout << "Game Over !\n";
    //Affiche le score 
    std::cout << "Score : " << snake.score << '\n';

    //Gestion des scores
    std::vector<int> scores = lire_scores();
    sauvegarder_score(snake.score, scores);
    trier_scores(scores);
    afficher_scores(snake.score, scores);
}