#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "interface.h"
#include "year_data.h"
#include "age_data.h"
#include "crash_data.h"
#include "couleurs.h"

void sauterEntete(FILE* f){
    if(f == NULL){
        printf("Erreur : fichier invalide\n");
        exit(1);
    }
    char pr_ligne[SIZE_PL];
    if(fgets(pr_ligne, sizeof(pr_ligne), f) == NULL){
        printf("Erreur avec le fichier CSV\n");
        fclose(f);
        exit(1);
    }
}

void executerModeYearData(FILE* f){
    StatAnnee tab[NB_ANNEES];
    initialiserAnnees(tab);
    sauterEntete(f);

    LigneCSV l;
    int information;
    int numeroLigne = 2;
    while((information = lireligneCSV(f, &l)) == 9){
        Enregistrement enr;
        enr.annee2 = l.annee;
        enr.collision_id = l.collision_id;
        enr.gravite = l.gravite;
        traiterAnnee(tab, enr);
        numeroLigne++;
    }

    if(information != EOF || ferror(f)){
        printf("Erreur : la ligne %d du fichier CSV est invalide\n", numeroLigne);
        libererAnnees(tab);
        exit(3);
    }

    menuYearData(tab);
    libererAnnees(tab);
}

void executerModeAgeData(FILE* f){
    printf("Chargement de la pyramide des ages...\n");
    Age* teteAge = NULL;
    sauterEntete(f);

    LigneCSV l;
    int information;
    int numeroLigne = 2;
    while((information = lireligneCSV(f, &l)) == 9){
        numeroLigne++;
        if(l.date_naissance > 0){
            int ageVictime = l.annee - l.date_naissance;
            if(ageVictime >= AGE_MIN && ageVictime <= AGE_MAX){
                Victime vic;
                vic.age = ageVictime;
                vic.type = l.type;
                vic.genre = l.genre;
                vic.gravite = l.gravite;
                traiterAge(&teteAge, &vic);
            }
        }
    }

    if(information != EOF || ferror(f)){
        printf("Erreur : la ligne %d du fichier CSV est invalide\n", numeroLigne);
        libererListeAge(teteAge);
        exit(3);
    }
    printf("Fin du chargement\n");

    menuAgeData(teteAge);
    libererListeAge(teteAge);
    printf("Fermeture du programme\n");
}

void executerModeCrashData(char* nomFichier){
    printf("Chargement des donnees dans l'AVL...\n");
    pAvl racine = lecture_fichier(nomFichier);
    printf("Chargement termine !\n");

    int anneeRecherche = -1;
    int idRecherche = -1;
    int c;

    while(anneeRecherche != 0){
        printf("\n--- RECHERCHE D'UN ACCIDENT ---\n");
        printf("Entrez l'annee (2005-2024) ou 0 pour quitter : ");
        int saisie = scanf("%d", &anneeRecherche);
        if(saisie == EOF){
            break;
        }
        if(saisie != 1){
            printf("Mauvaise saisie\n");
            while((c = getchar()) != '\n' && c != EOF);
            continue;
        }
        if(anneeRecherche == 0){
            break;
        }
        if(anneeRecherche < 2005 || anneeRecherche > 2024){
            printf("Annee invalide\n");
            continue;
        }

        printf("Entrez le numero de collision (collision_id) : ");
        saisie = scanf("%d", &idRecherche);
        if(saisie == EOF){
            break;
        }
        if(saisie != 1){
            printf("Mauvaise saisie\n");
            while((c = getchar()) != '\n' && c != EOF);
            continue;
        }
        if(idRecherche < 0 || idRecherche > 99999999){
            printf("Identifiant de collision invalide\n");
            continue;
        }

        long long anneeLL = anneeRecherche;
        long long cle = anneeLL * 100000000LL + idRecherche;
        pAvl resultat = rechercheAccident(racine, cle);
        if(resultat != NULL){
            afficherDonnees(resultat);
        } else {
            printf("Aucun accident trouve pour cette annee et cet ID.\n");
        }
    }

    libererAvl(racine);
    printf("Fermeture du programme.\n");
}

void lancerProgramme(int argc, char* argv[]){
    if(argc < 3){
        printf("Erreur : Pas assez d'arguments\n");
        printf("Utilisation : ./crashTech <MODE> <fichier.csv>\n");
        printf("Modes disponibles : YEAR_DATA, AGE_DATA, CRASH_DATA\n");
        exit(1);
    }

    char* mode = argv[SIZE_MODE];
    char* nomFichier = argv[SIZE_FICHIER];

    if(strcmp(mode, "YEAR_DATA") == 0){
        FILE* f = fopen(nomFichier, "r");
        if(f == NULL){
            printf("Erreur : Impossible d'ouvrir le fichier CSV au nom de %s\n", nomFichier);
            exit(1);
        }
        executerModeYearData(f);
        fclose(f);
    }
    else if(strcmp(mode, "AGE_DATA") == 0){
        FILE* f = fopen(nomFichier, "r");
        if(f == NULL){
            printf("Erreur : Impossible d'ouvrir le fichier CSV au nom de %s\n", nomFichier);
            exit(1);
        }
        executerModeAgeData(f);
        fclose(f);
    }
    else if(strcmp(mode, "CRASH_DATA") == 0){
        executerModeCrashData(nomFichier);
    }
    else {
        printf("Erreur : Mode invalide '%s'\n", mode);
        printf("Les modes possibles sont : YEAR_DATA, AGE_DATA, CRASH_DATA\n");
        exit(1);
    }
}