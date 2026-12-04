#ifndef INTERFACE_H
#define INTERFACE_H
#include "year_data.h"
#include "crash_data.h"
#define SIZE_MODE 1
#define SIZE_FICHIER 2
#define SIZE_PL 256

// Fonction principale qui gère les arguments et aiguille vers le bon mode
void lancerProgramme(int argc, char* argv[]);

#endif
