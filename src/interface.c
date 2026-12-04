#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "interface.h"
#include "year_data.h"
#include "age_data.h"
#include "crash_data.h"

void lancerProgramme(int argc, char* argv[]){
    //vérification du nombre d'arguments (exécutable, mode, fichier)
    if(argc<3){
        printf("Erreur : Arguments insuffisants\n");
        printf("Utilisation : ./crashTech <MODE> <fichier.csv>\n");
        printf("Modes disponibles : YEAR_DATA, AGE_DATA, CRASH_DATA\n");
        exit(1);
    }

    char* mode = argv[SIZE_MODE];
    char* fichier = argv[SIZE_FICHIER];

    // MODE 1 : YEAR_DATA (Statistiques par année)
    if(strcmp(mode, "YEAR_DATA") == 0){
        StatAnnee tab[NB_ANNEES];
        initialiserAnnees(tab);
        FILE* f = fopen(fichier, "r");
        if(f == NULL){
            printf("Erreur : Impossible d'ouvrir le fichier CSV '%s'\n", fichier);
            exit(1);
        }

        char premiere_ligne[SIZE_PL];
        if(fgets(premiere_ligne, sizeof(premiere_ligne), f) == NULL){
            printf("Erreur : Fichier CSV vide ou illisible\n");
            fclose(f);
            exit(1);
        }

        LigneCSV l;
        while(lireligneCSV(f, &l) == 9){
            Enregistrement enr;
            enr.annee2 = l.annee;
            enr.collision_id = l.collision_id;
            enr.gravite = l.gravite;
            traiterAnnee(tab, enr);
        }
        fclose(f);

        // Lancement du menu interactif pour les années
        menuYearData(tab);
    }
    // MODE 2 : AGE_DATA (Pyramide des âges)
    // Mode AGE_DATA (Pyramide des âges)
    else if(strcmp(mode, "AGE_DATA") == 0){
        printf("Chargement de la pyramide des ages...\n");
        Age* teteAge = NULL;
        
        FILE* f = fopen(fichier, "r");
        if(f == NULL){
            printf("Erreur : Impossible d'ouvrir le fichier CSV '%s'\n", fichier);
            exit(1);
        }

        char premiere_ligne[SIZE_PL];
        if(fgets(premiere_ligne, sizeof(premiere_ligne), f) == NULL){
            printf("Erreur : Fichier CSV vide ou illisible\n");
            fclose(f);
            exit(1);
        }

        LigneCSV l;
        int compteur = 0;
        // On utilise la fonction de lecture CSV de crash_data
        while(lireligneCSV(f, &l) == 9){
            compteur++;
            if(l.date_naissance > 0){
                int ageVictime = l.annee - l.date_naissance;
                
                if(ageVictime >= AGE_MIN && ageVictime <= AGE_MAX){
                    Victime vic;
                    vic.age = ageVictime;
                    vic.genre = l.genre;
                    vic.type = l.type;
                    vic.gravite = l.gravite;
                    
                    traiterAge(&teteAge, &vic);
                }
            }
        }
        fclose(f);
        printf("Chargement termine ! %d lignes traitees.\n", compteur);

        // Lancement du menu interactif de la pyramide des âges
        menuAgeData(teteAge);

        // Libération de la mémoire de la liste chaînée à la fin
        libererListeAge(teteAge);
        printf("Fermeture du programme.\n");
    }
    // MODE 3 : CRASH_DATA (Recherche d'un accident par AVL)
    else if(strcmp(mode, "CRASH_DATA") == 0){
        printf("Chargement des donnees dans l'AVL...\n");
        pAvl racine = lecture_fichier(fichier);
        printf("Chargement termine !\n");

        int anneeRecherche = -1;
        int idRecherche = -1;

        while(anneeRecherche != 0){
            printf("\n--- RECHERCHE D'UN ACCIDENT ---\n");
            printf("Entrez l'annee (2005-2024) ou 0 pour quitter : ");
            if(scanf("%d", &anneeRecherche) != 1){
                printf("Saisie invalide.\n");
                while(getchar() != '\n');
                continue;
            }
            if(anneeRecherche == 0){
                break;
            }
            printf("Entrez le numero de collision (collision_id) : ");
            if(scanf("%d", &idRecherche) != 1){
                printf("Saisie invalide.\n");
                while(getchar() != '\n');
                continue;
            }

            // Calcul de la clé unique (année * 100000000 + collision_id)
            int cle = anneeRecherche * 100000000 + idRecherche;

            pAvl resultat = rechercheAccident(racine, cle);
            if(resultat != NULL){
                afficherDonnees(resultat);
            } else {
                printf("Aucun accident trouve pour cette annee et cet ID[cite: 6].\n");
            }
        }

        // Libération de la mémoire de l'AVL à la fin
        libererAvl(racine);
        printf("Fermeture du programme.\n");
    }
    else {
        printf("Erreur : Mode inconnu '%s'\n", mode);
        printf("Modes valides : YEAR_DATA, AGE_DATA, CRASH_DATA\n");
        exit(1);
    }
}
