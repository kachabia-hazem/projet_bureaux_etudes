#include <stdio.h>
#include <string.h>
#include <time.h>
#include "ctrl_jeu.h"
#include "../../models/motus.h"
#include "../../services/moteur_motus/moteur_motus.h"
#include "../../services/gestion_comptes/gestion_comptes.h"
#include "../../services/gestion_audio/gestion_audio.h"
#include "../../views/Vue_jeu/vue_jeu.h"

void ctrl_lancer_partie(Compte *actif, Compte comptes[], int nb_comptes, int mode) {
    Dictionnaire dico;
    charger_dictionnaire(&dico, actif->langue);

    char mot_cible[MOTUS_MAX_LONGUEUR] = "MOTUS";
    int max_essais = 6;
    int duree_chrono = 0;

    if (mode == MODE_CLASSIQUE) {
        strcpy(mot_cible, piocher_mot(&dico, 6));
        max_essais = 6;
    } else if (mode == MODE_CHRONO) {
        strcpy(mot_cible, piocher_mot(&dico, 6));
        max_essais = 6;
        duree_chrono = actif->chrono_reference > 0 ? actif->chrono_reference : 60;
    } else if (mode == MODE_NORMAL) {
        strcpy(mot_cible, piocher_mot(&dico, 0));
        max_essais = 7;
    } else if (mode == MODE_DUEL) {
        demander_mot_duel(mot_cible, sizeof(mot_cible));
        max_essais = 6;
    } else if (mode == MODE_PERSO) {
        int lg = 6;
        demander_config_perso(&lg, &max_essais);
        strcpy(mot_cible, piocher_mot(&dico, lg));
    }

    PartieMotus partie;
    initialiser_partie(&partie, mot_cible, max_essais, mode, actif->langue, duree_chrono);

    time_t debut = time(NULL);
    int gagne = 0;
    int temps_ecoule = 0;

    while (partie.tentative_courante < partie.max_tentatives) {
        if (mode == MODE_CHRONO) {
            temps_ecoule = (int)(time(NULL) - debut);
            if (temps_ecoule >= partie.duree_chrono_sec) {
                printf("\nTemps ecoule !\n");
                break;
            }
            printf("\nTemps restant : %ds\n", partie.duree_chrono_sec - temps_ecoule);
        }

        afficher_grille_motus(&partie);

        char proposition[MOTUS_MAX_LONGUEUR];
        demander_proposition_mot(proposition, sizeof(proposition), partie.longueur,
                                 partie.tentative_courante + 1, partie.max_tentatives);

        if (!est_mot_valide_format(proposition, partie.longueur)) {
            printf("Mot invalide : %d lettres alphabetiques attendues.\n", partie.longueur);
            continue;
        }

        evaluer_proposition(&partie, partie.tentative_courante, proposition);
        partie.tentative_courante++;

        if (est_partie_gagnee(&partie)) {
            gagne = 1;
            jouer_effet_audio(actif->audio_active, "VICTOIRE");
            break;
        } else {
            jouer_effet_audio(actif->audio_active, "ESSAI");
        }
    }

    temps_ecoule = (int)(time(NULL) - debut);
    int temps_restant = (mode == MODE_CHRONO && partie.duree_chrono_sec > temps_ecoule)
                            ? (partie.duree_chrono_sec - temps_ecoule)
                            : 0;
    int score = calculer_score_partie(&partie, temps_restant);

    afficher_grille_motus(&partie);
    afficher_fin_partie(&partie, gagne, score, temps_ecoule);

    mettre_a_jour_meilleur_score(actif, score);
    sauvegarder_tous_comptes(comptes, nb_comptes);
}
