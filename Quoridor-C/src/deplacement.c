#include "deplacement.h"
#include "plateau.h"
#include "joueur.h"
#include <stdio.h>

// vérifie si le mouvement demandé est valide
int mouvementValide(int x1, int y1, int x2, int y2,
                    int murVertical[N][N - 1], int murHorizontal[N - 1][N],
                    char plateau[TAILLE][TAILLE], Joueur joueurs[], int nombreJoueurs) {
    (void)murVertical;
    (void)murHorizontal;

    // vérifier que la destination est dans les limites du plateau
    if (x2 < 0 || x2 >= TAILLE || y2 < 0 || y2 >= TAILLE) {
        return 0;
    }

    // vérifier que le déplacement se fait bien d'une seule case logique
    int dx = x2 - x1;
    int dy = y2 - y1;
    if (!((dx == 2 || dx == -2) && dy == 0) && !(dx == 0 && (dy == 2 || dy == -2))) {
        return 0;
    }

    // vérifier qu'il n'y a pas de mur bloquant le mouvement
    if (x1 == x2 && y1 < y2) {
        for (int j = y1 + 1; j <= y2; j++) {
            if (plateau[x1][j] == '|') {
                printf("Un mur bloque le chemin à droite !\n");
                return 0;
            }
        }
    } else if (x1 == x2 && y1 > y2) {
        for (int j = y2; j < y1; j++) {
            if (plateau[x1][j] == '|') {
                printf("Un mur bloque le chemin à gauche !\n");
                return 0;
            }
        }
    } else if (y1 == y2 && x1 > x2) {
        for (int i = x2; i < x1; i++) {
            if (plateau[i][y1] == '-') {
                printf("Un mur bloque le chemin en haut !\n");
                return 0;
            }
        }
    } else if (y1 == y2 && x1 < x2) {
        for (int i = x1 + 1; i <= x2; i++) {
            if (plateau[i][y1] == '-') {
                printf("Un mur bloque le chemin en bas !\n");
                return 0;
            }
        }
    }

    // vérifier qu'il n'y a pas déjà un pion à la destination
    for (int i = 0; i < nombreJoueurs; i++) {
        if (joueurs[i].x == x2 && joueurs[i].y == y2) {
            return 0;
        }
    }

    return 1;
}

// déplace le pion
void deplacerPion(char plateau[TAILLE][TAILLE], Joueur *joueur, Joueur joueurs[], int nombreJoueurs,
                  int murVertical[N][N - 1], int murHorizontal[N - 1][N]) {
    char direction;
    int newX = joueur->x;
    int newY = joueur->y;
    int mouvementStatus = 0;

    printf("\nDéplacement du joueur %s (pion : %c)\n", joueur->nom, joueur->pion);
    printf("Déplacer le pion (z = haut, s = bas, q = gauche, d = droite).\n");

    do {
        printf("Entrée : ");
        scanf(" %c", &direction);

        newX = joueur->x;
        newY = joueur->y;

        if (direction == 'z' || direction == 'Z') {
            newX -= 2;
            if (newX >= 0 && murHorizontal[(joueur->x / 2) - 1][joueur->y / 2] == 1) {
                printf("Impossible de franchir un mur au-dessus.\n");
                continue;
            }
        } else if (direction == 's' || direction == 'S') {
            newX += 2;
            if (newX < TAILLE && murHorizontal[joueur->x / 2][joueur->y / 2] == 1) {
                printf("Impossible de franchir un mur en dessous.\n");
                continue;
            }
        } else if (direction == 'q' || direction == 'Q') {
            newY -= 2;
            if (newY >= 0 && murVertical[joueur->x / 2][(joueur->y / 2) - 1] == 1) {
                printf("Impossible de franchir un mur à gauche.\n");
                continue;
            }
        } else if (direction == 'd' || direction == 'D') {
            newY += 2;
            if (newY < TAILLE && murVertical[joueur->x / 2][joueur->y / 2] == 1) {
                printf("Impossible de franchir un mur à droite.\n");
                continue;
            }
        } else {
            printf("Direction invalide. Réessayez.\n");
            continue;
        }

        mouvementStatus = mouvementValide(joueur->x, joueur->y, newX, newY, murVertical, murHorizontal, plateau, joueurs, nombreJoueurs);
        if (mouvementStatus == 0) {
            printf("Mouvement invalide. Réessayez.\n");
        }
    } while (mouvementStatus == 0);

    plateau[joueur->x][joueur->y] = ' ';
    joueur->x = newX;
    joueur->y = newY;
    plateau[newX][newY] = joueur->pion;

    printf("Déplacement réussi !\n");
}
