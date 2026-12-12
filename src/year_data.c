#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "year_data.h" 
#include "couleurs.h"

//initialiser un tableau de 20 cases
void initialiserAnnees(StatAnnee tab[]){
    for(int i = 0; i < NB_ANNEES; i++){
        tab[i].annee = ANNEE_DEBUT + i;
        tab[i].nbAccidents = 0;
        tab[i].nbIndemnes = 0;
        tab[i].nbMorts = 0;
        tab[i].nbBlessesGraves = 0;
        tab[i].nbBlessesLegers = 0;
        tab[i].vus = NULL;
    }
}

void traiterAnnee(StatAnnee tab[], Enregistrement d){
    int indice = d.annee2 - ANNEE_DEBUT;
    if(indice < 0 || indice >= NB_ANNEES){
        printf("Erreur : Annee hors intervalle (2005-2024) detectee\n");
        libererAnnees(tab); //on free tab[i].vus car echouer
        exit(3);
    }
    if(d.collision_id < 0 || d.collision_id >= ID_COLLISION_MAX){
        printf("Erreur : collision_id invalide (entre 0 et %d attendu)\n", ID_COLLISION_MAX - 1);
        libererAnnees(tab);
        exit(3);
    }
    //une ligne du CSV = une victime, un accident apparait donc sur plusieurs lignes
    //pour chaque annee, vus[id] vaut 1 si l'accident numero id a deja ete compte
    if(tab[indice].vus == NULL){
        tab[indice].vus = calloc(ID_COLLISION_MAX, sizeof(int)); //met toutes les cases a 0
        if(tab[indice].vus == NULL){
            printf("Erreur : allocation memoire impossible\n");
            libererAnnees(tab);
            exit(1);
        }
    }
    if(tab[indice].vus[d.collision_id] == 0){
        tab[indice].vus[d.collision_id] = 1;
        tab[indice].nbAccidents++;
    }
    switch(d.gravite){
        case 1:
            tab[indice].nbIndemnes++;
            break;
        case 2:
            tab[indice].nbMorts++;
            break;
        case 3:
            tab[indice].nbBlessesGraves++;
            break;
        case 4:
            tab[indice].nbBlessesLegers++;
            break;
        default:
            break;
    }
}

void afficherAnnee(StatAnnee tab[], int anneeChoisie){
    int indice = anneeChoisie - ANNEE_DEBUT;
    if(indice < 0 || indice >= NB_ANNEES){
        printf("Annee invalide\n");
        return;
    }
    printf(BLEU"\n=========== STATISTIQUES %d ===========\n"RESET, anneeChoisie);
    printf("Nombre d'accidents : %d\n", tab[indice].nbAccidents);
    printf("Nombre d'indemnes : %d\n", tab[indice].nbIndemnes);
    printf("Nombre de morts : %d\n", tab[indice].nbMorts);
    printf("Blesses graves : %d\n", tab[indice].nbBlessesGraves);
    printf("Blesses legers : %d\n", tab[indice].nbBlessesLegers);
    printf(BLEU"=======================================\n\n"RESET);
}

// lit un nombre au clavier
// retourne -1 si la saisie n'est pas un nombre, et 0 (= quitter) si on ne peut plus rien lire
int lireNombre(){
    int nombre;
    int c;
    int lecture = scanf("%d", &nombre);
    if(lecture == EOF){
        return 0;
    }
    if(lecture != 1){
        nombre = -1;
    }
    while((c = getchar()) != '\n' && c != EOF); // Vider le buffer
    return nombre;
}

void consulterAnnee(StatAnnee tab[]){
    int annee = -1;
    while(annee != 0){
        printf("Choisissez une annee entre 2005 et 2024 (0 pour revenir au menu) :\n");
        printf("Votre choix : ");
        annee = lireNombre();
        if(annee != 0){
            if(annee < ANNEE_DEBUT || annee > ANNEE_FIN){
                printf("Choix invalide\n");
            } else {
                afficherAnnee(tab, annee);
            }
        }
    }
}

void menuYearData(StatAnnee tab[]){
    int choix = -1;
    while(choix != 0){
        printf("\n--- MENU YEAR_DATA ---\n");
        printf("1. Consulter les donnees d'une annee\n");
        printf("2. Voir la pire et la meilleure annee\n");
        printf("0. Quitter\n");
        printf("Votre choix : ");
        choix = lireNombre();
        if(choix == 1){
            consulterAnnee(tab);
        }
        else if(choix == 2){
            pireAnnee(tab);
            meilleurAnnee(tab);
        }
        else if(choix == 0){
            printf("Fermeture du menu\n");
        }
        else{
            printf("Choix invalide\n");
        }
    }
}

//bonus
void pireAnnee(StatAnnee tab[]){
    int pire = 0;
    for(int i = 1; i < NB_ANNEES; i++){
        if(tab[i].nbAccidents > tab[pire].nbAccidents){
            pire = i;
        }
    }
    printf(ROUGE"\n--- PIRE ANNEE (Plus d'accidents) ---\n"RESET);
    printf("Annee : %d\n", tab[pire].annee);
    printf("Nombre d'accidents : %d\n", tab[pire].nbAccidents);
    printf("Nombre de morts : %d\n", tab[pire].nbMorts);
    printf("-------------------------------------------\n\n");
}

void meilleurAnnee(StatAnnee tab[]){
    int meilleur = -1;
    for(int i = 0; i < NB_ANNEES; i++){
        if(tab[i].nbAccidents == 0){
            continue; //annee absente du fichier (on l'ignore)
        }
        if((meilleur == -1) || (tab[i].nbAccidents < tab[meilleur].nbAccidents)){
            meilleur = i;
        }
    }
    if(meilleur == -1){
        printf("Aucune donnee\n");
        return;
    }
    printf(VERT"\n--- MEILLEURE ANNEE (Moins d'accidents) ---\n"RESET);
    printf("Annee : %d\n", tab[meilleur].annee);
    printf("Nombre d'accidents : %d\n", tab[meilleur].nbAccidents);
    printf("Nombre de morts : %d\n", tab[meilleur].nbMorts);
    printf("-------------------------------------------\n\n");
}

//libere les tableaux "vus"
void libererAnnees(StatAnnee tab[]){
    for(int i = 0; i < NB_ANNEES; i++){
        free(tab[i].vus);
    }
}