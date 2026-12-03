#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <"crash_data.h">

// permet de créer victime, véhicule et noeud

Victime* creerVictime(int a, int b, int c, int d){
  
  Victime* nouveau=malloc(sizeof(Victime));
  
  if ( nv == NULL ){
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
  
  Vehicule* nouveau = malloc(sizeof(Vehicule));
  
  if(nouveau==NULL){
    exit(1);
  }
  
  nouveau->vehicule_id=vehicule_id;
  nouveau->cause=cause;
  nouveau->victime=NULL;
  nouveau->suivant=NULL;
  
  return vehicule;
}

pAvl creerNoeudAvl(const char* cle){
    pAvl nv = malloc(sizeof(Avl));
    if(nv==NULL){
        exit(1);
    }
    nv->collision_id = 0;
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
  pivot->equilibre = min(eq_a - 2, eq_a + eq_p -2, eq_p -1);
  a = pivot;
  return a;
}

pAvl RotationDroite(pAvl a){
  if(a==NULL){
    exit(1);
  }
  pAvl pivot = a->fg;
  a->fg = pivot->fd;
  pivot->fd = a;
  int eq_a = a->equilibre;
  int eq_p = pivot->equilibre;
  a->equilibre = eq_a - max(eq_p, 0) - 1;
  pivot->equilibre = min(eq_a - 2, eq_a + eq_p -2, eq_p -1);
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

pAvl* equilibrerAvl(pAvl* a){
	if(a->equilibre>=2){ // pour sous arbre droit plus profond
		if(a->fd->equilibre>=0){
			return RotationGauche(a);
		}
		else{
			return DoubleRotationGauche(a);
		}
	}
	else if(a->equilibre<=-2){ // pour sous arbre gauche plus profond
		if(a->fg->equilibre<=0){
			return RotationDroite(a);
		}
		else{
			return DoubleRotationDroite(a);
		}
	}
	return a;
}

// ajouter les données fichiers dans l'arbre 
pAvl lireFichierCSV(char chemin_fichier){}

void ajouterVictimeVehicule(Vehicule* v, Victime* vic){
    if((v!=NULL) && (vic!=NULL)){
        vic->suivant = v->victime;
        v->victime = vic;
    }
}

void ajouterVehiculeAccident(pAvl a, Vehicule* v){}
pAvl* ajouterAccident(pAvl a, int *h){}



// rechercher accident avec identifiant donnée par l'utilisateur 

pAvl rechercheAccident( pAvl a, int ac){
	if(a==NULL){
		return NULL;
	}
	else if(ac==a->annee_collision){
		return a;
	}
	else if (ac<a->annee_collision){
		return recherche(a->fg, ac);
	}
	else{
		return recherche(a->fd, ac);
	}
}

Vehicule* rechercherVehicule(Vehicule* v, const char* cle){}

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
