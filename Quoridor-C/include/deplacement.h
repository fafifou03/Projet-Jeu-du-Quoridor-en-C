#ifndef DEPLACEMENT_H
#define DEPLACEMENT_H

#include "joueur.h"
#include "plateau.h"


void deplacerPion(char plateau[TAILLE][TAILLE], Joueur *joueur, Joueur joueurs[], int nombreJoueurs, int murVertical[N][N - 1], int murHorizontal[N - 1][N]);
int mouvementValide(int x1, int y1, int x2, int y2,
                    int murVertical[N][N - 1], int murHorizontal[N - 1][N],
                    char plateau[TAILLE][TAILLE], Joueur joueurs[], int nombreJoueurs);

#endif
