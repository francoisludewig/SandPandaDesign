#ifndef LATTICE_H
#define LATTICE_H

#include "cuboid.h"
#include "cone.h"
#include "granule.h"

#include <vector>
#include <memory>
#include <random>

class Lattice
{
public:
    Lattice();

    void LinkedToBoxe(std::shared_ptr<Cuboid> &cuboid);
    void UpDateFromBoxe();
    void LinkedToCone(std::shared_ptr<Cone> & co);
    void UpDateFromCone();
    void Unlink();
    void Radius();
    void Position(int fluid = 0);
    void Velocity();
    double ComputeScale();
    void draw(int color);
    double massMin();

    double RmaxSphScale();
    void Export(FILE *ft, int sp);

    int N;
    double r0,r1,rho,rmax;
    bool dist,rdm,solid;
    std::vector<Granule> gr;
    double xmin,ymin,zmin,xmax,ymax,zmax;
    double V,W;
    bool boxes,cyd;
    double nx,ny,nz;
    double tx,ty,tz;
    double sx,sy,sz;
    double x0,y0,z0;
    std::shared_ptr<Cuboid> bte;
    std::shared_ptr<Cone> cyde;
    int Nbte,Nco;
    bool autoPosition = true;

private:
    double coneRadiusAt(double zl) const;                 // rayon intérieur du cône à la hauteur zl
    double coneCenterRadius(double zl, double rho) const; // rayon max du centre d'une sphère de rayon rho
    void toGlobal(Granule &g, double xl, double yl, double zl) const;
    void positionLatticeBox(double rho);
    void positionLatticeCone(double rho);
    void positionRandom(double dila);
    bool drawCenter(double r, double &xl, double &yl, double &zl);
    double uniform() { return std::uniform_real_distribution<double>(0.0, 1.0)(rng); }
    std::mt19937 rng{std::random_device{}()};
};

#endif // LATTICE_H
