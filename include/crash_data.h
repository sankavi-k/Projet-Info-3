#ifndef CRASH_DATA_H
#define CRASH_DATA_H
#define SIZE 30

// liste chaînée des victimes 
typedef struct Victime{ 
  int age;
  int genre;
  int type;
  int gravite;
  struct Victime* suivant;
}Victime;

// liste chaînée des véhicules
typedef struct Vehicule{ 
  int vehicule_id;
  int cause;
  Victime* victime;
  struct Vehicule* suivant;
}Vehicule;

// représente les accidents du tableau = noeud de l'avl
typedef struct Avl{ 
  int collision_annee;
  Vehicule* vehicule;
  int equilibre;
  struct Avl* fg
  struct Avl* fd;
}Avl, * pAvl;

typedef struct {
    int annee;
    int collision_id;
    int vehicule_id;
    int position;
    int type;
    int gravite;
    int genre;
    int naissance;
    int cause;
} LigneCSV;

// permet de créer victime, véhicule et noeud
Victime* creerVictime(int a, int b, int c, int d);
Vehicule* creerVehicule(const char* veh_id, int cause);
pAvl creerNoeudAvl(const char* cle);

// équilibrage de l'avl 
int max(int a, int b);
int min(int a, int b);
int minn(int a, int b, int c);
int maxx(int a, int b, int c)
pAvl RotationGauche(pAvl a);
pAvl RotationDroite(pAvl a);
pAvl DoubleRotationGauche(pAvl a);
pAvl DoubleRotationDroite(pAvl a);
pAvl equilibrerAvl(pAvl a);

// ajouter les données fichiers dans l'arbre 
-----------------------------------pAvl lireFichierCSV(char chemin_fichier);
void ajouterVictimeVehicule(Vehicule* v, Victime* vic);
void ajouterVehiculeAccident(pAvl a, Vehicule* v);
pAvl* ajouterAccident(pAvl a, int *h);

// rechercher accident avec identifiant donnée par l'utilisateur 
pAvl rechercheAccident( pAvl a, const char* cle );
Vehicule* rechercherVehicule(Vehicule* v, const char* cle);

// affichage des informations
-----------------------------------void afficherDonnees(pAVl a);

// libérer la mémoire
void libererAvl(pAvl a);

-----------------------------------// main à mettre après dans le main 

