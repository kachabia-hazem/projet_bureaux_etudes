#include "ctrl_scores.h"
#include "../../services/gestion_comptes/gestion_comptes.h"
#include "../../views/Vue_scores/vue_scores.h"

void ctrl_lancer_scores(Compte comptes[], int nb_comptes, Compte *actif) {
    trier_comptes_par_score(comptes, nb_comptes);
    afficher_vue_scores(comptes, nb_comptes, actif);
}
