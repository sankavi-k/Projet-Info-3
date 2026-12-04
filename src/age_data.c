#include "age_data.h"
#include <stdio.h>
#include <stdlib.h>

Age *creerAge(int age){
    Age* nouveau = malloc(sizeof(Age));
    if(nouveau==NULL){
        printf("Erreur d'allocation mémoire");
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
    Age* actuel = tete;
    while(actuel!=NULL){
        if(actuel->age == age){
            return actuel;
        }
        //car liste tjr tirée par ordre croissant(18, 19, 20,...)//
        if(actuel->age > age){
            return NULL;
        }
    }
    return NULL;
}

Age *ajouterAge(Age **tete, int age){
    Age *nouveau = creerAge(age);
    if(nouveau == NULL){
        return NULL;
    }
    
    // Si la liste est vide ou si l'âge est inférieur à la tête, on insère au début
    if((*tete) == NULL || (*tete)->age > age){
        nouveau->suivant = *tete;
        *tete = nouveau;
        return nouveau;
    }
    
    // Si l'âge existe déjà, on libère le nouveau et on retourne l'existant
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
    if((*tete)->age < AGE_MIN || (*tete)->age > AGE_MAX){
        return;
    }
    if(victime->genre < IDC_HOMME || victime->genre > IDC_FEMME){
        return;
    }
    if(victime->type < IDC_CONDUCTEUR || victime->type > IDC_PIETON){
        return;
    }
    Age *Maillon = rechercherAge(*tete, victime->age);
    if(Maillon == NULL){
        Maillon = ajouterAge(tete, victime->age);
        if(Maillon == NULL){
            return;
        }
    }
    int genreIndice = victime->genre - 1; // Convertir le genre en index (0 pour Homme, 1 pour Femme)
    int typeIndice = victime->type - 1; // Convertir le type en index (0 pour Conducteur, 1 pour Passager, 2 pour Piéton)
    Maillon->stats[genreIndice][typeIndice]++;
}

void afficherPyramide(Age *tete, int mode, int filtreGenre, int filtreType){
    char *genres[GENRE] = {"Hommes", "Femmes"};
    char *types[TYPE] = {"Conducteurs", "Passagers", "Piétons"};
    if (mode < 1 || mode > 3 || filtreGenre < 0 || filtreGenre > GENRE ||
        filtreType < 0 || filtreType > TYPE) {
        printf("Mode ou filtre invalide.\n");
        return;
    }

    // Un filtre à 0 inclut toutes les catégories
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

    // Le pourcentage se calcule sur les victimes qui passent les filtres
    int total = 0;
    for(Age *a = tete; a != NULL; a = a->suivant){
        for(int g = debutGenre; g < finGenre; g++){
            for(int t = debutType; t < finType; t++){
                total += a->stats[g][t];
            }
        }
    }

    if(total == 0){
        printf("Aucune victime pour cette sélection.\n");
        return;
    }

    printf("\nPyramide des âges");
    if(mode == 1){
        printf(" par genre");
        //Mode 1 : afficher une ligne par genre pour cet âge. Exemple : hommes de 20 ans, puis femmes de 20 ans
    }     
    else if(mode == 2){
        printf(" par type d'usager");
        //Mode 2 : afficher une ligne par type d'usager pour cet âge Exemple : conducteurs, passagers et piétons de 20 ans
    }
    if(filtreGenre != 0){
        printf(" | %s", genres[debutGenre]);
    }
    if(filtreType != 0){
        printf(" | %s", types[debutType]);
    }
    printf("\nUne étoile représente environ 2 %% des victimes sélectionnées.\n");
    for(Age *a = tete; a != NULL; a = a->suivant){
        long parGenre[GENRE] = {0};
        long parType[TYPE] = {0};
        long totalAge = 0;

        for(int g = debutGenre; g < finGenre; g++){
            for(int t = debutType; t < finType; t++){
                parGenre[g] += a->stats[g][t];
                parType[t] += a->stats[g][t];
                totalAge += a->stats[g][t];
            }
        }

        if(totalAge == 0){
            continue;
        }

        printf("\n%d ans\n", a->age);

        // Mode 3 : on garde les victimes qui correspondent aux filtres choisis. Pour chaque âge, on affiche le pourcentage de ces victimes qui ont cet âge 
        int debut = 0, fin = 1;
        if(mode == 1){
            debut = debutGenre;
            fin = finGenre;
        }
        else if(mode == 2){
            debut = debutType;
            fin = finType;
        }

        for(int i = debut; i < fin; i++){
            char *nom = malloc(sizeof(char));
            if(nom == NULL){
                exit(7);
            }
            nom = "Sélection";
            int effectif = totalAge;
            if(mode == 1){
                nom = genres[i];
                effectif = parGenre[i];
            }
            else if(mode == 2){
                nom = types[i];
                effectif = parType[i];
            }
            double pourcentage = 100.0 * effectif / total;
            int etoiles = (int)(pourcentage / 2.0 + 0.5);

            printf("  %-12s %6.2f %% | ", nom, pourcentage);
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
        printf("Aucune donnée d'âge à afficher.\n");
        return;
    }

    do{
        printf("\n--- Pyramide des âges ---\n");
        printf("1. Afficher par genre\n");
        printf("2. Afficher par type d'usager\n");
        printf("3. Afficher la répartition des âges pour un groupe filtré\n");
        printf("0. Revenir au menu principal\n");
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
            exit(6);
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
            printf("Type (0 = tous, 1 = conducteur, 2 = passager, 3 = piéton) : ");
            lecture = scanf("%d", &filtreType);
            if(lecture == EOF){
                exit(4);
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
