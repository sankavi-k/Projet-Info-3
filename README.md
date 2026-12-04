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

---

## Format des données CSV attendues

Le programme prend en entrée un fichier `.csv` (séparateur `;`) contenant **9 colonnes** par ligne (chaque ligne représentant une personne impliquée dans un accident) :

| Colonne | Nom | Valeurs et signification |
| :--- | :--- | :--- |
| 1 | `year` | Année de l'accident (de `2005` à `2024`) |
| 2 | `collision_id` | Numéro d'identification unique de l'accident pour l'année |
| 3 | `vehicle_id` | Identifiant du véhicule impliqué (ex. `A01`, `B02`, `1`) |
| 4 | `location` | Emplacement dans le véhicule (`1` : conducteur, `2` : passager avant, `10` : piéton, autre) |
| 5 | `user_type` | Catégorie d'usager (`1` : conducteur, `2` : passager, `3` : piéton) |
| 6 | `severity` | Gravité (`1` : indemne, `2` : tué, `3` : blessé grave, `4` : blessé léger) |
| 7 | `gender` | Genre (`1` : masculin, `2` : féminin, autre si non renseigné) |
| 8 | `birth_year` | Année de naissance de la personne |
| 9 | `purpose` | Motif du trajet (`-1`/`0` : non renseigné, `1` : domicile-travail, `2` : domicile-école, `3` : courses, `4` : déplacement pro, `5` : loisirs, `6+` : autre) |

---

## Détails des menus interactifs

* **En mode `YEAR_DATA` :**
  * Saisissez une année entre **2005** et **2024** pour afficher le bilan complet (total d'accidents, indemnes, tués, blessés graves et légers).
  * Saisissez **`0`** pour quitter le programme.
* **En mode `AGE_DATA` :**
  * **Option `1` :** Affiche la pyramide des âges complète (répartition par genre et type d'usager pour chaque âge de `0` à `120` ans).
  * **Option `2` :** Permet de filtrer l'affichage par genre (`0` : Tous, `1` : Homme, `2` : Femme) et par type d'usager (`0` : Tous, `1` : Conducteur, `2` : Passager, `3` : Piéton).
  * **Option `0` :** Quitte le programme.
* **En mode `CRASH_DATA` :**
  * Entrez d'abord l'**année** de l'accident (ou `0` pour quitter), puis son **numéro de collision (`collision_id`)**.
  * Le programme affiche chaque véhicule impliqué, son motif de trajet, ainsi que la liste détaillée de toutes les victimes associées (âge, genre, gravité).

---

Projet réalisé en trinôme — CY Tech Pré-ING2 (2026-2027)
