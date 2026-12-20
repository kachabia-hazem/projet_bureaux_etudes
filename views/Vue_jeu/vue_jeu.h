#ifndef VUE_JEU_H
#define VUE_JEU_H

#include "../../models/motus.h"

void afficher_grille_motus(const PartieMotus *partie);
void demander_proposition_mot(char *buffer, int taille_buffer, int longueur_attendue, int essai_num, int max_essais);
void demander_mot_duel(char *buffer, int taille_buffer);
void demander_config_perso(int *longueur, int *max_essais);
void afficher_fin_partie(const PartieMotus *partie, int gagne, int score, int temps_ecoule_sec);

#endif
