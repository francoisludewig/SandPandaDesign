# SandPandaDesign — annexe technique

Ce document décrit l'architecture de SandPandaDesign, les fichiers qu'il lit et écrit, et les calculs
qu'il effectue (branche `master`). Pour une présentation générale, voir le [README](../README.md).

## Architecture

Le code suit une organisation de type modèle – présentateur – vue :

```
main.cpp, mainwindow.*       fenêtre principale et onglets
Model/                       objets du dispositif et calculs
  plan, disk, cone, elbow, cuboid   parois (un cuboid regroupe 4 à 6 plans)
  lattice, granule                  ensembles de grains et grains
  importedgranule                   grains importés d'un Start_stop (lecture seule)
  setup                             contact, gravité, temps ; calcul du pas de temps
  linkedcells                       domaine et taille des cellules liées
  velocity                          vitesses sinusoïdales A0 + A1 sin(ωt + φ)
Presenter/                   liaison entre les objets et les formulaires
Widgets/                     formulaires (tableaux des parois et des grains, réglages),
                             vue OpenGL, aperçu animé, sauvegarde / export
Repository/
  containerrepository        contient tout le dispositif ; export et import
  jsonserializer             sauvegarde et chargement du projet (JSON)
  sphererepository           lecture de fichiers de grains
deploy/                      lanceur .desktop et icône pour l'installation Linux
```

`ContainerRepository` est un singleton qui contient l'ensemble du dispositif : parois, ensembles de
grains, réglages et cellules liées.

## Fichiers

| Action | Fichiers |
|---|---|
| **Save / Load** | un fichier JSON : parois, ensembles de grains, réglages |
| **Export** | `data.txt`, `container.txt`, `grain.txt` dans le dossier choisi (le dossier `Export/` de la simulation) |
| **Import Start_stop** | lit `Start_stop/` d'une simulation : `container.txt`, `data.txt`, `grain.txt`, et s'ils existent `particle.txt`, `hollowBall.txt` |
| **Export Start_stop** | réécrit un dossier complet à partir de l'état importé et modifié |

Le format des fichiers `Export/` est décrit dans
[l'annexe technique de SandPanda](https://github.com/francoisludewig/SandPanda/blob/master/docs/TECHNIQUE.md).

> **Attention** : SandPanda exige aussi `particleSpecies.txt`, `particle.txt` et `hollowBall.txt`, que
> l'export n'écrit pas. Sans body ni sphère creuse, il suffit de les créer avec `0` comme contenu :
> `for f in particleSpecies particle hollowBall; do echo 0 > Export/$f.txt; done`

## Calculs

### Pas de temps

Bouton **Compute Timestep**, avec m la masse du plus petit grain, k la raideur normale et e la
restitution :

dt = √(π² m / k + m (ln e)² / k) / 100

c'est-à-dire environ 1/100 de la durée d'un contact entre deux grains de masse m.

### Rayons des grains

| Mode | Tirage |
|---|---|
| Uniforme | r uniforme entre r0 et r1 |
| Loi normale (*dist*) | r = r0 + r1 · z, z gaussien centré réduit (Box–Muller), tronqué à r0 ± 3 r1 |
| Fixe | r1 = 0 en loi normale : tous les grains ont le rayon r0 |

### Placement des grains

Un ensemble de grains est lié à une boîte ou à un cône. Son repère local suit celui de la paroi.
- **Réseau** : grille cubique de pas 2 r_max, remplie couche par couche.
- **Aléatoire** : position tirée au hasard dans le volume, rejetée si le grain chevauche un grain déjà
  placé. Un contrôle refuse le tirage si les grains occupent plus de 40 % du volume.
- **Cône** : le placement se fait dans le carré inscrit dans le plus petit des deux disques.
  La [PR #2](https://github.com/francoisludewig/SandPandaDesign/pull/2) remplace ce carré par un
  placement qui suit le rayon à chaque hauteur.

### Cellules liées

À l'export, le domaine des cellules liées est calculé pour englober toutes les parois sur la durée de la
simulation, en tenant compte de leur mouvement. Il est ensuite élargi du plus grand rayon de grain
R_max. La taille des cellules est au moins égale à 2,01 R_max, puis ajustée pour que le domaine
contienne un nombre entier de cellules.

## Limites connues

- L'export n'écrit pas `particleSpecies.txt`, `particle.txt` ni `hollowBall.txt` (voir plus haut).
- Les tirages aléatoires utilisent `rand()`, qui ne fournit que 10 000 valeurs distinctes par axe
  (corrigé dans la PR #2 pour les positions).
- La branche par défaut du dépôt (`main`) ne contient pas le code : il est sur `master`.
- Sous Windows, le projet attend jsoncpp dans un dossier `3rdparties` situé trois niveaux au-dessus
  du projet.
