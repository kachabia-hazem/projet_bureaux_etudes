#ifndef MOTEUR_MOTUS_H
#define MOTEUR_MOTUS_H

#include "../../models/motus.h"

int charger_dictionnaire(Dictionnaire *dico, int langue);
const char *piocher_mot(const Dictionnaire *dico, int longueur_souhaitee);
void initialiser_partie(PartieMotus *partie, const char *mot_cible, int max_tentatives, int mode, int langue, int duree_chrono);
void evaluer_proposition(PartieMotus *partie, int ligne, const char *proposition);
int est_mot_valide_format(const char *proposition, int longueur);
int est_partie_gagnee(const PartieMotus *partie);
int calculer_score_partie(const PartieMotus *partie, int temps_restant_sec);
void nettoyer_buffer_stdin(void);

#endif
