#ifndef DEROULEMENT_JEU_H
#define DEROULEMENT_JEU_H

#include "plateau.h"
#include "joueur.h"


// fonction principale pour démarrer le jeu
void lancerJeu();

void menuInGame(char plateau[TAILLE][TAILLE], Joueur joueurs[], int nombreJoueurs, int murVertical[N][N - 1], int murHorizontal[N - 1][N]);
int verifierVictoire(Joueur joueurs[], int nombreJoueurs);


#endif
