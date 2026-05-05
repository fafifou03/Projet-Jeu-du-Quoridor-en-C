#include "sauvegarde.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// sauvegarde l'état actuel de la partie dans un fichier spécifique
int sauvegarderPartie(char plateau[TAILLE][TAILLE], Joueur joueurs[], int nombreJoueurs, int murVertical[N][N - 1], int murHorizontal[N - 1][N]) {
    // générer un nom de fichier unique pour la sauvegarde
    char nomFichier[50];
    time_t maintenant = time(NULL);
    struct tm *tempsLocal = localtime(&maintenant);
    if (!tempsLocal) {
        printf("Erreur : Impossible d'obtenir l'heure actuelle pour générer un nom de fichier.\n");
        return 0;
    }
    strftime(nomFichier, sizeof(nomFichier), "partie_%Y%m%d%H%M%S.dat", tempsLocal);

    // ouvrir le fichier de sauvegarde
    FILE *fichier = fopen(nomFichier, "wb");
    if (!fichier) {
        perror("Erreur : Impossible de créer le fichier de sauvegarde");
        return 0;
    }

    // écrire les données dans le fichier de sauvegarde
    if (fwrite(&nombreJoueurs, sizeof(int), 1, fichier) != 1) {
        perror("Erreur : Échec lors de l'écriture du nombre de joueurs");
        fclose(fichier);
        return 0;
    }

    if (fwrite(plateau, sizeof(char), TAILLE * TAILLE, fichier) != TAILLE * TAILLE) {
        perror("Erreur : Échec lors de l'écriture du plateau");
        fclose(fichier);
        return 0;
    }

    if (fwrite(joueurs, sizeof(Joueur), (size_t)nombreJoueurs, fichier) != (size_t)nombreJoueurs) {
        perror("Erreur : Échec lors de l'écriture des données des joueurs");
        fclose(fichier);
        return 0;
    }

    if (fwrite(murVertical, sizeof(int), N * (N - 1), fichier) != N * (N - 1)) {
        perror("Erreur : Échec lors de l'écriture des murs verticaux");
        fclose(fichier);
        return 0;
    }

    if (fwrite(murHorizontal, sizeof(int), (N - 1) * N, fichier) != (N - 1) * N) {
        perror("Erreur : Échec lors de l'écriture des murs horizontaux");
        fclose(fichier);
        return 0;
    }

    fclose(fichier);

    // ajouter une entrée dans le fichier d'index
    FILE *index = fopen(FICHIER_INDEX, "a");
    if (!index) {
        perror("Erreur : Impossible d'ouvrir le fichier d'index");
        return 0;
    }

    fprintf(index, "%s Sauvegardé le %02d/%02d/%04d à %02d:%02d\n",
            nomFichier,
            tempsLocal->tm_mday,
            tempsLocal->tm_mon + 1,
            tempsLocal->tm_year + 1900,
            tempsLocal->tm_hour,
            tempsLocal->tm_min);

    fclose(index);

    printf("Partie sauvegardée avec succès dans %s.\n", nomFichier);
    return 1;
}


// charger une partie à partir d'un fichier
int chargerPartie(char *nomFichier, char plateau[TAILLE][TAILLE], Joueur joueurs[], int *nombreJoueurs, int murVertical[N][N - 1], int murHorizontal[N - 1][N]) {
    FILE *fichier = fopen(nomFichier, "rb");
    if (!fichier) {
        printf("Erreur : Impossible de charger la partie depuis %s.\n", nomFichier);
        return 0;
    }

    if (fread(nombreJoueurs, sizeof(int), 1, fichier) != 1) {
        printf("Erreur : Impossible de lire le nombre de joueurs.\n");
        fclose(fichier);
        return 0;
    }

    if (*nombreJoueurs < 2 || *nombreJoueurs > 4) {
        printf("Erreur : Nombre de joueurs invalide (%d).\n", *nombreJoueurs);
        fclose(fichier);
        return 0;
    }

    if (fread(plateau, sizeof(char), TAILLE * TAILLE, fichier) != TAILLE * TAILLE) {
        printf("Erreur : Impossible de lire le plateau.\n");
        fclose(fichier);
        return 0;
    }

    if (fread(joueurs, sizeof(Joueur), (size_t)*nombreJoueurs, fichier) != (size_t)*nombreJoueurs) {
        printf("Erreur : Impossible de lire les données des joueurs.\n");
        fclose(fichier);
        return 0;
    }

    for (int i = 0; i < *nombreJoueurs; i++) {
        if (joueurs[i].x < 0 || joueurs[i].x >= TAILLE || joueurs[i].y < 0 || joueurs[i].y >= TAILLE) {
            printf("Erreur : Position invalide pour le joueur %s (x=%d, y=%d).\n", joueurs[i].nom, joueurs[i].x, joueurs[i].y);
            fclose(fichier);
            return 0;
        }
    }

    if (fread(murVertical, sizeof(int), N * (N - 1), fichier) != N * (N - 1)) {
        printf("Erreur : Impossible de lire les murs verticaux.\n");
        fclose(fichier);
        return 0;
    }

    if (fread(murHorizontal, sizeof(int), (N - 1) * N, fichier) != (N - 1) * N) {
        printf("Erreur : Impossible de lire les murs horizontaux.\n");
        fclose(fichier);
        return 0;
    }

    fclose(fichier);

    printf("Partie chargée avec succès depuis %s.\n", nomFichier);
    return 1;
}



// afficher toutes les sauvegardes disponibles
void afficherSauvegardesDisponibles() {
    FILE *index = fopen(FICHIER_INDEX, "r");
    if (!index) {
        printf("Erreur : Aucune sauvegarde trouvée. Assurez-vous d'avoir sauvegardé une partie.\n");
        return;
    }

    char ligne[256];
    int sauvegardesTrouvees = 0;

    printf("Sauvegardes disponibles :\n");
    while (fgets(ligne, sizeof(ligne), index)) {
        printf("%s", ligne);
        sauvegardesTrouvees = 1;
    }

    if (!sauvegardesTrouvees) {
        printf("Aucune sauvegarde disponible.\n");
    }

    fclose(index);
}

int chargerPartieDepuisIndex(char plateau[TAILLE][TAILLE], Joueur joueurs[], int *nombreJoueurs,
                             int murVertical[N][N - 1], int murHorizontal[N - 1][N]) {
    FILE *index = fopen(FICHIER_INDEX, "r");
    if (!index) {
        printf("Erreur : Aucun fichier d'index trouvé. Sauvegardez une partie d'abord.\n");
        return 0;
    }

    // afficher les sauvegardes disponibles
    char ligne[256];
    char nomFichier[50];
    int sauvegardesTrouvees = 0;

    printf("Sauvegardes disponibles :\n");
    while (fgets(ligne, sizeof(ligne), index)) {
        printf("%s", ligne);
        sauvegardesTrouvees = 1;
    }
    fclose(index);

    if (!sauvegardesTrouvees) {
        printf("Aucune sauvegarde disponible.\n");
        return 0;
    }

    // demander le fichier à charger
    printf("\nEntrez le nom du fichier à charger : ");
    scanf("%s", nomFichier);

    return chargerPartie(nomFichier, plateau, joueurs, nombreJoueurs, murVertical, murHorizontal);
}


void supprimerToutesLesParties() {
    FILE *index = fopen(FICHIER_INDEX, "r");
    if (!index) {
        printf("Aucune sauvegarde à supprimer. Fichier d'index introuvable.\n");
        return;
    }

    char ligne[256];
    char nomFichier[50];
    int suppressionReussie = 0;

    // lire chaque ligne et extraire uniquement le nom du fichier
    while (fgets(ligne, sizeof(ligne), index)) {
        if (sscanf(ligne, "%s ", nomFichier) == 1) { // extraire le nom du fichier
            if (remove(nomFichier) == 0) {
                printf("Fichier supprimé : %s\n", nomFichier);
                suppressionReussie = 1;
            } else {
                printf("Erreur lors de la suppression de %s\n", nomFichier);
            }
        }
    }

    fclose(index);

    // supprimer le fichier d'index après avoir traité tous les fichiers
    if (suppressionReussie && remove(FICHIER_INDEX) == 0) {
        printf("Fichier d'index supprimé : %s\n", FICHIER_INDEX);
    } else {
        printf("Erreur lors de la suppression du fichier d'index ou aucun fichier supprimé.\n");
    }

    printf("Toutes les parties ont été supprimées.\n");
}

