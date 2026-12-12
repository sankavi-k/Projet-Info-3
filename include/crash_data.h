#ifndef CRASH_DATA_H
#define CRASH_DATA_H
#define SIZE 4 // identifiant de vehicule : 3 caracteres + '\0'
#define SIZE_CARAC 100
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// liste chaînée des victimes 
typedef struct Victime{ 
  signed char age;     // signed char = 1 octet (-1 si l'age est inconnu) : on economise la memoire
  signed char genre;
  signed char type;
  signed char gravite;
  struct Victime* suivant;
}Victime;

// liste chaînée des véhicules
typedef struct Vehicule{ 
  char vehicule_id[SIZE];
  int cause;
  Victime* victime;
  struct Vehicule* suivant;
}Vehicule;

// représente les accidents du tableau = noeud de l'avl
typedef struct Avl{ 
  long long collision_annee;
  Vehicule* vehicule;
  int equilibre;
  struct Avl* fg;
  struct Avl* fd;
}Avl, * pAvl;

typedef struct{
    int annee;
    int collision_id;
    char vehicule_id[SIZE];
    int position;
    int type;
    int gravite;
    int genre;
    int date_naissance;
    int cause;
}LigneCSV;

// permet de créer victime, véhicule et noeud
Victime* creerVictime(int a, int b, int c, int d);
Vehicule* creerVehicule(char* veh_id, int cause);
pAvl creerNoeudAvl(long long cle);

// équilibrage de l'avl 
int max(int a, int b);
int min(int a, int b);
int minn(int a, int b, int c);
int maxx(int a, int b, int c);
pAvl RotationGauche(pAvl a);
pAvl RotationDroite(pAvl a);
pAvl DoubleRotationGauche(pAvl a);
pAvl DoubleRotationDroite(pAvl a);
pAvl equilibrerAVL(pAvl a);

// ajouter les données fichiers dans l'arbre 
pAvl lecture_fichier(char* nomFichier);
int lireligneCSV(FILE* f, LigneCSV* ligne);
pAvl traiter_Victime(pAvl a, LigneCSV l);
pAvl constructionAVL(FILE* f);

void ajouterVictimeVehicule(Vehicule* v, Victime* vic);
void ajouterVehiculeAccident(pAvl a, Vehicule* v);
pAvl ajouterAccident(pAvl a, long long cle, int *h);

// rechercher accident avec identifiant donnée par l'utilisateur 
pAvl rechercheAccident( pAvl a, long long cle );
Vehicule* rechercherVehicule(Vehicule* v, char* identifiant_vehicule);

// affichage des informations
void afficherDonnees(pAvl a);

// libérer la mémoire
void libererAvl(pAvl a);

#endif