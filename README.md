# SandPandaDesign

*[Version française](README.fr.md)*

**SandPandaDesign** is the graphical interface used to prepare
[SandPanda](https://github.com/francoisludewig/SandPanda) simulations. It builds the container (planes,
disks, cones, boxes, elbows), places the grains and sets the physical and time parameters. A 3D view
shows the result. The program then writes the `Export/` directory that SandPanda reads at start-up.

> SandPandaDesign is part of a suite of five programs (see [The SandPanda ecosystem](#the-sandpanda-ecosystem)).
> Technical details are in the appendix [docs/TECHNICAL.md](docs/TECHNICAL.md).

## Features

**Container**
- Planes, disks, cones and cylinders (inner or outer side), elbows.
- Boxes (*cuboids*) made of planes, with an optional bottom and lid.
- Motion of each wall: translational and rotational velocities of the form A0 + A1 sin(ωt + φ), for
  example for taps.

**Grains**
- Sets of spheres linked to a box or a cone, with a number of grains and a density.
- Fixed radii, uniformly distributed between two values, or following a truncated normal law.
- Placement on a regular lattice or at random, without overlap.
- Random initial translational and rotational velocities.

**Parameters**
- Contact model: stiffness, restitution, static and dynamic friction, static or dynamic tangential
  model.
- Gravity: direction, magnitude, and optional rotation of its direction over time.
- Time: start, duration, interval between records. The time step is computed from the mass of the
  smallest grain, the stiffness and the restitution.
- Linked cells (neighbour search) computed automatically from the container and the grains.

**Project and exchange**
- Saving and reloading a project (JSON).
- **Export** of the `Export/` directory for SandPanda.
- **Import of a finished simulation** (`Start_stop/`): the final state of the grains is loaded, the
  container or the parameters can be modified, then a new starting point is exported. A deposition can
  thus be followed by a series of taps.
- 3D view: container solid, as a wireframe or hidden, and preview of the wall motion.

## Building

Requirements:
- Qt 6 (modules `widgets`, `openglwidgets`) with `qmake`;
- OpenGL, GLU, GLUT;
- jsoncpp.

The program runs under X11 and Wayland. Example on Ubuntu:

```bash
sudo apt install qt6-base-dev libgl-dev libglu1-mesa-dev freeglut3-dev libjsoncpp-dev
git clone https://github.com/francoisludewig/SandPandaDesign.git
cd SandPandaDesign
git checkout master        # the code is on the master branch
mkdir build && cd build
qmake ../SandPandaDesign.pro
make -j
make install               # into ~/.local: executable, .desktop launcher and icon
```

For a system-wide installation: `qmake PREFIX=/usr/local ../SandPandaDesign.pro` then
`sudo make install`.

## Usage

1. **Containers**: add the walls and set their dimensions, positions and motions.
2. **Particle**: add a set of grains, link it to a box or a cone, choose the number, the radii, the
   density and the placement.
3. **Setup**: set the contact model, gravity and time (**Compute Timestep** suggests a time step).
4. **Save - Load - Export**:
   - **Save** and **Load** for the project;
   - **Export** to write `Export/` into the simulation directory;
   - **Import Start_stop** and **Export Start_stop** to start again from a finished simulation.
5. Run the simulation: `SandPanda -d simulation_directory/`.

## The SandPanda ecosystem

```mermaid
flowchart LR
    D["SandPandaDesign<br/>setup design"] -->|"Export/"| S["SandPanda<br/>DEM simulation"]
    Q["SandPandaScheduler<br/>job queue"] -->|starts| S
    S -->|"Out/"| V["SandPandaViewer<br/>visualisation"]
    S -->|"Out/"| A["SandPandaAnalytics<br/>post-processing"]
    S -->|"Start_stop/"| D
```

| Program | Role |
|---|---|
| **SandPandaDesign** | Graphical interface: builds the container and the grains, sets the parameters |
| [SandPanda](https://github.com/francoisludewig/SandPanda) | DEM simulation engine |
| [SandPandaScheduler](https://github.com/francoisludewig/SandPandaScheduler) | Job queue for simulations on a compute server |
| [SandPandaViewer](https://github.com/francoisludewig/SandPandaViewer) | 3D visualisation, image and video export |
| [SandPandaAnalytics](https://github.com/francoisludewig/SandPandaAnalytics) | Post-processing: packing fraction, energy, convection |

## Work in progress

- Placement of grains in a cone or a cylinder: a lattice that follows the radius at each height, and
  random placement that is uniform over the whole available volume —
  [PR #2](https://github.com/francoisludewig/SandPandaDesign/pull/2).

## Author

François Ludewig.

## Licence

No licence has been chosen for this repository yet. Without a licence, the code can be read, but all
rights remain reserved by the author.
