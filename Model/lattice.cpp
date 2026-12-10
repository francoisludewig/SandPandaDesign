#include "lattice.h"

#include <QOpenGLFunctions>
#include <GL/glu.h>
#include <QtGlobal>

#include <algorithm>
#include <array>
#include <cmath>

Lattice::Lattice() {
    N = 0;
    r0 = 0.01;
    r1 = 0.01;
    rmax = 0.01;
    dist = false;
    rdm = false;
    rho = 2500;
    xmin = -0.5;
    ymin = -0.5;
    zmin = -0.5;
    xmax = 0.5;
    ymax = 0.5;
    zmax = 0.5;
    V = 0;
    W = 0;
    boxes = false;
    cyd = false;
    solid = true;
    nx = 1;ny = 0;nz = 0;
    tx = 0;ty = 1;tz = 0;
    sx = 0;sy = 0;sz = 1;
    x0 = 0;y0 = 0;z0 = 0;
    bte = nullptr;
    cyde = nullptr;
}

void Lattice::LinkedToBoxe(std::shared_ptr<Cuboid> &cuboid) {
    boxes = true;
    cyd = false;
    solid = false;
    bte = cuboid;
}

void Lattice::UpDateFromBoxe(){
    nx = bte->tx;ny = bte->ty;nz = bte->tz;
    tx = bte->sx;ty = bte->sy;tz = bte->sz;
    sx = bte->nx;sy = bte->ny;sz = bte->nz;
    x0 = bte->x;y0 = bte->y;z0 = bte->z;

    xmin = -bte->la/2;
    xmax = +bte->la/2;
    ymin = -bte->Lo/2;
    ymax = +bte->Lo/2;
    zmin = -bte->h/2;
    zmax = +bte->h/2;
}

void Lattice::Unlink() {
    // Reset base to default value
    nx = 1;ny = 0;nz = 0;
    tx = 0;ty = 1;tz = 0;
    sx = 0;sy = 0;sz = 1;
    x0 = 0;y0 = 0;z0 = 0;
}


void Lattice::LinkedToCone(std::shared_ptr<Cone> & co){
    cyd = true;
    cyde = co;
    solid = false;
}

void Lattice::UpDateFromCone(){
    nx = cyde->tx;ny = cyde->ty ;nz = cyde->tz ;
    tx = cyde->sx;ty = cyde->sy ;tz = cyde->sz ;
    sx = cyde->nx;sy = cyde->ny ;sz = cyde->nz ;
    x0 = cyde->x;y0 = cyde->y ;z0 = cyde->z ;

    zmin = -cyde->h /2;
    zmax = +cyde->h /2;

    // Boîte englobante du cône (affichage, sauvegarde, ComputeScale).
    // Le placement n'utilise plus ces bornes en x/y : il suit le rayon R(zl).
    const double R = std::max(cyde->r0, cyde->r1);
    xmin = -R;
    ymin = -R;
    xmax = +R;
    ymax = +R;
}

// Rayon intérieur du cône à la hauteur locale zl (r0 en zmin, r1 en zmax)
double Lattice::coneRadiusAt(double zl) const {
    return cyde->r0 + (cyde->r1 - cyde->r0) * (zl - zmin) / (zmax - zmin);
}

// Distance maximale à l'axe du centre d'une sphère de rayon rho à la hauteur zl.
// La paroi est inclinée (pente k) : la distance perpendiculaire à la paroi vaut
// (R(zl) - d) / sqrt(1 + k^2), d'où d <= R(zl) - rho * sqrt(1 + k^2).
double Lattice::coneCenterRadius(double zl, double rho) const {
    const double k = (cyde->r1 - cyde->r0) / (zmax - zmin);
    return coneRadiusAt(zl) - rho * std::sqrt(1.0 + k*k);
}

void Lattice::toGlobal(Granule &g, double xl, double yl, double zl) const {
    g.x = x0 + xl*nx + yl*tx + zl*sx;
    g.y = y0 + xl*ny + yl*ty + zl*sy;
    g.z = z0 + xl*nz + yl*tz + zl*sz;
}

void Lattice::Radius(){
    if(!autoPosition)
        return;

    gr.clear();
    rmax = 0.;
    const double PI = 3.141592;
    if(dist){
        for(int i = 0 ; i < N ; i++){
            Granule g;
            if(r1 != 0){
                do{
                    g.r = r0 + r1*(cos(2*PI*(((double)(rand()%10000))/10000.)))*sqrt(-2*log((((double)(rand()%10000))/10000.)));
                }while(g.r > r0+3*r1 || g.r < r0-3*r1);
            }
            else
                g.r= r0;

            if(rmax < g.r)rmax=g.r;
            g.rho = rho;
            g.massInertia();
            gr.push_back(g);
        }
    }
    else{
        for(int i = 0 ; i < N ; i++){
            Granule g;
            g.r = r0+((double)(rand()%10000)/10000.)*(r1-r0);
            if(rmax < g.r)rmax=g.r;
            g.rho = rho;
            g.massInertia();
            gr.push_back(g);
        }
    }
}


void Lattice::Position(int fluid){
    if(!autoPosition)
        return;

    if(boxes)
        this->UpDateFromBoxe();
    if(cyd)
        this->UpDateFromCone();

    const double dila = 1+fluid;
    if(!rdm) {
        if(cyd)
            positionLatticeCone(rmax*dila);
        else
            positionLatticeBox(rmax*dila);
    }
    else {
        positionRandom(dila);
    }
}

// Réseau cubique dans la boîte (comportement d'origine)
void Lattice::positionLatticeBox(double rho){
    const int Nx = (int)((xmax-xmin)/2./rho);
    const int Ny = (int)((ymax-ymin)/2./rho);
    const int Nz = (int)((zmax-zmin)/2./rho);
    if(Nx*Ny*Nz < N){
        if(N != 0)
            qWarning("Lattice : la boîte ne peut contenir que %d sphères sur %d (mode réseau)", Nx*Ny*Nz, N);
        return;
    }
    int n = 0;
    for(int i = 0 ; i < Nz && n < N ; i++)
        for(int j = 0 ; j < Ny && n < N ; j++)
            for(int k = 0 ; k < Nx && n < N ; k++, n++)
                toGlobal(gr[n],
                         xmin + rho + k*2*rho,
                         ymin + rho + j*2*rho,
                         zmin + rho + i*2*rho);
}

// Réseau à base carrée qui suit le rayon du cône couche par couche
void Lattice::positionLatticeCone(double rho){
    const double a = 2*rho;
    const int nLayers = (int)std::floor((zmax - zmin - 2*rho)/a) + 1;
    std::vector<std::array<double,3>> sites;

    for(int l = 0; l < nLayers && (int)sites.size() < N; ++l){
        const double zl = zmin + rho + l*a;
        const double D  = coneCenterRadius(zl, rho);
        if(D < 0)
            continue;   // couche trop étroite pour une sphère

        // Deux calages de la grille carrée (nœud sur l'axe ou décalé d'un demi-pas) :
        // on garde celui qui place le plus de sphères dans le disque de rayon D
        std::vector<std::pair<double,double>> best;
        for(double off : {0.0, 0.5}){
            std::vector<std::pair<double,double>> layer;
            const int n = (int)std::floor(D/a) + 1;
            for(int j = -n; j <= n; ++j)
                for(int i = -n; i <= n; ++i){
                    const double xl = (i+off)*a, yl = (j+off)*a;
                    if(xl*xl + yl*yl <= D*D)
                        layer.push_back({xl, yl});
                }
            if(layer.size() > best.size())
                best.swap(layer);
        }
        // Du centre vers la paroi : une couche incomplète reste centrée
        std::sort(best.begin(), best.end(), [](const auto &p, const auto &q){
            return p.first*p.first + p.second*p.second < q.first*q.first + q.second*q.second;
        });
        for(const auto &p : best)
            sites.push_back({p.first, p.second, zl});
    }

    if((int)sites.size() < N){
        qWarning("Lattice : le cône ne peut contenir que %d sphères sur %d (mode réseau)",
                 (int)sites.size(), N);
        return;
    }
    for(int i = 0; i < N; ++i)
        toGlobal(gr[i], sites[i][0], sites[i][1], sites[i][2]);
}

// Centre uniforme dans le volume accessible à une sphère de rayon r.
// Tous les tirages respectent les parois : aucun rejet n'est nécessaire ici.
bool Lattice::drawCenter(double r, double &xl, double &yl, double &zl){
    if(!cyd){
        xl = xmin + r + uniform()*(xmax - xmin - 2*r);
        yl = ymin + r + uniform()*(ymax - ymin - 2*r);
        zl = zmin + r + uniform()*(zmax - zmin - 2*r);
        return true;
    }

    double zlo = zmin + r, zhi = zmax - r;
    if(zhi < zlo)
        return false;
    double D0 = coneCenterRadius(zlo, r);
    double D1 = coneCenterRadius(zhi, r);
    if(D0 < 0 && D1 < 0)
        return false;

    // Pente de D(z), identique à celle de R(z)
    const double c = (cyde->r1 - cyde->r0)/(zmax - zmin);

    // Côté étroit trop serré pour la sphère : on se limite à la zone où D(z) >= 0
    if(D0 < 0){ zlo += -D0/c; D0 = 0; }
    if(D1 < 0){ zhi += -D1/c; D1 = 0; }   // c < 0 dans ce cas : zhi recule

    // 1) Hauteur avec une densité proportionnelle à la section pi*D(z)^2.
    //    D(z) étant linéaire, la fonction de répartition est proportionnelle à
    //    D(z)^3 - D0^3, que l'on inverse exactement.
    double D;
    if(std::fabs(D1 - D0) <= 1e-12*std::max(D0, D1)){   // cylindre
        zl = zlo + uniform()*(zhi - zlo);
        D  = D0;
    }
    else {
        const double D03 = D0*D0*D0, D13 = D1*D1*D1;
        D  = std::cbrt(D03 + uniform()*(D13 - D03));
        zl = zlo + (D - D0)/c;
    }

    // 2) Position uniforme dans le disque de rayon D(z) :
    //    le sqrt compense la croissance de l'aire des anneaux avec le rayon
    const double rho   = D*std::sqrt(uniform());
    const double theta = 2*M_PI*uniform();
    xl = rho*std::cos(theta);
    yl = rho*std::sin(theta);
    return true;
}

void Lattice::positionRandom(double dila){
    const double Vt = cyd
        ? M_PI*(zmax - zmin)/3.0*(cyde->r0*cyde->r0 + cyde->r0*cyde->r1 + cyde->r1*cyde->r1)
        : (xmax - xmin)*(ymax - ymin)*(zmax - zmin);
    double Vg = 0;
    for(int i = 0 ; i < N ; i++)
        Vg += gr[i].m/gr[i].rho*pow(dila,3);
    if(Vg/Vt >= 0.4){
        if(N != 0)
            qWarning("Lattice : volume trop petit pour placer les sphères (mode aléatoire)");
        return;
    }

    // Garde-fou : nombre maximal d'essais rejetés pour chevauchement par sphère
    const long maxTries = 1000000;
    for(int i = 0 ; i < N ; i++){
        Granule *g = &gr[i];
        double xl, yl, zl, x, y, z;
        bool overlap;
        long tries = 0;
        do {
            if(++tries > maxTries || !drawCenter(g->r, xl, yl, zl)){
                qWarning("Lattice : placement aléatoire impossible pour la sphère %d", i);
                return;
            }
            x = x0 + xl*nx+yl*tx+zl*sx;
            y = y0 + xl*ny+yl*ty+zl*sy;
            z = z0 + xl*nz+yl*tz+zl*sz;
            overlap = false;
            for(int j = 0 ; j < i && !overlap ; j++){
                const Granule *h = &gr[j];
                const double d2 = (x-h->x)*(x-h->x)+(y-h->y)*(y-h->y)+(z-h->z)*(z-h->z);
                const double dmin = (g->r+h->r)*dila;
                overlap = d2 < dmin*dmin;
            }
        } while(overlap);
        g->x = x;
        g->y = y;
        g->z = z;
    }
}

void Lattice::Velocity(){
    if(!autoPosition)
        return;

    Granule *g;
    double norme,x,y,z;
    for(int i = 0 ; i < N ; i++){
        g = &gr[i];
        x = (double)(rand()%10000)/10000. -0.5;
        y = (double)(rand()%10000)/10000. -0.5;
        z = (double)(rand()%10000)/10000. -0.5;
        norme = sqrt(x*x+y*y+z*z);
        g->vx = x/norme*V;
        g->vy = y/norme*V;
        g->vz = z/norme*V;
        x = (double)(rand()%10000)/10000. -0.5;
        y = (double)(rand()%10000)/10000. -0.5;
        z = (double)(rand()%10000)/10000. -0.5;
        norme = sqrt(x*x+y*y+z*z);
        g->wx = x/norme*W;
        g->wy = y/norme*W;
        g->wz = z/norme*W;
    }
}

void Lattice::draw(int color) {
    Granule *g;
    if(color == 0)
        glColor3f(0, 0, 1);
    else
        glColor3f(1,0.25,0);

    for(int i = 0 ; i < N ; i++){
        g = &gr[i];
        glPushMatrix();
        glTranslated(g->y, g->z ,-g->x);
        glScaled(g->r, g->r, g->r);
        GLUquadric *glQ = gluNewQuadric();
        gluQuadricOrientation(glQ, GLU_OUTSIDE);
        gluSphere(glQ, 1, 20, 10);
        glPopMatrix();
    }
}

double Lattice::massMin() {
    Granule *g;
    double mass = 1000000;
    for(int i = 0 ; i < N ; i++){
        g = &gr[i];
        if(g->m < mass)
            mass = g->m;
    }
    return mass;
}

void Lattice::Export(FILE *ft, int sp) {
    for(auto& granule : gr) {
        granule.exportToFile(ft, sp);
    }
}

double Lattice::RmaxSphScale() {
    double R = 0;
    for(auto& gra : gr){
        if(R < gra.r)  R = gra.r;
    }
    return R;
}


double Lattice::ComputeScale(){
    double zoom;
    double x,y,z;
    x = x0 + xmin*nx + ymin*tx + zmin*sx;
    y = y0 + xmin*ny + ymin*ty + zmin*sy;
    z = z0 + xmin*nz + ymin*tz + zmin*sz;
    zoom = sqrt(x*x+y*y+z*z);

    x = x0 + xmax*nx + ymax*tx + zmax*sx;
    y = y0 + xmax*ny + ymax*ty + zmax*sy;
    z = z0 + xmax*nz + ymax*tz + zmax*sz;

    if(zoom <  sqrt(x*x+y*y+z*z))
        zoom =   sqrt(x*x+y*y+z*z);
    /*
    zoom = sqrt(xmin*xmin+ymin*ymin+zmin*zmin);
    if(zoom <  sqrt(xmax*xmax+ymax*ymax+zmax*zmax))
        zoom =   sqrt(xmax*xmax+ymax*ymax+zmax*zmax);
     */
    return zoom;
}
