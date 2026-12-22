# SandPandaDesign — technical appendix

*[Version française](TECHNIQUE.md)*

This document describes the architecture of SandPandaDesign, the files it reads and writes, and the
computations it performs (`master` branch). For a general presentation, see the [README](../README.md).

## Architecture

The code follows a model – presenter – view organisation:

```
main.cpp, mainwindow.*       main window and tabs
Model/                       setup objects and computations
  plan, disk, cone, elbow, cuboid   walls (a cuboid groups 4 to 6 planes)
  lattice, granule                  sets of grains and grains
  importedgranule                   grains imported from a Start_stop (read-only)
  setup                             contact, gravity, time; time-step computation
  linkedcells                       domain and size of the linked cells
  velocity                          sinusoidal velocities A0 + A1 sin(ωt + φ)
Presenter/                   links between objects and forms
Widgets/                     forms (wall and grain tables, settings), OpenGL view,
                             animated preview, save / export
Repository/
  containerrepository        holds the whole setup; export and import
  jsonserializer             project saving and loading (JSON)
  sphererepository           reading of grain files
deploy/                      .desktop launcher and icon for the Linux installation
```

`ContainerRepository` is a singleton holding the whole setup: walls, sets of grains, settings and
linked cells.

## Files

| Action | Files |
|---|---|
| **Save / Load** | a JSON file: walls, sets of grains, settings |
| **Export** | `data.txt`, `container.txt`, `grain.txt` in the chosen directory (the simulation's `Export/` directory) |
| **Import Start_stop** | reads the `Start_stop/` directory of a simulation: `container.txt`, `data.txt`, `grain.txt` |
| **Export Start_stop** | writes a complete directory from the imported and modified state |

The format of the `Export/` files is described in the
[SandPanda technical appendix](https://github.com/francoisludewig/SandPanda/blob/master/docs/TECHNICAL.md).

> **Warning**: SandPanda also requires `particleSpecies.txt`, `particle.txt` and `hollowBall.txt`,
> which the export does not write. Create them with `0` as their content:
> `for f in particleSpecies particle hollowBall; do echo 0 > Export/$f.txt; done`

## Computations

### Time step

**Compute Timestep** button, with m the mass of the smallest grain, k the normal stiffness and e the
restitution:

dt = √(π² m / k + m (ln e)² / k) / 100

that is, about 1/100 of the duration of a contact between two grains of mass m.

### Grain radii

| Mode | Draw |
|---|---|
| Uniform | r uniform between r0 and r1 |
| Normal law (*dist*) | r = r0 + r1 · z, z standard Gaussian (Box–Muller), truncated at r0 ± 3 r1 |
| Fixed | r1 = 0 with the normal law: all grains have radius r0 |

### Grain placement

A set of grains is linked to a box or a cone. Its local frame follows that of the wall.
- **Lattice**: cubic grid of spacing 2 r_max, filled layer by layer.
- **Random**: position drawn at random in the volume, rejected if the grain overlaps a grain already
  placed. A check refuses the draw if the grains occupy more than 40 % of the volume.
- **Cone**: placement is done in the square inscribed in the smaller of the two disks.
  [PR #2](https://github.com/francoisludewig/SandPandaDesign/pull/2) replaces this square by a placement
  that follows the radius at each height.

### Linked cells

On export, the linked-cell domain is computed to enclose all the walls over the duration of the
simulation, taking their motion into account. It is then enlarged by the largest grain radius R_max.
The cell size is at least 2.01 R_max, then adjusted so that the domain contains a whole number of
cells.

## Known limitations

- The export does not write `particleSpecies.txt`, `particle.txt` or `hollowBall.txt` (see above).
- Random draws use `rand()`, which only gives 10,000 distinct values per axis (fixed in PR #2 for the
  positions).
- The repository's default branch (`main`) does not contain the code: it is on `master`.
- On Windows, the project expects jsoncpp in a `3rdparties` directory three levels above the project.
