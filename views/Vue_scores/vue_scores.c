#include <stdio.h>
#include <string.h>
#include "vue_scores.h"
#include "../../services/moteur_motus/moteur_motus.h"

#define CYAN   "\033[1;36m"
#define VERT   "\033[1;32m"
#define RESET  "\033[0m"

void afficher_vue_scores(Compte comptes[], int nb_comptes, Compte *actif) {
    for (int i = 0; i < 20; i++) printf("\n");

    printf(CYAN "=========================================\n" RESET);
    printf(CYAN "            MEILLEURS SCORES             \n" RESET);
    printf(CYAN "=========================================\n\n" RESET);
    printf("   Rang   Pseudo              Score\n");
    printf("   ----   ------------------  -----\n");

    for (int i = 0; i < nb_comptes; i++) {
        int est_actif = (actif && strcmp(comptes[i].pseudo, actif->pseudo) == 0);
        if (est_actif) {
            printf(VERT " > %-4d   %-18s  %d (Vous)\n" RESET, i + 1, comptes[i].pseudo, comptes[i].meilleur_score);
        } else {
            printf("   %-4d   %-18s  %d\n", i + 1, comptes[i].pseudo, comptes[i].meilleur_score);
        }
    }

    printf("\n" CYAN "=========================================\n" RESET);
    printf("Appuyez sur Entree pour revenir...");
    getchar();
}
