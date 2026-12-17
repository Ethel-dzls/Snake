# Projet Snake en C++

## 1. Présentation du projet

Ce projet consiste à réaliser un jeu Snake en C++20, jouable directement dans un terminal. Le but du jeu est de contrôler un serpent qui se déplace sur un plateau, de récupérer de la nourriture pour augmenter son score et sa taille, tout en évitant les collisions avec les murs et avec son propre corps.

Au-delà du fonctionnement classique de Snake, j'ai ajouté plusieurs fonctionnalités supplémentaires afin de rendre mon jeu plus complet et de proposer différentes façons de jouer.

## 2. Installation et exécution

### Prérequis

Mon projet utilise :
- **C++20** pour compiler le programme.
- **CMake 3.26 ou une version supérieure** pour configurer et compiler le projet.
- Un compilateur compatible C++20. J'ai réalisé le développement et les tests sous Windows avec MinGW (GCC 16.2.0).
- La bibliothèque `terminal_ctrl` pour gérer le terminal et récupérer les touches du clavier sans bloquer la boucle de jeu.

CMake est configuré pour récupérer automatiquement la bibliothèque `terminal_ctrl` grâce à `FetchContent`. Il n'est donc pas nécessaire de la télécharger et de l'installer manuellement.

## 3. Organisation du code

J'ai séparé mon code en plusieurs fichiers `.hpp` et `.cpp` afin de distinguer les déclarations des fonctions de leur implémentation et de faciliter la compréhension et la maintenance de mon programme.

Mon projet est organisé de la manière suivante :

```text
Snake/
│
├── CMakeLists.txt
├── README.md
│
└── src/
    ├── main.cpp
    ├── Position.hpp
    ├── Plateau.hpp
    ├── Plateau.cpp
    ├── Snake.hpp
    ├── Snake.cpp
    ├── Food.hpp
    ├── Food.cpp
    ├── Menu.hpp
    ├── Menu.cpp
    ├── Modificateurs.hpp
    ├── Modificateurs.cpp
    ├── Scores.hpp
    ├── Scores.cpp
    ├── Scores.txt
    ├── Enemy.hpp
    ├── Enemy.cpp
    ├── Outils.hpp
    └── Outils.cpp
```

### 3.1. Position.hpp

Dans ce fichier, j'ai créé la structure `Position`, qui permet de représenter les coordonnées d'un élément sur le plateau grâce à deux entiers : `x` et `y`.

J'ai également défini un opérateur `==` afin de pouvoir comparer facilement deux positions. Cela simplifie notamment les vérifications de collision et les comparaisons entre la tête du serpent, la nourriture et les autres éléments du jeu.

### 3.2. Plateau.hpp et Plateau.cpp

Ces fichiers me permettent de gérer la création et l'affichage du plateau.

La structure `Plateau` contient :
- La largeur du plateau.
- Sa hauteur.
- Un vecteur contenant les positions des murs intérieurs.

J'ai créé la fonction `est_un_mur` pour vérifier si une position correspond à un mur, qu'il s'agisse d'un bord du plateau ou d'un mur intérieur.

J'ai également développé d'autres fonctions qui permettent notamment :
- De choisir les dimensions du plateau.
- De sélectionner des dimensions prédéfinies.
- De générer des murs intérieurs.
- D'initialiser et d'afficher le plateau au début de la partie.
- De mettre à jour l'affichage pendant la partie en ne redessinant que les cases dont le contenu a changé.
- De vérifier les collisions avec les murs.

J'ai proposé deux possibilités pour les murs intérieurs : des configurations prédéfinies ou une génération aléatoire en fonction de la difficulté.

### 3.3. Snake.hpp et Snake.cpp

Ces fichiers regroupent les éléments nécessaires au fonctionnement du serpent.

La structure `Snake` contient :
- Un vecteur de positions représentant son corps.
- Sa direction actuelle.
- Son score.

J'ai créé une énumération `Direction` pour représenter les quatre directions possibles : haut, bas, gauche et droite.

J'ai développé plusieurs fonctions qui permettent :
- D'initialiser le serpent au début de la partie.
- De calculer sa prochaine position.
- De déplacer son corps.
- De changer sa direction sans autoriser un demi-tour immédiat.
- De vérifier les collisions avec son propre corps.
- De faire grandir le serpent lorsqu'il mange.
- De gérer la téléportation d'un bord à l'autre du plateau.

J'ai représenté le corps avec un `std::vector<Position>`. La première position correspond à la tête et les suivantes représentent les différentes parties du corps jusqu'à la queue.

### 3.4. Food.hpp et Food.cpp

J'ai fait en sorte que la nourriture apparaisse sur une case libre et accessible du plateau. Elle ne doit pas être placée sur le serpent, sur un mur ou sur une case inaccessible.

J'ai réalisé la génération de sa position grâce à la fonction `spawn_position()` définie dans `Outils.cpp`.

Lorsque le serpent mange, il grandit et son score augmente. Je génère ensuite une nouvelle position pour la nourriture.

### 3.5. Menu.hpp et Menu.cpp

Ces fichiers me permettent de gérer les choix proposés au lancement du jeu.

J'ai notamment permis à l'utilisateur de choisir :
- D'utiliser des dimensions personnalisées ou des dimensions prédéfinies.
- De jouer avec ou sans murs intérieurs.
- De sélectionner un niveau de difficulté lorsque les murs intérieurs sont activés.

J'ai également vérifié les saisies afin d'éviter que des valeurs incorrectes soient utilisées dans mon programme.

### 3.6. Modificateurs.hpp et Modificateurs.cpp

Ces fichiers me permettent de gérer les bonus temporaires qui peuvent apparaître pendant une partie.

J'ai réalisé trois types de modificateurs (voir leur fonctionnalité dans 4.6).

J'ai programmé leur apparition à intervalles de temps variables. Leur type est choisi aléatoirement et leur effet dure 20 secondes.

J'utilise également la fonction `spawn_position()` pour générer leur position, en excluant notamment la case occupée par la nourriture.

### 3.7. Enemy.hpp et Enemy.cpp

Ces fichiers me permettent de gérer l'ennemi, qui constitue une difficulté supplémentaire.

J'ai programmé son apparition après un délai de 15 secondes. Il est placé sur une case libre et accessible du plateau.

Il se déplace ensuite aléatoirement, d'une case à la fois, sans traverser les murs. J'ai synchronisé son déplacement avec celui du serpent.

Si le serpent entre en collision avec l'ennemi, la partie se termine. De même, si l'ennemi entre en collision avec une partie du serpent, le joueur perd.

J'ai également généré la position d'apparition de l'ennemi à l'aide de `spawn_position()`. Les cases occupées par le serpent, la nourriture et un éventuel modificateur sont exclues.

### 3.8. Outils.hpp et Outils.cpp

J'ai regroupé dans ces fichiers des fonctions utilisées par plusieurs éléments du jeu.

Elles me permettent notamment :
- De vérifier si une position correspond à une partie du serpent.
- De vérifier si une position est accessible depuis la tête du serpent, en tenant compte des murs et du corps du serpent.
- De générer une position aléatoire valide pour la nourriture, les modificateurs et l'ennemi.

La fonction `spawn_position()` parcourt les cases intérieures du plateau et conserve uniquement celles qui respectent les contraintes de placement. Elle choisit ensuite aléatoirement une position parmi les cases valides.

Si aucune position n'est disponible, elle renvoie une position invalide {-1, -1}.

### 3.9. Scores.hpp et Scores.cpp

Ces fichiers me permettent de gérer les scores enregistrés entre les parties.

J'utilise un fichier texte `Scores.txt` pour conserver les scores.

J'ai réalisé trois opérations principales :
- Lire les scores déjà enregistrés dans le fichier.
- Ajouter le score de la partie qui vient de se terminer.
- Trier les scores dans l'ordre décroissant afin d'afficher les meilleurs résultats en premier.

À la fin d'une partie, mon programme affiche le score obtenu, le rang du joueur et le meilleur score enregistré.

### 3.10. main.cpp

Le fichier `main.cpp` contient le déroulement général de mon jeu.

Je commence par initialiser le générateur aléatoire, puis je récupère les choix du joueur et initialise les différents éléments : plateau, serpent, nourriture, modificateurs et ennemi.

La partie se déroule ensuite dans une boucle principale qui :
1. Récupère les touches du clavier sans bloquer le programme.
2. Gère les déplacements du serpent et les éventuelles collisions.
3. Met à jour l'affichage du plateau et du score en ne redessinant que les cases modifiées.
4. Gère l'apparition et les effets des modificateurs.
5. Gère l'apparition et le déplacement de l'ennemi.
6. Attend le délai correspondant à la vitesse choisie avant de passer à la frame suivante.

Je vérifie également si une position valide est disponible lors de la génération de la nourriture, des modificateurs et de l'ennemi. Si aucun emplacement n'est disponible, l'élément concerné n'est pas ajouté à la partie. Si aucune position n'est disponible pour la nourriture, la partie se termine.

Lorsque la partie se termine, je restaure le terminal et j'enregistre puis affiche le score avec le classement.

## 4. Fonctionnalités et améliorations réalisées

En plus du fonctionnement classique de Snake, j'ai ajouté plusieurs améliorations.

### 4.1. Choix des dimensions et couleurs

J'ai permis au joueur de choisir entre plusieurs dimensions prédéfinies ou de saisir lui-même la largeur et la hauteur du plateau.

J'ai ajouté une vérification qui empêche de choisir des dimensions inférieures à 10.

Pour les couleurs, j'ai utilisé les codes d'échappement ANSI.

### 4.2. Murs intérieurs et difficulté

J'ai ajouté la possibilité d'activer des murs à l'intérieur du plateau.

J'ai prévu trois niveaux de difficulté. Selon le niveau choisi, le nombre et la disposition des murs changent.

J'ai également prévu deux possibilités pour les murs : des configurations prédéfinies ou une génération aléatoire.

### 4.3. Choix de la vitesse

J'ai permis au joueur de régler lui-même le délai entre deux déplacements, avec une valeur comprise entre 50 et 1000 millisecondes.

Une valeur plus faible correspond à un serpent plus rapide.

### 4.4. Choix des contrôles

J'ai proposé deux modes de contrôle :
- Les flèches directionnelles.
- Les touches ZQSD.

### 4.5. Pause

J'ai ajouté la possibilité de mettre la partie en pause avec la barre espace, puis de reprendre avec la même touche.

Les déplacements du serpent et de l'ennemi sont interrompus. J'ai également décalé les durées des effets temporaires et les délais d'apparition afin que le temps passé en pause ne soit pas comptabilisé.

### 4.6. Modificateurs temporaires

J'ai ajouté des modificateurs qui apparaissent pendant la partie et permettent, s'ils sont mangés par le serpent, de modifier temporairement les règles du jeu.

Voici les 3 modificateurs possibles :

- **Gel** : pendant une durée limitée, manger de la nourriture augmente le score sans faire grandir le serpent.
- **Fantôme** : le serpent peut traverser les murs et son propre corps sans perdre la partie.
- **Ralentissement** : le déplacement du serpent devient plus lent pendant une durée limitée.

### 4.7. Ennemi

J'ai ajouté l'apparition d'un ennemi après 15 secondes afin d'apporter une difficulté supplémentaire.
Il se déplace aléatoirement sur le plateau et peut provoquer une collision avec le serpent.

Je l'ai programmé pour qu'il se déplace à la même vitesse que le serpent.

### 4.8. Enregistrement des scores

J'ai mis en place un système de conservation des scores dans un fichier texte afin qu'ils restent disponibles après la fermeture du programme.

Je calcule un classement à chaque fin de partie et j'affiche le meilleur score.

### 4.9. Génération des éléments

J'ai pris en compte les contraintes du plateau pour générer la nourriture, les modificateurs et l'ennemi.

Les éléments apparaissent uniquement sur des cases libres et accessibles, sans chevaucher les autres éléments du jeu.

Si aucune position valide n'est disponible, j'évite de relancer indéfiniment la génération aléatoire. Ma fonction de génération renvoie alors une position invalide, qui est détectée par le programme.

## 5. Difficultés rencontrées et solutions apportées

J'ai rencontré plusieurs difficultés au cours du développement.

### 5.1. Gestion des déplacements et des collisions

Une difficulté importante a été de gérer correctement les déplacements du serpent et les collisions.

Je devais notamment éviter les demi-tours immédiats, détecter les collisions avec le corps et tenir compte du fait que la queue libère sa case lorsqu'elle avance.

J'ai donc séparé les différentes vérifications dans des fonctions dédiées.

La gestion de l'effet fantôme a également demandé une attention particulière : lorsque cet effet est actif, certaines collisions ne doivent plus provoquer la fin de la partie. Donc, pour cela, j'ai dû modifié une partie de mon code déjà écrit.

### 5.2. Génération de nourriture, de bonus et de l'ennemi

J'ai rencontré une difficulté concernant la génération aléatoire des éléments du jeu.

Au départ, ma génération reposait sur des tirages aléatoires successifs jusqu'à trouver une position qui respecte toutes les contraintes. Cependant, lorsque le plateau contenait beaucoup de murs ou que peu de cases restaient disponibles, cette méthode pouvait entraîner un nombre très important de tentatives, voire une boucle infinie si aucune position valide n'existait.

Pour résoudre ce problème, j'ai créé une fonction commune `spawn_position()` dans `Outils.cpp`.

Au lieu de tirer des positions au hasard jusqu'à en trouver une bonne, cette fonction parcourt toutes les cases intérieures du plateau et conserve uniquement les positions valides. Elle choisit ensuite aléatoirement une position parmi celles-ci.

Si aucune position ne convient, elle renvoie `{-1, -1}`. Mon programme peut alors détecter cette situation et éviter de rester bloqué dans une boucle infinie.

J'utilise cette fonction pour générer la nourriture, les modificateurs et l'ennemi, en tenant compte des positions déjà occupées par les autres éléments.

Cette solution permet de rendre la génération plus fiable, notamment lorsque le plateau est presque entièrement occupé ou contient de nombreux murs.

### 5.3. Gestion du temps

La gestion des effets temporaires, de la vitesse et de la pause m'a demandé de manipuler des durées et des instants précis.

J'ai utilisé la bibliothèque `<chrono>` pour mesurer les durées des effets et gérer les délais d'apparition.

Un point important a été de faire en sorte que la pause suspende réellement les effets temporaires : le temps passé en pause ne doit pas être décompté des 20 secondes d'un bonus.

### 5.4. Clignotement

Au début, mon plateau clignotait à chaque déplacement du serpent. Cela était dû à l'effacement complet du terminal (`clear_screen()`), suivi du réaffichage de toute la grille à chaque tour de boucle.

Pour éviter ce clignotement, j'ai modifié mon système d'affichage afin de ne plus redessiner toute la grille à chaque tour. J'ai créé une première fonction, `draw_init()`, qui initialise et affiche le plateau au début de la partie. Ensuite, ma fonction `draw()` compare la nouvelle grille avec celle du tour précédent, conservée dans un tableau, et ne réaffiche que les cases dont le contenu a changé.

Pour cela, je repositionne directement le curseur sur les cases concernées grâce à `terminal_ctrl::set_cursor_position()`.