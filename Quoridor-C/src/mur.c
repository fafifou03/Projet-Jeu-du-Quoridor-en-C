#include "mur.h"
#include <stdio.h>
#include "plateau.h"
#include "joueur.h"

// matrices locales pour gérer les murs
int murVertical[N][N - 1] = {0};     // matrice pour les murs verticaux
int murHorizontal[N - 1][N] = {0};  // matrice pour les murs horizontaux

void initialiserMurs() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N - 1; j++) {
            murVertical[i][j] = 0;
        }
    }
    for (int i = 0; i < N - 1; i++) {
        for (int j = 0; j < N; j++) {
            murHorizontal[i][j] = 0;
        }
    }
}

int estMurValide(int x, int y, char orientation) {
    // vérifier les limites du plateau
    if (x < 0 || x >= N || y < 0 || y >= N) return 0;

    if (orientation == 'v') { // vérifications pour les murs verticaux
        // vérifier que le mur n'existe pas déjà
        if (murVertical[x][y] != 0) return 0;

        // vérifier qu'il n'y a pas de mur adjacent empêchant la continuité
        if (x > 0 && murVertical[x - 1][y] != 0) return 0; // mur vertical juste au-dessus
        if (x < N - 1 && murVertical[x + 1][y] != 0) return 0; // mur vertical juste en dessous

        // vérifier que le mur ne dépasse pas les limites
        if (y >= N - 1 || x + 2 >= N) return 0;

    } else if (orientation == 'h') { // vérifications pour les murs horizontaux
        // vérifier que le mur n'existe pas déjà
        if (murHorizontal[x][y] != 0) return 0;

        // vérifier qu'il n'y a pas de mur adjacent empêchant la continuité
        if (y > 0 && murHorizontal[x][y - 1] != 0) return 0; // mur horizontal juste à gauche
        if (y < N - 1 && murHorizontal[x][y + 1] != 0) return 0; // mur horizontal juste à droite

        // vérifier que le mur ne dépasse pas les limites
        if (x >= N - 1 || y + 2 >= N) return 0;

    } else {
        // orientation invalide
        return 0;
    }

    // si aucune des conditions d'invalidité n'est déclenchée, le mur est valide
    return 1;
}




void placerMur(char plateau[TAILLE][TAILLE], Joueur *joueur) {
    int mur_ligne, mur_colonne;
    char inclinaison;

    while (1) { // boucle pour forcer une action valide
        // demander les coordonnées du mur
        printf("Entrez la ligne logique pour le mur (1 à %d) : ", N - 1);
        scanf("%d", &mur_ligne);
        mur_ligne--; // convertir en indice (0-based)

        printf("Entrez la colonne logique pour le mur (1 à %d) : ", N - 1);
        scanf("%d", &mur_colonne);
        mur_colonne--; // convertir en indice (0-based)

        printf("Entrez l'inclinaison du mur ('v' pour vertical, 'h' pour horizontal) : ");
        scanf(" %c", &inclinaison);

        if (inclinaison == 'V') inclinaison = 'v';
        if (inclinaison == 'H') inclinaison = 'h';

        if (joueur->mursRestants <= 0) {
            printf("\nVous n'avez plus de murs disponibles.\n");
            return;
        }

        // vérifier si le mur est valide
        if (!estMurValide(mur_ligne, mur_colonne, inclinaison)) {
            printf("\nPlacement impossible : le mur est invalide ou chevauche un autre mur !\n");
            printf("Réessayez.\n\n");
            continue; // revenir au début de la boucle pour permettre une nouvelle tentative
        }

        // placer le mur si valide
        if (inclinaison == 'v') { // mur vertical
            murVertical[mur_ligne][mur_colonne] = 1;
            plateau[2 * mur_ligne][2 * mur_colonne + 1] = '|';
            plateau[2 * mur_ligne + 1][2 * mur_colonne + 1] = '|';
            plateau[2 * mur_ligne + 2][2 * mur_colonne + 1] = '|';
        } else if (inclinaison == 'h') { // mur horizontal
            murHorizontal[mur_ligne][mur_colonne] = 1;
            plateau[2 * mur_ligne + 1][2 * mur_colonne] = '-';
            plateau[2 * mur_ligne + 1][2 * mur_colonne + 1] = '-';
            plateau[2 * mur_ligne + 1][2 * mur_colonne + 2] = '-';
        } else {
            printf("\nInclinaison invalide !\n");
            continue; // revenir au début de la boucle
        }

        // décrémenter le nombre de murs restants pour le joueur
        joueur->mursRestants--;
        printf("\nMur placé avec succès !\n");
        break; // sortir de la boucle après un placement valide
    }
}


