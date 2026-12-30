# SandPandaDesign

*[English version](README.md)*

**SandPandaDesign** est l'interface graphique qui prépare les simulations
[SandPanda](https://github.com/francoisludewig/SandPanda). On y construit le container (plans, disques,
cônes, boîtes, coudes), on y place les grains et on y règle les paramètres physiques et temporels.
Une vue 3D montre le résultat. Le logiciel écrit ensuite le dossier `Export/` que SandPanda lit au
démarrage.

> SandPandaDesign fait partie d'une suite de cinq logiciels (voir [L'écosystème SandPanda](#lécosystème-sandpanda)).
> Les détails techniques sont dans l'annexe [docs/TECHNIQUE.md](docs/TECHNIQUE.md).

## Fonctionnalités

**Container**
- Plans, disques, cônes et cylindres (côté intérieur ou extérieur), coudes.
- Boîtes (*cuboids*) formées de plans, avec fond et couvercle optionnels.
- Mouvement de chaque paroi : vitesses de translation et de rotation de la forme A0 + A1 sin(ωt + φ),
  par exemple pour les secousses.

**Grains**
- Ensembles de sphères liés à une boîte ou à un cône, avec nombre de grains et masse volumique.
- Rayons fixes, répartis uniformément entre deux valeurs, ou suivant une loi normale tronquée.
- Placement sur un réseau régulier ou aléatoire, sans chevauchement.
- Vitesses initiales aléatoires de translation et de rotation.

**Paramètres**
- Modèle de contact : raideur, restitution, frottement statique et dynamique, modèle tangentiel
  statique ou dynamique.
- Gravité : direction, intensité, et rotation éventuelle de sa direction au cours du temps.
- Temps : début, durée, intervalle entre les enregistrements. Le pas de temps est calculé à partir de
  la masse du plus petit grain, de la raideur et de la restitution.
- Cellules liées (recherche des voisins) calculées automatiquement à partir du container et des grains.

**Projet et échanges**
- Sauvegarde et rechargement d'un projet (JSON).
- **Export** du dossier `Export/` pour SandPanda.
- **Import d'une simulation terminée** (`Start_stop/`) : on récupère l'état final des grains, on modifie
  le container ou les paramètres, puis on exporte un nouveau point de départ. On peut ainsi enchaîner
  un dépôt puis une série de secousses.
- Vue 3D : container plein, en fil de fer ou masqué, et aperçu du mouvement des parois.

## Compilation

Prérequis :
- Qt 6 (modules `widgets`, `openglwidgets`) avec `qmake` ;
- OpenGL, GLU, GLUT ;
- jsoncpp.

Le logiciel fonctionne sous X11 et Wayland. Exemple sous Ubuntu :

```bash
sudo apt install qt6-base-dev libgl-dev libglu1-mesa-dev freeglut3-dev libjsoncpp-dev
git clone https://github.com/francoisludewig/SandPandaDesign.git
cd SandPandaDesign
git checkout master        # le code est sur la branche master
mkdir build && cd build
qmake ../SandPandaDesign.pro
make -j
make install               # dans ~/.local : exécutable, lanceur .desktop et icône
```

Pour une installation pour tous les utilisateurs : `qmake PREFIX=/usr/local ../SandPandaDesign.pro`
puis `sudo make install`.

## Utilisation

1. **Containers** : ajouter les parois et régler leurs dimensions, positions et mouvements.
2. **Particle** : ajouter un ensemble de grains, le lier à une boîte ou à un cône, choisir le nombre,
   les rayons, la masse volumique et le placement.
3. **Setup** : régler le contact, la gravité et le temps (**Compute Timestep** propose un pas de temps).
4. **Save - Load - Export** :
   - **Save** et **Load** pour le projet ;
   - **Export** pour écrire `Export/` dans le dossier de la simulation ;
   - **Import Start_stop** et **Export Start_stop** pour repartir d'une simulation terminée.
5. Lancer la simulation : `SandPanda -d dossier_de_la_simulation/`.

## L'écosystème SandPanda

```mermaid
flowchart LR
    D["SandPandaDesign<br/>conception du dispositif"] -->|"Export/"| S["SandPanda<br/>simulation DEM"]
    Q["SandPandaScheduler<br/>file d'attente"] -->|lance| S
    S -->|"Out/"| V["SandPandaViewer<br/>visualisation"]
    S -->|"Out/"| A["SandPandaAnalytics<br/>post-traitement"]
    S -->|"Start_stop/"| D
```

| Logiciel | Rôle |
|---|---|
| **SandPandaDesign** | Interface graphique : construction du container, des grains et choix des paramètres |
| [SandPanda](https://github.com/francoisludewig/SandPanda) | Moteur de simulation DEM |
| [SandPandaScheduler](https://github.com/francoisludewig/SandPandaScheduler) | File d'attente de simulations sur un serveur de calcul |
| [SandPandaViewer](https://github.com/francoisludewig/SandPandaViewer) | Visualisation 3D, export d'images et de vidéos |
| [SandPandaAnalytics](https://github.com/francoisludewig/SandPandaAnalytics) | Post-traitement : compacité, énergie, convection |

## Développements en cours

- Placement des grains dans un cône ou un cylindre : réseau qui suit le rayon à chaque hauteur, et
  tirage aléatoire uniforme dans tout le volume disponible —
  [PR #2](https://github.com/francoisludewig/SandPandaDesign/pull/2).

## Auteur

François Ludewig.

## Licence

Aucune licence n'est encore définie pour ce dépôt. En l'absence de licence, le code peut être consulté,
mais tous les droits restent réservés à l'auteur.
