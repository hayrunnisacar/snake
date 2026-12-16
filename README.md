# Jeu du snake


*Projet réalisé au 1er semestre de l'IMAC*


## Procédure pour lancer le programme en local
* Cloner le dépôt en local :
  ```bash
  git clone https://github.com/hayrunnisacar/snake.git
  ```
* Avoir l'extension CMake en amont sur votre IDE préféré.
* Compiler le projet.
* Éxécuter le programme : 
  ```bash
  ./snake
  ```


## Organisation
* `main` -> fichier principal où j'appelle mes fonctions pour dessiner, gérer l'aliment, le serpent et faire tourner le jeu ensemble. Le menu de démarrage se fait également ici.
* `Position` -> un élément de coordonnées (x, y) qui permet de regarder si deux positions sont égales.
* `Board` -> création, spécificités du plateau de jeu et gestion des murs.
* `Snake` -> mouvement, manger, score, direction et collision avec soi-même du serpent.
* `Food` -> génération de l'aliment de manière aléatoire.
* `Display` -> affichage du jeu et du game over.


## Améliorations
1. **Contrôles personnalisables** : j'ai ajouté les touches `zqsd` en parallèle des flèches du clavier.
2. **Couleur** : j'ai coloré les éléments en fonction de leur nature : l'aliment d'une couleur, la tête du serpent d'une autre et le corps d'une autre couleur grâce à `terminal_ctrl`.

## Problèmes rencontrés et solutions trouvées
* **Plateau de jeu non conforme quand le terminal était trop petit** : j'ai récupéré la taille du terminal avant d'afficher `Board` grâce à `terminal_ctrl::get_terminal_size` qui vérifie si la fenêtre est assez grande et affiche un message pour l'agrandir si ce n'est pas le cas.
* **Menu de démarrage non affiché** : j'ai appris que le raw mode bloque les saisies avec `std::cin` sans `std::flush`. J'ai donc simplement mis mon menu avant (même si le trouver n'était pas aussi simple).
* **Pas mal d'erreurs de compilation et d'affichage** : j'ai résolu l'affichage immédiat avec `std::flush` et corrigé des points-virgules ainsi que des déclarations oubliées.