#ifndef SAUVEGARDE_H
#define SAUVEGARDE_H
#include "joueur.h"
#include "plateau.h"

#define FICHIER_INDEX "index_sauvegardes.txt"

int sauvegarderPartie(char plateau[TAILLE][TAILLE], Joueur joueurs[], int nombreJoueurs, int murVertical[N][N - 1], int murHorizontal[N - 1][N]);
int chargerPartie(char *nomFichier, char plateau[TAILLE][TAILLE], Joueur joueurs[], int *nombreJoueurs, int murVertical[N][N - 1], int murHorizontal[N - 1][N]);
void afficherSauvegardesDisponibles();
int chargerPartieDepuisIndex(char plateau[TAILLE][TAILLE], Joueur joueurs[], int *nombreJoueurs,
                             int murVertical[N][N - 1], int murHorizontal[N - 1][N]);
void supprimerToutesLesParties();
#endif
