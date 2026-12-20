#include <stdio.h>
#include "vue_creation_compte.h"
#include "../../services/moteur_motus/moteur_motus.h"

#define CYAN   "\033[1;36m"
#define RESET  "\033[0m"

void demande_pseudo_pour_creation_compte(char pseudo[], int taille_max) {
    printf(CYAN "\n=========================================\n" RESET);
    printf(CYAN "        CREATION D'UN COMPTE             \n" RESET);
    printf(CYAN "=========================================\n\n" RESET);
    printf("Entrez votre nom de joueur : ");
    if (scanf("%31s", pseudo) != 1) {
        pseudo[0] = '\0';
    }
    (void)taille_max;
    nettoyer_buffer_stdin();
}
