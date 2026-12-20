#include <stdio.h>
#include <string.h>
#include "vue_jeu.h"
#include "../../services/moteur_motus/moteur_motus.h"

#define VERT_BG   "\033[42;30m"
#define JAUNE_BG  "\033[43;30m"
#define GRIS_BG   "\033[100;97m"
#define RESET     "\033[0m"

void afficher_grille_motus(const PartieMotus *partie) {
    printf("\n--- GRILLE MOTUS (%d lettres) ---\n", partie->longueur);
    for (int l = 0; l < partie->max_tentatives; l++) {
        printf("Essai %2d : ", l + 1);
        for (int c = 0; c < partie->longueur; c++) {
            char ch = partie->grille[l][c];
            if (ch == '\0') ch = '.';
            EtatLettre et = partie->etats[l][c];
            if (et == ETAT_BIEN_PLACE) {
                printf(VERT_BG " %c " RESET " ", ch);
            } else if (et == ETAT_MAL_PLACE) {
                printf(JAUNE_BG " %c " RESET " ", ch);
            } else if (et == ETAT_ABSENT) {
                printf(GRIS_BG " %c " RESET " ", ch);
            } else {
                printf(" %c  ", ch);
            }
        }
        printf("\n");
    }
    printf("Legende: " VERT_BG " A " RESET " Bien place | " JAUNE_BG " B " RESET " Mal place | " GRIS_BG " C " RESET " Absent\n");
}

void demander_proposition_mot(char *buffer, int taille_buffer, int longueur_attendue, int essai_num, int max_essais) {
    printf("[%d/%d] Entrez un mot de %d lettres : ", essai_num, max_essais, longueur_attendue);
    if (scanf("%15s", buffer) != 1) {
        buffer[0] = '\0';
    }
    (void)taille_buffer;
    nettoyer_buffer_stdin();
}

void demander_mot_duel(char *buffer, int taille_buffer) {
    printf("Joueur 2 - Entrez le mot secret (5 a 10 lettres) : ");
    if (scanf("%15s", buffer) != 1) {
        buffer[0] = '\0';
    }
    (void)taille_buffer;
    nettoyer_buffer_stdin();
    for (int i = 0; i < 35; i++) printf("\n");
}

void demander_config_perso(int *longueur, int *max_essais) {
    printf("Longueur du mot (4 a 10) : ");
    if (scanf("%d", longueur) != 1) *longueur = 6;
    nettoyer_buffer_stdin();
    printf("Nombre de tentatives (4 a 10) : ");
    if (scanf("%d", max_essais) != 1) *max_essais = 6;
    nettoyer_buffer_stdin();
    if (*longueur < 4) *longueur = 4;
    if (*longueur > 10) *longueur = 10;
    if (*max_essais < 4) *max_essais = 4;
    if (*max_essais > 10) *max_essais = 10;
}

void afficher_fin_partie(const PartieMotus *partie, int gagne, int score, int temps_ecoule_sec) {
    printf("\n=========================================\n");
    if (gagne) {
        printf("VICTOIRE ! Mot trouve : %s\n", partie->mot_cible);
    } else {
        printf("DEFAITE ! Le mot etait : %s\n", partie->mot_cible);
    }
    printf("Score obtenu : %d | Temps ecoule : %ds\n", score, temps_ecoule_sec);
    printf("=========================================\n");
    printf("Appuyez sur Entree pour continuer...");
    getchar();
}
