#ifndef MUR_H
#define MUR_H
#define N 9
#include "plateau.h"
#include "joueur.h"

extern int murVertical[N][N - 1];
extern int murHorizontal[N - 1][N];
// prototypes pour manipuler les murs
void initialiserMurs(); // initialise les matrices de murs
int estMurValide(int mur_ligne, int mur_colonne, char inclinaison);
void placerMur(char plateau[TAILLE][TAILLE], Joueur *joueur);

#endif
