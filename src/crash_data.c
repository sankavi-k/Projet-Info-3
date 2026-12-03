#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "crash_data.h"

// permet de créer victime, véhicule et noeud

Victime* creerVictime(int a, int b, int c, int d){
  
  Victime* nouveau=malloc(sizeof(Victime));
  
  if ( nouveau == NULL ){
    exit(1);
  }
  
  nouveau->age=a;
  nouveau->genre=b;
  nouveau->type=c;
  nouveau->gravite=d;
  nouveau->suivant=NULL;
  
  return nouveau;
}

Vehicule* creerVehicule(const char* veh_id, int cause){
  if(veh_id == NULL || strlen(veh_id) >= SIZE){
    fprintf(stderr, "Identifiant vehicule invalide\n");
    exit(1);
  }	
  Vehicule* nouveau = malloc(sizeof(Vehicule));
  
  if(nouveau==NULL){
    exit(1);
  }
  
  strcpy(nouveau->vehicule_id, veh_id);
  nouveau->cause=cause;
  nouveau->victime=NULL;
  nouveau->suivant=NULL;
  
  return nouveau;
}

pAvl creerNoeudAvl(const char* cle){
	if(cle == NULL || strlen(cle) >= SIZE){
        fprintf(stderr, "Cle accident invalide\n");
        exit(1);
    }
    pAvl nv = malloc(sizeof(Avl));
    if(nv==NULL){
        exit(1);
    }
    strcpy(nv->collision, cle);
    nv->vehicule=NULL;
    nv->equilibre=0;
    nv->fg=NULL;
    nv->fd=NULL;
    return nv;
}

// équilibrage de l'avl 

int max(int a, int b){
    if(a>b){
        return a;
    }
    return b;
}

int min(int a, int b){
    if(a<b){
        return a;
    }
    return b;
}

int minn(int a, int b, int c){
    int min = a;
    if(a <= b){
        min = a;
    }
    else{
        min = b;
    }
    if(min > c){
        min = c;
    }
    return min;
}

int maxx(int a, int b, int c){
    int max = a;
    if(a >= b){
        max = a;
    }
    else{
        max = b;
    }
    if(max < c){
        max = c;
    }
    return max;
}

pAvl RotationGauche(pAvl a){
  if(a==NULL){
    exit(1);
  }
  pAvl pivot = a->fd;
  a->fd = pivot->fg;
  pivot->fg = a;
  int eq_a = a->equilibre;
  int eq_p = pivot->equilibre;
  a->equilibre = eq_a - max(eq_p, 0) - 1;
  pivot->equilibre = minn(eq_a - 2, eq_a + eq_p -2, eq_p -1);
  a = pivot;
  return a;
}

pAvl RotationDroite(pAvl a){
    if(a == NULL){
        exit(1);
    }
    pAvl pivot = a->fg;
    a->fg = pivot->fd;
    pivot->fd = a;
    int eq_a = a->equilibre;
    int eq_p = pivot->equilibre;
    a->equilibre = eq_a - min(eq_p, 0) + 1;
    pivot->equilibre = maxx(eq_a + 2, eq_a + eq_p + 2, eq_p + 1);
    a = pivot;
    return a;
}

pAvl DoubleRotationGauche(pAvl a){
  if(a == NULL){
      exit(1);
  }
  a->fd = RotationDroite(a->fd);
  return RotationGauche(a);
}

pAvl DoubleRotationDroite(pAvl a){
  if(a == NULL){
      exit(1);
  }
  a->fg = RotationGauche(a->fg);
  return RotationDroite(a);
}

pAvl equilibrerAVL(pAvl a){
    if(a->equilibre >= 2){ // Sous-arbre droit plus profond
        if(a->fd->equilibre >= 0){
          return rotationGauche(a);
        }
        else{
          return doubleRotationGauche(a);
        }
    }
    else if(a->equilibre <= -2){ // Sous-arbre gauche plus profond
        if(a->fg->equilibre <= 0){
          return rotationDroite(a);
        }
        else{
          return doubleRotationDroite(a);
        }
    }
    return a;
}

// ajouter les données fichiers dans l'arbre 
int lireligneCSV(File* f, LigneCSV* ligne){
	int nombre_information=fscanf(f,"%d;%d;%d;%d;%d;%d;%d;%d;%d", &ligne->annee, &ligne->collision_id, &ligne->vehicule_id, &ligne->position, &ligne->type, &ligne->genre, &ligne->date_naissance, &ligne->cause);
	return nombre_information;
}

pAvl lireFichierCSV(char chemin_fichier[]){
	boucle jusqu'à la fin
	// ouvrir le fichier
	// fonction de construction de l'avl
	// lire le fichier et prendre les 9 informations d'une ligne
	// rechercher accident : si y a ok sinon créer et ajouter
	// rechercher véhicule : si y a ok sinon créer et ajouter
	// créer ajouter victime
	// fermer le fichier contenant les informations et retrourner l'avl créer
}

void ajouterVictimeVehicule(Vehicule* v, Victime* vic){
    if((v!=NULL) && (vic!=NULL)){
        vic->suivant = v->victime;
        v->victime = vic;
    }
}

void ajouterVehiculeAccident(pAvl a, Vehicule* v){
	if( (a!=NULL) && ( v!=NULL)){
		v->suivant = a->vehicule;
		a->vehicule = v;
	}
}
pAvl ajouterAccident(pAvl a, const char* cle, int *h){
	if(a==NULL){
		*h=1;
		return creerNoeudAvl(cle);
	}
	else if(strcmp(cle, a->collision) < 0){
		a->fg=ajouterAccident(a->fg, cle, h);
		*h=-*h;
	}
	else if(strcmp(cle, a->collision) > 0){
		a->fd=ajouterAccident(a->fd, cle, h);
	}
	else{
		*h=0;
		return a;
	}
	if(*h!=0){
		a->equilibre=a->equilibre+*h;
		a=equilibrerAVL(a);
		if(a->equilibre==0){
			*h=0;
		}
		else{
			*h=1;
		}
	}
	return a;
}
	


// rechercher accident avec identifiant donnée par l'utilisateur 

pAvl rechercheAccident(pAvl a, const char* cle){
    if(a == NULL){
        return NULL;
    }

    else if(strcmp(cle, a->collision) == 0){ // pareil=trouvé donc retourne adresse
        return a;
    }

    else if(strcmp(cle, a->collision) < 0){ // premier inferieur à deuxième donc chercher dans sous arbre gauche
        return rechercheAccident(a->fg, cle);
    }

    else{
        return rechercheAccident(a->fd, cle); // permier superieur à deuxième donc cherche dans sous arbre droit
    }
}

Vehicule* rechercherVehicule(Vehicule* v, const char* identifiant_vehicule){
	while(v!=NULL){
		if(strcmp(identifiant_vehicule, v->vehicule)==0){ // si identifiant du vehicuel trouvé et de celui cherché même
			return v;
		}
		v=v->suivant; // sinon passer au véhicule suivant de la liste chaînée
	} return NULL;
}

// affichage des informations

void afficherDonnees(pAVl a){}


// libérer la mémoire

void libererAvl(pAvl a){
    if(a!=NULL){
        libererAvl(a->fg);
        libererAvl(a->fd);
        Vehicule* veh = a->vehicule;
        while(veh!=NULL){
            Vehicule* tempV = veh;
            Victime* vic = veh->victime;
            while(vic!=NULL){
                Victime* tempVic = vic;
                vic = vic->suivant;
                free(tempVic);
            }
            veh = veh->suivant;
            free(tempV);
        }
        free(a);
    }
}

// menu 
