#ifndef YEAR_DATA_H
#define YEAR_DATA_H

#define NB_ANNEES 20
#define ANNEE_DEBUT 2005
#define ANNEE_FIN 2024
#define ID_COLLISION_MAX 1000000 // les numeros de collision doivent etre plus petits que ca

// Structure pour stocker les statistiques d'une année
typedef struct{
    int annee;
    int nbAccidents;
    int nbIndemnes;
    int nbMorts;
    int nbBlessesGraves;
    int nbBlessesLegers;
    int* vus; // vus[id] = 1 si l'accident numero id a deja ete compte cette annee
} StatAnnee;

//structure pour représenter les données qu'on veut d'une ligne du CSV
typedef struct{
    int annee2;
    int collision_id;
    int gravite;
} Enregistrement;

void initialiserAnnees(StatAnnee tab[]);
void traiterAnnee(StatAnnee tab[], Enregistrement donnee);
void afficherAnnee(StatAnnee tab[], int anneeChoisie);
int lireNombre();
void consulterAnnee(StatAnnee tab[]);
void menuYearData(StatAnnee tab[]);

//bonus
void pireAnnee(StatAnnee tab[]);
void meilleurAnnee(StatAnnee tab[]);

//free tab[i].vu avec boucle
void libererAnnees(StatAnnee tab[]);

#endif