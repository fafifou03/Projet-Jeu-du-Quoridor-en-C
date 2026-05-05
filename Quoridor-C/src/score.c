#include <stdio.h>
#include <string.h>
#include "score.h"

// charger les scores des joueurs depuis le fichier
void chargerScores(Joueur joueurs[], int nombreJoueurs) {
    FILE *fichier = fopen(FICHIER_SCORES, "r");
    if (fichier == NULL) {
        printf("Aucun fichier de scores trouvé. Les scores commenceront à 0.\n");
        return;
    }

    char nom[20];
    int score;
    for (int i = 0; i < nombreJoueurs; i++) {
        rewind(fichier); // recommencer depuis le début pour chaque joueur
        while (fscanf(fichier, "%s %d", nom, &score) == 2) {
            if (strcmp(joueurs[i].nom, nom) == 0) {
                joueurs[i].score = score;
                break;
            }
        }
    }

    fclose(fichier);
}

// sauvegarder les scores des joueurs dans le fichier
void sauvegarderScores(Joueur joueurs[], int nombreJoueurs) {
    FILE *fichier = fopen(FICHIER_SCORES, "w");
    if (fichier == NULL) {
        printf("Erreur : impossible d'ouvrir le fichier des scores.\n");
        return;
    }

    for (int i = 0; i < nombreJoueurs; i++) {
        fprintf(fichier, "%s %d\n", joueurs[i].nom, joueurs[i].score);
    }

    fclose(fichier);
}

// mettre à jour le score d'un joueur gagnant
void mettreAJourScores(Joueur *gagnant) {
    if (gagnant != NULL) {
        gagnant->score += 5; // ajouter 5 points pour le gagnant
    }
}
#include "joueur.h"

// vérifie si un joueur a gagné

