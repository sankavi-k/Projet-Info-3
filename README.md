# Projet Crash Tech — Analyse des accidents de la route en France (2005-2024)

Ce programme est développé en langage C dans le cadre du cursus **Pré-ING2 (CY Tech)** permettant d'analyser, filtrer et consulter des statistiques sur les accidents de la route survenus en France entre **2005 et 2024** à partir des données réelles de l'ONISR.

---

## Prérequis

* Un compilateur C standard (`gcc`)
* L'utilitaire `make` (ou `mingw32-make` sous Windows)
* Un fichier de données au format `.csv` structuré avec des points-virgules (`;`) contenant les 9 colonnes attendues :
  `year;collision_id;vehicle_id;location;user_type;severity;gender;birth_year;purpose`

---

## Compilation

Le projet dispose d'un `Makefile` permettant d'automatiser la compilation et le nettoyage des fichiers générés.

* **Compiler le programme :**
  ```bash
  make

Nettoyer les fichiers objets et l'exécutable :

Bash
make clean
Recompiler intégralement le projet :

Bash
make rebuild
La compilation génère l'exécutable crashTech (ou crashTech.exe sous Windows) à la racine du projet.

Exécution et utilisation
Le programme s'exécute en ligne de commande en précisant obligatoirement deux arguments : le mode de traitement souhaité et le chemin vers le fichier de données .csv.

Bash
./crashTech <MODE> <chemin_vers_fichier.csv>
Les 3 modes disponibles :
YEAR_DATA (Statistiques par année)

Bash
./crashTech YEAR_DATA data.csv
Stocke les données dans un tableau statique de 20 cases (années 2005 à 2024).

Permet de consulter via un menu interactif le nombre total d'accidents ainsi que la répartition par gravité (indemnes, tués, blessés graves, blessés légers) pour une année donnée, ainsi que la pire et la meilleure année.

AGE_DATA (Pyramide des âges)

Bash
./crashTech AGE_DATA data.csv
Utilise une liste chaînée triée par âge pour calculer les statistiques des victimes.

Permet d'afficher la répartition par âge selon le genre (Hommes / Femmes) et le type d'usager (Conducteur, Passager, Piéton), avec la possibilité d'appliquer des filtres ciblés.

CRASH_DATA (Recherche d'un accident précis)

Bash
./crashTech CRASH_DATA data.csv
Charge l'ensemble des accidents dans un arbre AVL équilibré (trié par année et numéro de collision collision_id) pour une recherche rapide.

Chaque nœud d'accident contient une liste chaînée des véhicules impliqués (et leur type de trajet), chacun pointant vers la liste chaînée de ses victimes (âge, genre, gravité).

Architecture du projet
Plaintext
projet_accident/
├── include/
│   ├── age_data.h      # Structures et prototypes pour la pyramide des âges (liste chaînée)
│   ├── crash_data.h    # Structures et prototypes pour la recherche d'accidents (AVL)
│   ├── interface.h     # Gestion des arguments et aiguillage des menus
│   └── year_data.h     # Structures et prototypes pour les statistiques annuelles (tableau)
├── src/
│   ├── age_data.c      # Implémentation du mode AGE_DATA
│   ├── crash_data.c    # Implémentation de l'AVL et des listes chaînées véhicules/victimes
│   ├── interface.c     # Parsing CSV et interface utilisateur en ligne de commande
│   ├── main.c          # Point d'entrée du programme
│   └── year_data.c     # Implémentation du mode YEAR_DATA et des bonus (pire/meilleure année)
├── Makefile            # Script de compilation automatique
└── README.md           # Documentation du projet
Auteurs
Projet réalisé en trinôme — CY Tech Pré-ING2 (2026-2027)
