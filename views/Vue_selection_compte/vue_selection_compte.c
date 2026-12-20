#include <stdio.h>
#include "vue_selection_compte.h"
#include "../../services/moteur_motus/moteur_motus.h"

#define CYAN   "\033[1;36m"
#define JAUNE  "\033[1;33m"
#define VERT   "\033[1;32m"
#define ROUGE  "\033[1;31m"
#define RESET  "\033[0m"

int afficher_vue_selection_compte(Compte comptes[], int nb_comptes) {
    int choix = 0;
    for (int i = 0; i < 20; i++) printf("\n");

    printf(CYAN "==============================================\n" RESET);
    printf(CYAN "              CHOIX DU COMPTE                 \n" RESET);
    printf(CYAN "==============================================\n\n" RESET);

    for (int i = 0; i < nb_comptes; i++) {
        printf(JAUNE " %d. " RESET "%s (Record: %d)\n", i + 1, comptes[i].pseudo, comptes[i].meilleur_score);
    }

    printf("\n" VERT " %d. " RESET "Creer un nouveau compte\n", nb_comptes + 1);
    printf(VERT " %d. " RESET "Connexion en tant qu'invite\n", nb_comptes + 2);
    printf("\n" ROUGE " 0. " RESET "Quitter\n\n");
    printf(CYAN "==============================================\n" RESET);
    printf("Veuillez entrer votre choix : ");

    if (scanf("%d", &choix) != 1) {
        nettoyer_buffer_stdin();
        return -1;
    }
    nettoyer_buffer_stdin();
    return choix;
}
