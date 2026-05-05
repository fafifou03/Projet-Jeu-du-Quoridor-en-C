# Quoridor en C

Projet étudiant réalisé en langage C autour du jeu **Quoridor**.

Ce dépôt correspond à mon **premier vrai projet en C**, et plus largement à l’un de mes premiers projets en informatique. J’étais débutant au moment de sa réalisation : le code contient donc encore des maladresses, des choix perfectibles et probablement plusieurs erreurs. C’est normal pour un premier projet, et je le garde aussi comme trace de ma progression.

## Objectif du projet

L’objectif était de recréer une version console du jeu Quoridor, avec :

- un menu principal ;
- la création d’une nouvelle partie ;
- un plateau affiché dans le terminal ;
- des joueurs avec un nom, un pion, un score et un nombre de murs restants ;
- le déplacement des pions ;
- le placement des murs ;
- un système simple de sauvegarde et de chargement ;
- un fichier de scores.

## Structure du dépôt

```text
.
├── include/          # Fichiers d'en-tête (.h)
├── src/              # Code source (.c)
├── CMakeLists.txt    # Compilation avec CMake
├── Makefile          # Compilation simple avec gcc / make
├── .gitignore        # Fichiers à ne pas envoyer sur GitHub
└── README.md
```

## Compilation

### Avec Make

```bash
make
./quoridor
```

Pour nettoyer les fichiers générés :

```bash
make clean
```

### Avec CMake

```bash
mkdir build
cd build
cmake ..
cmake --build .
./quoridor
```

Sous Windows, l’exécutable peut s’appeler `quoridor.exe` selon le compilateur utilisé.

## Fonctionnement général

Au lancement, le programme affiche un menu permettant de :

1. lancer une nouvelle partie ;
2. charger une partie sauvegardée ;
3. supprimer les sauvegardes ;
4. quitter le programme.

Le jeu se joue ensuite au clavier dans le terminal. Les déplacements utilisent les touches :

```text
z : haut
s : bas
q : gauche
d : droite
```

## Remarques importantes

Le projet a été nettoyé pour GitHub : les anciennes versions, les dossiers de compilation, les exécutables, les fichiers temporaires et les sauvegardes générées ont été retirés.

Le code compile correctement avec `gcc -std=c11 -Wall -Wextra`, mais il reste un projet d’apprentissage. Certaines règles complètes du Quoridor officiel ne sont pas forcément parfaitement implémentées.

## Auteur

Projet réalisé dans un cadre étudiant.
