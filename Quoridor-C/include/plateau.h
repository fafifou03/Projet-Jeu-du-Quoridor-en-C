#ifndef PLATEAU_H
#define PLATEAU_H

#include "joueur.h"

#define TAILLE 17 // Taille du plateau 17x17
#define COULEUR_MUR "\033[48;5;94m" // Fond marron foncé
#define N 9 // Taille logique du plateau (9x9 cases)

// couleurs ANSI
#define COULEUR_FOND_BLANC "\033[47m"
#define COULEUR_FOND_GRIS "\033[100m"
#define COULEUR_TEXTE_NOIR "\033[30m"
#define COULEUR_PION_A "\033[44m\033[37m" // Pion A : fond bleu, texte blanc
#define COULEUR_PION_Q "\033[41m\033[37m" // Pion Q : fond rouge, texte blanc
#define COULEUR_PION_B "\033[42m\033[37m" // Pion B : fond vert, texte blanc
#define COULEUR_PION_W "\033[43m\033[37m" // Pion W : fond jaune, texte blanc
#define RESET "\033[0m"

// déclarer les variables globales
extern int murVertical[N][N - 1];
extern int murHorizontal[N - 1][N];

// prototypes des fonctions
void initialiserPlateau(char plateau[TAILLE][TAILLE], Joueur joueurs[], int nombreJoueurs);
void afficherPlateauAvecMenu(char plateau[TAILLE][TAILLE], Joueur joueurs[], int nombreJoueurs, int joueurActuel);

#endif
