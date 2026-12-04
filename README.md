# Projet Crash Tech — Analyse des accidents de la route en France (2005-2024)

Programme développé en langage C dans le cadre du cursus **Pré-ING2 (CY Tech)** permettant d'analyser, filtrer et consulter des statistiques sur les accidents de la route survenus en France entre **2005 et 2024** à partir des données réelles de l'Observatoire National Interministériel de la Sécurité Routière (ONISR).

---

## 1. Prérequis et organisation des fichiers

Avant de compiler, assurez-vous de disposer des éléments suivants :
* Un compilateur C standard (`gcc`)
* L'utilitaire **`make`** (ou `mingw32-make` sous Windows)
* Un fichier de données au format **`.csv`** (colonnes séparées par des points-virgules `;`)

### Arborescence du projet
* **`include/`** (Fichiers d'en-tête)
  * `age_data.h` : Structures et prototypes pour la pyramide des âges (liste chaînée)
  * `crash_data.h` : Structures et prototypes pour la recherche d'accidents (AVL)
  * `interface.h` : Gestion des arguments et aiguillage des menus
  * `year_data.h` : Structures et prototypes pour les statistiques annuelles (tableau)
* **`src/`** (Fichiers sources)
  * `age_data.c` : Implémentation du mode `AGE_DATA`
  * `crash_data.c` : Implémentation de l'AVL et des listes chaînées véhicules/victimes
  * `interface.c` : Parsing CSV et interface utilisateur en ligne de commande
  * `main.c` : Point d'entrée du programme
  * `year_data.c` : Implémentation du mode `YEAR_DATA` et des bonus (pire/meilleure année)
* **`Makefile`** : Script de compilation automatique
* **`README.md`** : Documentation du projet

---

## 2. Instructions pour compiler le projet

La compilation est entièrement automatisée via le `Makefile` fourni à la racine du dépôt. Il compile les fichiers sources situés dans `src/` avec les options `-Wall -Wextra -std=c99 -g -Iinclude`, génère les fichiers objets dans `obj/` et crée l'exécutable `crashTech.exe` (ou `crashTech` sous Linux/macOS).

Ouvrez un terminal à la racine du dossier du projet et utilisez les commandes suivantes :

* **Compiler le projet :**
  * Sous Linux / macOS : `make`
  * Sous Windows (avec MinGW) : `mingw32-make`

* **Nettoyer les fichiers générés lors de la compilation (dossier `obj/` et exécutable) :**
  * `make clean` (ou `mingw32-make clean` sous Windows)

* **Forcer une recompilation complète depuis zéro :**
  * `make rebuild` (ou `mingw32-make rebuild` sous Windows)

* **Compilation manuelle (alternative sans `make`) :**
  * `gcc -Wall -Wextra -std=c99 -Iinclude src/*.c -o crashTech`

---

## 3. Instructions pour exécuter le programme

Le programme s'exécute en ligne de commande en lui passant **obligatoirement 2 arguments** :
1. Le **mode de traitement** souhaité (`YEAR_DATA`, `AGE_DATA` ou `CRASH_DATA`)
2. Le **chemin vers le fichier de données `.csv`**

### Syntaxe générale
* Sous Linux / macOS : `./crashTech <MODE> <fichier.csv>`
* Sous Windows (Invite de commandes / PowerShell) : `crashTech.exe <MODE> <fichier.csv>`

### Exemples de commandes d'exécution
* **Lancer l'analyse par année :** `./crashTech YEAR_DATA data.csv`
* **Lancer la pyramide des âges :** `./crashTech AGE_DATA data.csv`
* **Lancer la recherche d'accidents par AVL :** `./crashTech CRASH_DATA data.csv`

---

## 4. Guide d'utilisation des 3 modes

### Mode 1 : `YEAR_DATA` (Statistiques par année via tableau statique)
* **Fonctionnement :** Charge les données dans un tableau statique de 20 cases couvrant les années **2005 à 2024**.
* **Utilisation :**
  1. Entrez une année comprise entre `2005` et `2024` lorsque le menu vous le demande.
  2. Le programme affiche le nombre total d'accidents ainsi que le détail par gravité (indemnes, tués, blessés graves, blessés légers).
  3. Vous pouvez consulter autant d'années que vous le souhaitez. Entrez `0` pour quitter le programme.
* **Bonus intégrés :** Possibilité d'afficher la pire et la meilleure année en termes de nombre d'accidents.

### Mode 2 : `AGE_DATA` (Pyramide des âges via liste chaînée)
* **Fonctionnement :** Construit une liste chaînée triée par ordre croissant d'âge (`0` à `120` ans), où chaque maillon stocke les statistiques croisées par genre et par type d'usager.
* **Utilisation :**
  1. **Option `1` :** Affiche la répartition complète pour tous les âges, tous genres et tous types d'usagers confondus.
  2. **Option `2` :** Permet d'appliquer des filtres ciblés :
     * Filtre de genre : `0` (Tous), `1` (Homme), `2` (Femme)
     * Filtre de type d'usager : `0` (Tous), `1` (Conducteur), `2` (Passager), `3` (Piéton)
  3. **Option `0` :** Quitte le programme et libère la liste chaînée.

### Mode 3 : `CRASH_DATA` (Recherche d'un accident précis via arbre AVL)
* **Fonctionnement :** Stocke tous les accidents dans un arbre binaire de recherche équilibré (AVL) trié par `(année, collision_id)`. Chaque nœud d'accident pointe vers une liste chaînée de véhicules impliqués, qui pointe elle-même vers la liste chaînée de ses victimes.
* **Utilisation :**
  1. Saisissez l'**année** de l'accident recherché (ex. `2005`), ou `0` pour quitter.
  2. Saisissez le **numéro de collision (`collision_id`)** (ex. `1` pour `00000001`).
  3. Le programme affiche chaque véhicule impliqué (`vehicle_id`), son motif de trajet (`purpose`), ainsi que l'âge, le genre et la gravité de blessure de chaque victime associée. Si l'accident n'existe pas, un message l'indique explicitement.

---

## 5. Format du fichier CSV et gestion des erreurs

* **Structure attendue :** Le fichier CSV doit contenir une ligne d'en-tête suivie des enregistrements au format :
  `year;collision_id;vehicle_id;location;user_type;severity;gender;birth_year;purpose`
* **Robustesse et mémoire :** En cas d'arguments manquants, de mode invalide, de fichier introuvable ou d'année hors intervalle `[2005-2024]`, le programme s'arrête avec un message d'erreur explicite. Toutes les allocations dynamiques sont libérées avant la fin normale du programme.

---

## 6. Auteurs

Projet réalisé en trinôme — **CY Tech Pré-ING2 (2026-2027)**
* Membre 1 : Module `YEAR_DATA` & `Makefile`
* Membre 2 : Module `AGE_DATA`
* Membre 3 : Module `CRASH_DATA` (AVL) & `interface`
```[cite: 1, 2, 3, 4, 5, 6, 7, 8]
