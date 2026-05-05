#include <stdio.h>
#include "joueur.h"
#include "plateau.h" // pour les constantes de couleur
#include <string.h>

void initialiserJoueurs(Joueur joueurs[], int nombreJoueurs) {
    for (int i = 0; i < nombreJoueurs; i++) {
        // associer une couleur au joueur en fonction de son index
        switch (i) {
            case 0:
                joueurs[i].couleur = "\033[1;44m"; // fond bleu
            break;
            case 1:
                joueurs[i].couleur = "\033[1;41m"; // fond rouge
            break;
            case 2:
                joueurs[i].couleur = "\033[1;42m"; // fond vert
            break;
            case 3:
                joueurs[i].couleur = "\033[1;43m"; // fond jaune
            break;
            default:
                joueurs[i].couleur = RESET;
            break;
        }

        // demander le nom avec un arrière-plan coloré
        printf("Entrez le nom du joueur %d (couleur : %s   %s) : ", i + 1, joueurs[i].couleur, RESET);
        scanf("%s", joueurs[i].nom);

        // associer un pion lisible et positionner les joueurs
        const char pions[] = {'A', 'Q', 'B', 'W'};
        joueurs[i].pion = pions[i];
        joueurs[i].score = 0;
        joueurs[i].mursRestants = 10;

        if (nombreJoueurs == 4) {
            joueurs[i].mursRestants = 5;
        } else {
            joueurs[i].mursRestants = 10;
        }

        // positionner les pions initialement
        if (i == 0) {
            joueurs[i].x = 0;
            joueurs[i].y = 8;
        } else if (i == 1) {
            joueurs[i].x = 16;
            joueurs[i].y = 8;
        } else if (i == 2) {
            joueurs[i].x = 8;
            joueurs[i].y = 0;
        } else if (i == 3) {
            joueurs[i].x = 8;
            joueurs[i].y = 16;
        }
    }
}
