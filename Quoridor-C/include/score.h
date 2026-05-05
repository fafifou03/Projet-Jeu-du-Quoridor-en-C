#ifndef SCORES_H
#define SCORES_H

#include "joueur.h"

#define FICHIER_SCORES "scores.txt"

// prototypes des fonctions
void chargerScores(Joueur joueurs[], int nombreJoueurs);
void sauvegarderScores(Joueur joueurs[], int nombreJoueurs);
void mettreAJourScores(Joueur *gagnant);

#endif
