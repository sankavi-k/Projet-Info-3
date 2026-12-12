#ifndef INTERFACE_H
#define INTERFACE_H
#include "year_data.h"
#include "crash_data.h"
#define SIZE_MODE 1
#define SIZE_FICHIER 2
#define SIZE_PL 256

void sauterEntete(FILE* f);
void executerModeYearData(FILE* f);
void executerModeAgeData(FILE* f);
void executerModeCrashData(char* nomFichier);
//fonction principale qui gère les arguments et mene vers le bon mode
void lancerProgramme(int argc, char* argv[]);
#endif