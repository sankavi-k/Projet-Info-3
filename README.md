# Projet-Info-3


## **Présentation du projet :**


Crash Tech est un programme développé en langage C qui permet d'analyser les données liées aux accidents de la route à partir de fichiers CSV.

Le programme propose trois modes différents : YEAR_DATA, AGE_DATA et CRASH_DATA.





## **Organisation des dossiers :**


- include : contient les fichiers d'en-tête (les fichiers .h).

- obj : contient les fichiers objets (les fichiers .o), qui est généré automatiquement avec la compilation.

- src : contient les fichiers sources (les fichiers .c)

- csv : contient des fichiers de données CSV.

- Makefile (ou sur Windows : mingw32-make) : permet d'automatiser la compilation.

- README.md : contient les instructions de compilation, d'exécution et d'utilisation du projet




## **Compilation :**

Ouvrir un terminal et déplacez-vous dans le dossier du projet :

cd chemin/Projet-Info-3

- Pour compiler le programme ( permet de générée l'executable crashTech.exe ) :

make (ou sur windows : mingw32-make)

- Pour supprimer les fichiers générés avec la compilation :

make clean (ou sur windows : mingw32-make clean)

- Pour effectuer une recompilation complète :

make rebuild (ou windows : mingw32-make rebuild )




## **Exécution :**


Le programme prend deux arguments : le mode d'utilisation ( YEAR_DATA, AGE_DATA ou CRASH_DATA ) et le chemin du fichier CSV : 

.\crashTech.exe <MODE> <fichier.csv>

Exemples : 

.\crashTech.exe YEAR_DATA csv/cy_crash_tech_small_sorted.csv

.\crashTech.exe AGE_DATA csv/cy_crash_tech_small_sorted.csv

.\crashTech.exe CRASH_DATA csv/cy_crash_tech_small_sorted.csv




## **Utilisation des modes :**


- YEAR_DATA

Ce mode permet de consulter les statistiques des accidents de la route par année.

- AGE_DATA

Ce mode permet de consulter la répartition des victimes selon leur âge à travers une pyramide des âges.

- CRASH_DATA

Ce mode permet de rechercher un accident à partir de son année et de son identifiant de collision.




## **Auteurs :**


Bouyzouran Inès

Brahimi Sarah

Kumanan Sankavi
