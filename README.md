# Projet Snake en C++

## 1. Présentation du projet

Ce projet consiste à réaliser un jeu Snake en C++20, jouable directement dans un terminal. Le but du jeu est de contrôler un serpent qui se déplace sur un plateau, de récupérer de la nourriture pour augmenter son score et sa taille, tout en évitant les collisions avec les murs et avec son propre corps.

Au-delà du fonctionnement classique de Snake, plusieurs fonctionnalités supplémentaires ont été ajoutées afin de rendre le jeu plus complet et de proposer différentes façons de jouer.

## 2. Installation et exécution

### Prérequis

Le projet utilise :
- **C++20** pour compiler le programme.
- **CMake 3.26 ou une version supérieure** pour configurer et compiler le projet.
- Un compilateur compatible C++20. Le développement et les tests ont été réalisés sous Windows avec MinGW (GCC 16.2.0).
- La bibliothèque `terminal_ctrl` pour gérer le terminal et récupérer les touches du clavier sans bloquer la boucle de jeu.

La bibliothèque `terminal_ctrl` est récupérée automatiquement par CMake grâce à `FetchContent`. Il n'est donc pas nécessaire de la télécharger et de l'installer manuellement.

## 3. Organisation du code

Le code a été séparé en plusieurs fichiers `.hpp` et `.cpp` afin de distinguer les déclarations des fonctions de leur implémentation et de faciliter la compréhension et la maintenance du programme.

Le projet est organisé de la manière suivante :

```text
Snake/
│
├── CMakeLists.txt
├── README.md
├── Scores.txt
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
    ├── Enemy.hpp
    └── Enemy.cpp
```

La bibliothèque `terminal_ctrl` est récupérée automatiquement par CMake.

### 3.1. Position.hpp

Ce fichier contient la structure `Position`, qui permet de représenter les coordonnées d'un élément sur le plateau grâce à deux entiers : `x` et `y`.

Un opérateur `==` a également été défini afin de pouvoir comparer facilement deux positions. Cela simplifie notamment les vérifications de collision et les comparaisons entre la tête du serpent, la nourriture et les autres éléments du jeu.

### 3.2. Plateau.hpp et Plateau.cpp

Ces fichiers gèrent la création et l'affichage du plateau.

La structure `Plateau` contient :
- La largeur du plateau.
- Sa hauteur.
- Un vecteur contenant les positions des murs intérieurs.

La fonction `est_un_mur` permet de vérifier si une position correspond à un mur, qu'il s'agisse d'un bord du plateau ou d'un mur intérieur.

D'autres fonctions permettent notamment :
- De choisir les dimensions du plateau.
- De sélectionner des dimensions prédéfinies.
- De générer des murs intérieurs.
- D'initialiser et d'afficher le plateau au début de la partie.
- De mettre à jour l'affichage pendant la partie en ne redessinant que les cases dont le contenu a changé.
- De vérifier les collisions avec les murs.

Deux possibilités sont proposées pour les murs intérieurs : des configurations prédéfinies ou une génération aléatoire en fonction de la difficulté.

### 3.3. Snake.hpp et Snake.cpp

Ces fichiers regroupent les éléments nécessaires au fonctionnement du serpent.

La structure `Snake` contient :
- Un vecteur de positions représentant son corps.
- Sa direction actuelle.
- Son score.

Une énumération `Direction` permet de représenter les quatre directions possibles : haut, bas, gauche et droite.

Les principales fonctions permettent :
- D'initialiser le serpent au début de la partie.
- De calculer sa prochaine position.
- De déplacer son corps.
- De changer sa direction sans autoriser un demi-tour immédiat.
- De vérifier les collisions avec son propre corps.
- De faire grandir le serpent lorsqu'il mange.
- De gérer la téléportation d'un bord à l'autre du plateau.

Le corps est représenté par un `std::vector<Position>`. La première position correspond à la tête et les suivantes représentent les différentes parties du corps jusqu'à la queue.

### 3.4. Food.hpp et Food.cpp

Ces fichiers gèrent la nourriture.

La nourriture apparaît sur une case libre du plateau. Elle ne doit pas être placée sur le serpent, sur un mur ou sur une case qui n'est pas accessible.

Lorsqu'il mange, le serpent grandit et son score augmente.

Une nouvelle position est ensuite générée pour la nourriture.

### 3.5. Menu.hpp et Menu.cpp

Ces fichiers gèrent les choix proposés au lancement du jeu.

L'utilisateur peut notamment choisir :
- D'utiliser des dimensions personnalisées ou des dimensions prédéfinies.
- De jouer avec ou sans murs intérieurs.
- De sélectionner un niveau de difficulté lorsque les murs intérieurs sont activés.

Les saisies sont vérifiées afin d'éviter que des valeurs incorrectes soient utilisées dans le programme.

### 3.6. Modificateurs.hpp et Modificateurs.cpp

Ces fichiers gèrent les bonus temporaires qui peuvent apparaître pendant une partie.

Trois types de modificateurs ont été réalisés (voir leur fonctionnalité dans 4.6)

Les modificateurs apparaissent à intervalles de temps variables. Leur type est choisi aléatoirement et leur effet dure 20 secondes.

### 3.7. Enemy.hpp et Enemy.cpp

Ces fichiers gèrent l'ennemi, qui constitue une difficulté supplémentaire.

L'ennemi apparaît après un délai de 15 secondes. Il est placé sur une case libre et accessible du plateau.

Il se déplace ensuite aléatoirement, d'une case à la fois, sans traverser les murs. Son déplacement est synchronisé avec celui du serpent.

Si le serpent entre en collision avec l'ennemi, la partie se termine. De même, si l'ennemi entre en collision avec une partie du serpent, le joueur perd.

### 3.8. Scores.hpp et Scores.cpp

Ces fichiers permettent de gérer les scores enregistrés entre les parties.

Le programme utilise un fichier texte `Scores.txt` pour conserver les scores.

Trois opérations principales sont réalisées :
- Lire les scores déjà enregistrés dans le fichier.
- Ajouter le score de la partie qui vient de se terminer.
- Trier les scores dans l'ordre décroissant afin d'afficher les meilleurs résultats en premier.

À la fin d'une partie, le programme affiche le score obtenu, le rang du joueur et le meilleur score enregistré.

### 3.9. main.cpp

Le fichier `main.cpp` contient le déroulement général du jeu.

Il commence par initialiser le générateur aléatoire, puis récupère les choix du joueur et initialise les différents éléments : plateau, serpent, nourriture, modificateurs et ennemi.

La partie se déroule ensuite dans une boucle principale qui :
1. Récupère les touches du clavier sans bloquer le programme.
2. Gère les déplacements du serpent et les éventuelles collisions.
3. Met à jour l'affichage du plateau et du score en ne redessinant que les cases modifiées.
4. Gère l'apparition et les effets des modificateurs.
5. Gère l'apparition et le déplacement de l'ennemi.
6. Attend le délai correspondant à la vitesse choisie avant de passer à la frame suivante.

Lorsque la partie se termine, le terminal est restauré et le score est enregistré puis affiché avec le classement.

## 4. Fonctionnalités et améliorations réalisées

En plus du fonctionnement classique de Snake, plusieurs améliorations ont été ajoutées.

### 4.1. Choix des dimensions

Le joueur peut choisir entre plusieurs dimensions prédéfinies ou saisir lui-même la largeur et la hauteur du plateau.

Une vérification empêche de choisir des dimensions inférieures à 10.

### 4.2. Murs intérieurs et difficulté

Il est possible d'activer des murs à l'intérieur du plateau.

Trois niveaux de difficulté sont disponibles. Selon le niveau choisi, le nombre et la disposition des murs changent.

Les murs peuvent être disposés selon des configurations prédéfinies ou générés aléatoirement.

### 4.3. Choix de la vitesse

Le joueur peut régler lui-même le délai entre deux déplacements, avec une valeur comprise entre 50 et 1000 millisecondes.

Une valeur plus faible correspond à un serpent plus rapide.

### 4.4. Choix des contrôles

Deux modes de contrôle sont proposés :
- Les flèches directionnelles.
- Les touches ZQSD.

### 4.5. Pause

Le joueur peut mettre la partie en pause avec la barre espace, puis reprendre avec la même touche.

Les déplacements du serpent et de l'ennemi sont interrompus. Les durées des effets temporaires et les délais d'apparition sont également décalés afin que le temps passé en pause ne soit pas comptabilisé.

### 4.6. Modificateurs temporaires

Des modificateurs apparaissent et permettent, s'il sont mangés par le serpent, de modifier temporairement les règles du jeu.

Voici les 3 modificateurs possibles : 

- **Gel** : pendant une durée limitée, manger de la nourriture augmente le score sans faire grandir le serpent.
- **Fantôme** : le serpent peut traverser les murs et son propre corps sans perdre la partie.
- **Ralentissement** : le déplacement du serpent devient plus lent pendant une durée limitée.

### 4.7. Ennemi

L'apparition de l'ennemi après 15 secondes ajoute une difficulté supplémentaire.

Contrairement à un simple obstacle fixe, il se déplace aléatoirement sur le plateau et peut provoquer une collision avec le serpent.

Il se déplace à la même vitesse que le serpent.

### 4.8. Enregistrement des scores

Les scores sont conservés dans un fichier texte afin de rester disponibles après la fermeture du programme.

Un classement est calculé à chaque fin de partie et le meilleur score est affiché.

## 5. Difficultés rencontrées et solutions apportées

Plusieurs difficultés ont été rencontrées au cours du développement.

### 5.1. Gestion des déplacements et des collisions

Une difficulté importante a été de gérer correctement les déplacements du serpent et les collisions.

Il fallait notamment éviter les demi-tours immédiats, détecter les collisions avec le corps et tenir compte du fait que la queue libère sa case lorsqu'elle avance.

Les différentes vérifications ont donc été séparées dans des fonctions dédiées.

La gestion de l'effet fantôme a également demandé une attention particulière : lorsque cet effet est actif, certaines collisions ne doivent plus provoquer la fin de la partie.

### 5.2. Génération de nourriture et de bonus

La génération aléatoire devait respecter plusieurs contraintes : les éléments ne doivent pas apparaître sur le serpent, dans un mur ou sur une case inaccessible.

Pour cela, des vérifications de positions libres et d'accessibilité ont été mises en place.

### 5.3. Gestion du temps

La gestion des effets temporaires, de la vitesse et de la pause a demandé de manipuler des durées et des instants précis.

La bibliothèque `<chrono>` a été utilisée pour mesurer les durées des effets et gérer les délais d'apparition.

Un point important a été de faire en sorte que la pause suspende réellement les effets temporaires : le temps passé en pause ne doit pas être décompté des 20 secondes d'un bonus.

### 5.4. Clignotement

Problème : Au début, le plateau clignotait à chaque déplacement du serpent. Cela était dû à l'effacement complet du terminal (`<clear_screen()>`), suivi du réaffichage de toute la grille à chaque tour de boucle.

Solution : Pour éviter ce clignotement, j'ai modifié le système d'affichage afin de ne plus redessiner toute la grille à chaque tour. Une première fonction, `<draw_init()>`, initialise et affiche le plateau au début de la partie. Ensuite, la fonction `<draw()>` compare la nouvelle grille avec celle du tour précédent, conservée dans un tableau, et ne réaffiche que les cases dont le contenu a changé.

Pour cela, le curseur est repositionné directement sur les cases concernées grâce à `<terminal_ctrl::set_cursor_position()>`.