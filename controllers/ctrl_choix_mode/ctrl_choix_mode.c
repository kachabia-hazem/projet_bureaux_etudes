#include <stdio.h>
#include "ctrl_choix_mode.h"
#include "../../views/Vue_choix_mode/vue_choix_mode.h"
#include "../ctrl_jeu/ctrl_jeu.h"

void ctrl_lancer_choix_mode(Compte *actif, Compte comptes[], int nb_comptes) {
    int choix = vue_choix_mode_afficher();
    if (choix >= 1 && choix <= 5) {
        ctrl_lancer_partie(actif, comptes, nb_comptes, choix);
    } else if (choix == 0) {
        printf("Retour au menu precedent.\n");
    } else {
        printf("Choix invalide.\n");
    }
}
