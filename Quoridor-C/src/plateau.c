#include "plateau.h"
#include "mur.h"
#include "joueur.h"
#include <stdio.h>
#include <stdlib.h> 


// fonction pour initialiser le plateau
void initialiserPlateau(char plateau[TAILLE][TAILLE], Joueur joueurs[], int nombreJoueurs) {
    // initialiser toutes les cases du plateau avec des espaces
    for (int i = 0; i < TAILLE; i++) {
        for (int j = 0; j < TAILLE; j++) {
            if (i % 2 == 0 && j % 2 == 0) {
                plateau[i][j] = ' '; // cases jouables
            } else {
                plateau[i][j] = ' '; // espaces pour murs ou séparations
            }
        }
    }

    // placer les pions des joueurs sur le plateau
    for (int k = 0; k < nombreJoueurs; k++) {
        plateau[joueurs[k].x][joueurs[k].y] = joueurs[k].pion; // position initiale des joueurs
    }
}


void afficherMur(char plateau[TAILLE][TAILLE], int murVertical[N][N - 1], int murHorizontal[N - 1][N]) {
    // parcourir la matrice des murs verticaux
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N - 1; j++) {
            if (murVertical[i][j]) {
                // placer les caractères pour les trois cases d'un mur vertical
                plateau[2 * i][2 * j + 1] = '|';       // case supérieure
                plateau[2 * i + 1][2 * j + 1] = '|';   // case intermédiaire
                plateau[2 * i + 2][2 * j + 1] = '|';   // case inférieure
            }
        }
    }

    // parcourir la matrice des murs horizontaux
    for (int i = 0; i < N - 1; i++) {
        for (int j = 0; j < N; j++) {
            if (murHorizontal[i][j]) {
                // placer les caractères pour les trois cases d'un mur horizontal
                plateau[2 * i + 1][2 * j] = '-';       // case gauche
                plateau[2 * i + 1][2 * j + 1] = '-';   // case centrale
                plateau[2 * i + 1][2 * j + 2] = '-';   // case droite
            }
        }
    }
}








void afficherPlateauAvecMenu(char plateau[TAILLE][TAILLE], Joueur joueurs[], int nombreJoueurs, int joueurActuel) {
    if (joueurActuel < 0 || joueurActuel >= nombreJoueurs) { // pour vérifier que le joueur est bien en accord
        printf("Erreur : Joueur actuel (%d) hors des limites.\n", joueurActuel);
        return; 
    }

    printf("     1     2     3     4     5     6     7     8     9\n");
// permet de parcourir tout le plateau de sorte à récolter des informations comme la présence du pion juste après
    for (int i = 0; i < TAILLE; i++) { // ici on parcours les lignes du tableau
        if (i % 2 == 0) {
            printf(" %2d ", (i / 2) + 1);
        } else {
            printf("    ");
        }

        for (int j = 0; j < TAILLE; j++) { // et ici on parcours les colonnes du plateau
            int isPion = 0;
// vérification de la présence d'un pion ou non
            for (int k = 0; k < nombreJoueurs; k++) {
                if (joueurs[k].x == i && joueurs[k].y == j) {
                    printf("%s %c %s", joueurs[k].couleur, joueurs[k].pion, RESET);
                    isPion = 1;
                    break;
                }
            }
// création du plateau avec des cases de couleur
            if (!isPion) {
                if (plateau[i][j] == '|') {
                    printf(COULEUR_MUR "   " RESET);
                } else if (plateau[i][j] == '-') {
                    printf(COULEUR_MUR "   " RESET);
                } else if (i % 2 == 0 && j % 2 == 0) {
                    printf(COULEUR_FOND_BLANC "   " RESET);
                } else {
                    printf("   ");
                }
            }
        }
// pour ajouter les informations du joueur à droite du plateau
        if (i == 2) printf("   Nombre de joueurs : %d", nombreJoueurs);
        if (i == 4) printf("   Joueur : %s", joueurs[joueurActuel].nom);
        if (i == 6) printf("   Score partie : %d", joueurs[joueurActuel].score);
        if (i == 8) printf("   Jeton : %s   %s", joueurs[joueurActuel].couleur, RESET);
        if (i == 10) printf("   Murs restants : %d", joueurs[joueurActuel].mursRestants);

        printf("\n");
    }
}

