#include <stdio.h>
#include <stdlib.h>
#include "menu.h"
#include "joueur.h"
#include "plateau.h"
#include "deroulementJeu.h"
#include "sauvegarde.h"
#include "mur.h"
// fonction pour afficher le menu principal


void lancerMenuPrincipal() {
    int choix;
    char plateau[TAILLE][TAILLE];
    Joueur joueurs[4];
    int nombreJoueurs;
    
    printf("\033[1;33m");
    printf("\n              @@@@@@@@              \n");
    printf("            @@@      @@@             \n");
    printf("           @@@        @@@            \n");
    printf("           @@@        @@@           /$$$$$$                                /$$       /$$                                    \n");
    printf("            @@        @@           /$$__  $$                              |__/      | $$                                     \n");
    printf("              @@@@@@@@            | $$  \\ $$ /$$   /$$  /$$$$$$   /$$$$$$  /$$  /$$$$$$$  /$$$$$$   /$$$$$$           \n");
    printf("          @@@@@@@@@@@@@@@@        | $$  | $$| $$  | $$ /$$__  $$ /$$__  $$| $$ /$$__  $$ /$$__  $$ /$$__  $$            \n");
    printf("            @@@      @@@          | $$  | $$| $$  | $$| $$  \\ $$| $$  \\__/| $$| $$  | $$| $$  \\ $$| $$  \\__/     \n");
    printf("             @@@@@@@@@@           | $$/$$ $$| $$  | $$| $$  | $$| $$      | $$| $$  | $$| $$  | $$| $$                \n");
    printf("              @@   @@             |  $$$$$$/|  $$$$$$/|  $$$$$$/| $$      | $$|  $$$$$$$|  $$$$$$/| $$              \n");
    printf("              @@     @@            \\____ $$$ \\______/  \\______/ |__/      |__/ \\_______/ \\______/ |__/              \n");
    printf("             @@       @@                \\__/                                                                                                            \n");
    printf("           @@@         @@@             \n");
    printf("         @@@@@@@@@@@@@@@@@@@             \n");
    printf("         @@@             @@@        \n");
    printf("         @@@@@@@@@@@@@@@@@@@        \n\n\n\n");
    printf("\033[0m");
    
    while (1) {
        printf("1 - Nouvelle partie\n");
        printf("2 - Charger une partie sauvegardée\n");
        printf("3 - Supprimer toutes les sauvegardes\n");
        printf("4 - Quitter\n");
        printf("Choisissez une option : ");
        scanf("%d", &choix);

        switch (choix) { // affichage du menu principal du jeu avec les différents onglets qu'il propose
            case 1:
                lancerJeu();
            break;
            case 2:
                if (chargerPartieDepuisIndex(plateau, joueurs, &nombreJoueurs, murVertical, murHorizontal)) {
                    // valider que les joueurs ont des positions valides
                    for (int i = 0; i < nombreJoueurs; i++) {
                        if (joueurs[i].x < 0 || joueurs[i].x >= TAILLE || joueurs[i].y < 0 || joueurs[i].y >= TAILLE) {
                            printf("Erreur : Données de joueur corrompues. Impossible de charger cette partie.\n");
                            break;
                        }
                    }
                    menuInGame(plateau, joueurs, nombreJoueurs, murVertical, murHorizontal);
                } else {
                    printf("Erreur lors du chargement de la partie.\n");
                }
            break;


            case 3:
                supprimerToutesLesParties();
            break;
            case 4:
                printf("Au revoir !\n");
            return;
            default:
                printf("Option invalide. Réessayez.\n");
        }
    }
}
