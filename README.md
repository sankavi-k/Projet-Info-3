# Projet Crash Tech — Analyse des accidents de la route en France (2005-2024)

Ce programme est développé en langage C dans le cadre du cursus **Pré-ING2 (CY Tech)** permettant d'analyser, filtrer et consulter des statistiques sur les accidents corporels de la circulation routière survenus en France entre **2005 et 2024** à partir des données réelles de l'ONISR.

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
