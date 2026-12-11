#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include "crash_data.h"
#include "couleurs.h"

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
    fprintf(stderr, "Identifiant vehicule invalide\n"); // affiche un message d'erreur à la sortie (terminal)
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

pAvl creerNoeudAvl(long long cle){
    pAvl nv = malloc(sizeof(Avl));
    if(nv==NULL){
        exit(1);
    }
    nv->collision_annee=cle;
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
	if(a == NULL){
        return NULL;
    }
    if(a->equilibre >= 2){ // Sous-arbre droit plus profond
        if(a->fd->equilibre >= 0){
          return RotationGauche(a);
        }
        else{
          return DoubleRotationGauche(a);
        }
    }
    else if(a->equilibre <= -2){ // Sous-arbre gauche plus profond
        if(a->fg->equilibre <= 0){
          return RotationDroite(a);
        }
        else{
          return DoubleRotationDroite(a);
        }
    }
    return a;
}

// permet d'ouvrir le fichier et transmettre 
pAvl lecture_fichier(const char* nomFichier){
	
	FILE* fichier = NULL;
	fichier = fopen(nomFichier,"r");
	if(fichier==NULL){
		printf("Ouverture du fichier impossible");
		printf("code d'erreur = %d \n", errno );
		printf("Message d'erreur = %s \n", strerror(errno) );
		exit(1);
	}
	
	char entete[100]; // enlève la première ligne du fichier
    if(fgets(entete, 100, fichier)==NULL){
		printf("erreur:fichier vide");
		fclose(fichier);
		exit(1);
	}

	pAvl a = constructionAVL(fichier);
	
	fclose(fichier);
	
	return a;
	
}


// sauvegarde des 9 informations
int lireligneCSV(FILE* f, LigneCSV* ligne){
	int nombre_information=fscanf(f,"%d;%d;%29[^;];%d;%d;%d;%d;%d;%d", &ligne->annee, &ligne->collision_id, ligne->vehicule_id, &ligne->position, &ligne->type, &ligne->gravite, &ligne->genre, &ligne->date_naissance, &ligne->cause);
	return nombre_information;
}

// met les informations dans l'avl
pAvl traiter_Victime(pAvl a, LigneCSV ligne){
	long long cle;
	cle = ligne.annee * 100000000LL + ligne.collision_id;
	
	// accident
	pAvl avl = rechercheAccident(a, cle);
	if(avl==NULL){
		int h=0;
		a=ajouterAccident(a, cle, &h);
		avl=rechercheAccident(a, cle);
	}
	
	// vehicule
	Vehicule* v=rechercherVehicule(avl->vehicule, ligne.vehicule_id);
	if(v==NULL){
		v=creerVehicule(ligne.vehicule_id, ligne.cause);
		ajouterVehiculeAccident(avl,v);
	}
	else if(v->cause<=0 && ligne.cause>0){
		v->cause=ligne.cause;
	}
	
	// victime
	
	int age=-1;
	if(ligne.date_naissance>0 && ligne.date_naissance <= ligne.annee){
		age=ligne.annee-ligne.date_naissance;
	}
	Victime* victime=creerVictime(age,ligne.genre, ligne.type, ligne.gravite);
	ajouterVictimeVehicule(v, victime);
	return a;
}

// boucle pour faire tout le fichier et ensuite retourne l'avl
pAvl constructionAVL(FILE* f){
	pAvl a= NULL;
	LigneCSV ligne;
	int information;
	while( (information=lireligneCSV(f, &ligne)) == 9 ){
		a=traiter_Victime(a, ligne);
	}
	if(information != EOF || ferror(f)){
        fprintf(stderr, "Erreur de la lecture du fichier\n");
        libererAvl(a);
        fclose(f);
        exit(1);
    }
	return a;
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
pAvl ajouterAccident(pAvl a, long long cle, int *h){
	if(a==NULL){
		*h=1;
		return creerNoeudAvl(cle);
	}
	else if(cle < a->collision_annee){
		a->fg=ajouterAccident(a->fg, cle, h);
		*h=-*h;
	}
	else if(cle > a->collision_annee){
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

pAvl rechercheAccident(pAvl a, long long cle){
    if(a == NULL){
        return NULL;
    }

    else if(cle == a->collision_annee){ // pareil=trouvé donc retourne adresse
        return a;
    }

    else if(cle < a->collision_annee){ // premier inferieur à deuxième donc chercher dans sous arbre gauche
        return rechercheAccident(a->fg, cle);
    }

    else{
        return rechercheAccident(a->fd, cle); // permier superieur à deuxième donc cherche dans sous arbre droit
    }
}

Vehicule* rechercherVehicule(Vehicule* v, const char* identifiant_vehicule){
	while(v!=NULL){
		if(strcmp(identifiant_vehicule, v->vehicule_id)==0){ // si identifiant du vehicuel trouvé et de celui cherché même
			return v;
		}
		v=v->suivant; // sinon passer au véhicule suivant de la liste chaînée
	} return NULL;
}

// affichage des informations

void afficherDonnees(pAvl a){

	if(a==NULL){
		printf("Accident non trouvé\n");
		return;
	}

	printf(BLEU"ACCIDENT %lld\n"RESET, a->collision_annee);
    printf(" \n");

	Vehicule* v=a->vehicule;
	while(v!=NULL){
		printf(VERT"Identifiant du vehicule : %s\n"RESET, v->vehicule_id);
		printf(VERT"Type de trajet : "RESET);
        switch(v->cause){
            case -1:
            case 0:
                printf("Non renseigne\n");
                break;
            case 1:
                printf("Domicile - travail\n");
                break;
            case 2:
                printf("Domicile - ecole\n");
                break;
            case 3:
                printf("Courses\n");
                break;
            case 4:
                printf("Deplacement professionnel\n");
                break;
            case 5:
                printf("Loisirs\n");
                break;
            default:
                printf("Autres\n");
                break;
        }
		printf(" \n");
		Victime* vict=v->victime;
        int count=1;
		while(vict!=NULL){

            printf(VERT"Victime %d :\n"RESET, count);
            
            printf(VERT" Age : "RESET);
			if(vict->age < 0){
                printf("Non renseigne\n");
            }
            else{
                printf("%d ans\n", vict->age);
            }
            printf(VERT" Genre : "RESET);
            if(vict->genre == 1){
                printf("Masculin\n");
            }
            else if(vict->genre == 2){
                printf("Feminin\n");
            }
            else{
                printf("Autre\n");
            }

			printf(VERT" Type : "RESET);
            switch(vict->type){
                case 1:
                    printf("Conducteur\n");
                    break;
                case 2:
                    printf("Passager\n");
                    break;
                case 3:
                    printf("Pieton\n");
                    break;
                default:
                    printf("Inconnu\n");
                    break;
            }
			printf(VERT" Gravite : "RESET);
            switch(vict->gravite){
                case 1:
                    printf("Indemne\n" );
                    break;
                case 2:
                    printf("Tue\n" );
                    break;
                case 3:
                    printf("Blesse grave\n" );
                    break;
                case 4:
                    printf("Blesse leger\n" );
                    break;
                default:
                    printf("Non renseignee\n");
                    break;
            }
			printf(" \n");
            count ++;
			vict=vict->suivant;
		}
		v=v->suivant;
	}
}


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
