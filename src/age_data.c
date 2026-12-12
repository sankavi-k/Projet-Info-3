#include "age_data.h"
#include <stdio.h>
#include <stdlib.h>
#define LARGEUR_BARRE 40
#include "couleurs.h"

Age *creerAge(int age){
    Age* nouveau = malloc(sizeof(Age));
    if(nouveau==NULL){
        printf("Erreur d'allocation memoire\n");
        return NULL;
    }
    nouveau->age = age;
    //on fait deux boucles for car c'est un tableau stats[GENRE][TYPE_USAGER]
    for(int g = 0; g < 2; g++){
        for(int t = 0; t < 3; t++){
            nouveau->stats[g][t] = 0;
        }
    }
    nouveau->suivant = NULL;
    return nouveau;
}

Age *rechercherAge(Age *tete, int age){
    Age *actuel = tete;
    while(actuel != NULL){
        if(actuel->age == age){
            return actuel;
        }
        if(actuel->age > age){
            return NULL;
        }
        actuel = actuel->suivant;
    }
    return NULL;
}

Age *ajouterAge(Age **tete, int age){
    Age *nouveau = creerAge(age);
    if(nouveau == NULL){
        return NULL;
    }
    
    //si la liste est vide ou si l'âge est inférieur à la tête, on insère au début
    if((*tete) == NULL || (*tete)->age > age){
        nouveau->suivant = *tete;
        *tete = nouveau;
        return nouveau;
    }
    //si l'âge existe déjà, on libère le nouveau et on retourne l'existant
    if((*tete)->age == age){
        free(nouveau);
        return *tete;
    }
    // Sinon, on parcourt pour insérer au bon endroit par ordre croissant
    Age *actuel = *tete;
    while(actuel->suivant != NULL && actuel->suivant->age < age){
        actuel = actuel->suivant;
    }

    if(actuel->suivant != NULL && actuel->suivant->age == age){
        free(nouveau);
        return actuel->suivant;
    }

    nouveau->suivant = actuel->suivant;
    actuel->suivant = nouveau;
    return nouveau;
}

void traiterAge(Age **tete, Victime *victime){
    if(tete == NULL || victime == NULL){
        return;
    }
    if(victime->age < AGE_MIN || victime->age > AGE_MAX){
        return;
    }
    //dans le CSV : 1 = homme, 2 = femme ; 1 = conducteur, 2 = passager, 3 = piéton
    if(victime->genre < 1 || victime->genre > GENRE){
        return;
    }
    if(victime->type < 1 || victime->type > TYPE){
        return;
    }
    Age *maillon = rechercherAge(*tete, victime->age);
    if(maillon == NULL){
        maillon = ajouterAge(tete, victime->age);
        if(maillon == NULL){
            return;
        }
    }

    int idcGenre = victime->genre - 1;
    int idcType = victime->type - 1;
    maillon->stats[idcGenre][idcType]++;
}

void afficherPyramide(Age *tete, int mode, int filtreGenre, int filtreType){
    char *genres[GENRE] = {"Hommes", "Femmes"};
    char *types[TYPE] = {"Conducteurs", "Passagers", "Pietons"};

    if(mode < 1 || mode > 3 || filtreGenre < 0 || filtreGenre > GENRE ||
       filtreType < 0 || filtreType > TYPE){
        printf("Mode ou filtre invalide\n");
        return;
    }

    // Filtre à 0 = toutes les valeurs de la catégorie
    int debutGenre = 0, finGenre = GENRE;
    int debutType = 0, finType = TYPE;

    if(filtreGenre != 0){
        debutGenre = filtreGenre - 1;
        finGenre = debutGenre + 1;
    }
    if(filtreType != 0){
        debutType = filtreType - 1;
        finType = debutType + 1;
    }

    //calcul du total filtré et du maximum affiché pour régler la taille des barres
    long total = 0;
    long maximum = 0;

    for(Age *a = tete; a != NULL; a = a->suivant){
        if(mode == 1){
            for(int g = debutGenre; g < finGenre; g++){
                long somme = 0;
                for(int t = debutType; t < finType; t++){
                    somme += a->stats[g][t];
                }
                total += somme;
                if(somme > maximum){
                    maximum = somme;
                }
            }
        }
        else if(mode == 2){
            for(int t = debutType; t < finType; t++){
                long somme = 0;
                for(int g = debutGenre; g < finGenre; g++){
                    somme += a->stats[g][t];
                }
                total += somme;
                if(somme > maximum){
                    maximum = somme;
                }
            }
        }
        else{ //mode == 3, groupe filtré global par âge
            long somme = 0;
            for(int g = debutGenre; g < finGenre; g++){
                for(int t = debutType; t < finType; t++){
                    somme += a->stats[g][t];
                }
            }
            total += somme;
            if(somme > maximum){
                maximum = somme;
            }
        }
    }

    if(total == 0){
        printf("Il n'y a aucune victime pour cette selection\n");
        return;
    }

    // 2. En-tête de la pyramide
    printf(BLEU"\nPyramide des ages"RESET);
    if(mode == 1){
        printf(BLEU" par genre"RESET);
    }
    else if(mode == 2){
        printf(BLEU" par type d'usager"RESET);
    }
    if(filtreGenre != 0){
        printf(" | %s", genres[debutGenre]);
    }
    if(filtreType != 0){
        printf(" | %s", types[debutType]);
    }
    printf("\nPourcentages calcules sur %ld victimes selectionnees.\n", total);

    //3. Affichage âge par âge
    for(Age *a = tete; a != NULL; a = a->suivant){
        long totalAge = 0;
        for(int g = debutGenre; g < finGenre; g++){
            for(int t = debutType; t < finType; t++){
                totalAge += a->stats[g][t];
            }
        }
        if(totalAge == 0){
            continue;
        }

        printf(VERT"\n%d ans\n"RESET, a->age);

        if(mode == 1){
            for(int g = debutGenre; g < finGenre; g++){
                long effectif = 0;
                for(int t = debutType; t < finType; t++){
                    effectif += a->stats[g][t];
                }
                double pourcentage = 100.0 * effectif / total;
                int etoiles = (int)((double)effectif * LARGEUR_BARRE / maximum + 0.5);
                if(effectif > 0 && etoiles == 0){
                    etoiles = 1;
                }
                printf("  %-12s %6.2f %% | ", genres[g], pourcentage);
                for(int j = 0; j < etoiles; j++){
                    printf("*");
                }
                printf("\n");
            }
        }
        else if(mode == 2){
            for(int t = debutType; t < finType; t++){
                long effectif = 0;
                for(int g = debutGenre; g < finGenre; g++){
                    effectif += a->stats[g][t];
                }
                double pourcentage = 100.0 * effectif / total;
                int etoiles = (int)((double)effectif * LARGEUR_BARRE / maximum + 0.5);
                if(effectif > 0 && etoiles == 0){
                    etoiles = 1;
                }
                printf("  %-12s %6.2f %% | ", types[t], pourcentage);
                for(int j = 0; j < etoiles; j++){
                    printf("*");
                }
                printf("\n");
            }
        }
        else{ // mode == 3
            double pourcentage = 100.0 * totalAge / total;
            int etoiles = (double)totalAge * LARGEUR_BARRE / maximum + 0.5;
            if(totalAge > 0 && etoiles == 0){
                etoiles = 1;
            }
            printf("  %s %.2f %% | ", "Selection", pourcentage);
            for(int j = 0; j < etoiles; j++){
                printf("*");
            }
            printf("\n");
        }
    }
}

void menuAgeData(Age *tete){
    int mode;
    int filtreGenre;
    int filtreType;
    int lecture;
    int caractere;
    if(tete == NULL){
        printf("Aucune donnee d'age a afficher\n");
        return;
    }
    do{
        printf("\n--- Pyramide des ages ---\n");
        printf("1. Afficher par genre\n");
        printf("2. Afficher par type d'usager\n");
        printf("3. Afficher la repartition des ages pour un groupe filtre\n");
        printf("0. Quitter\n");
        printf("Votre choix : ");

        lecture = scanf("%d", &mode);
        if(lecture == EOF){
            return;
        }
        if(lecture != 1){
            //retirer la saisie incorrecte avant de redemander le choix
            while ((caractere = getchar()) != '\n' && caractere != EOF){
            }
            mode = -1;
        }

        if(mode == 0){
            return; // on revient au programme principal, qui libere la liste (exit(6) l'en empechait)
        }
        if(mode < 1 || mode > 3){
            printf("Choisissez un mode entre 0 et 3.\n");
            continue;
        }

        //le 0 permet de garder tous les genres
        do{
            printf("Genre (0 = tous, 1 = homme, 2 = femme) : ");
            lecture = scanf("%d", &filtreGenre);
            if(lecture == EOF){
                return;
            }
            if(lecture != 1){
                while((caractere = getchar()) != '\n' && caractere != EOF){
                }
                filtreGenre = -1;
            }
            if(filtreGenre < 0 || filtreGenre > GENRE){
                printf("Choisissez un genre entre 0 et %d.\n", GENRE);
            }
        }while(filtreGenre < 0 || filtreGenre > GENRE);

        //le 0 permet de garder tous les types d'usagers
        do{
            printf("Type (0 = tous, 1 = conducteur, 2 = passager, 3 = pieton) : ");
            lecture = scanf("%d", &filtreType);
            if(lecture == EOF){
                return; // exit(4) empechait la liberation de la memoire
            }
            if(lecture != 1){
                while((caractere = getchar()) != '\n' && caractere != EOF){
                }
                filtreType = -1;
            }
            if(filtreType < 0 || filtreType > TYPE){
                printf("Choisissez un type entre 0 et %d.\n", TYPE);
            }
        }while(filtreType < 0 || filtreType > TYPE);

        afficherPyramide(tete, mode, filtreGenre, filtreType);
    }while(mode != 0);
}

void libererListeAge(Age *tete){
    while(tete != NULL){
        // Garder l'adresse du maillon suivant avant de libérer le maillon actuel.
        Age *suivant = tete->suivant;
        free(tete);
        tete = suivant;
    }
}