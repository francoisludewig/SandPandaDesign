#ifndef CONTAINERREPOSITORY_H
#define CONTAINERREPOSITORY_H

#include <string>
#include <vector>
#include <memory>
#include <iostream>
#define _CRT_SECURE_NO_DEPRECATE
#include "Model/plan.h"
#include "Model/disk.h"
#include "Model/cone.h"
#include "Model/elbow.h"
#include "Model/cuboid.h"
#include "Model/lattice.h"
#include "Model/setup.h"
#include "Model/linkedcells.h"
#include "Model/importedgranule.h"
#include "jsonserializer.h"

class ContainerRepository
{
public:
    static ContainerRepository& getInstance();
    void Draw(bool isLineContainer);
    void Move(double t, double h);
    void StartAnimation();
    void StopAnimation();
    void load(std::string directory);
    void load_start_stop(std::string directory);
    std::shared_ptr<Plan> AddPlan();
    std::shared_ptr<Disk> AddDisk();
    std::shared_ptr<Cone> AddCone();
    std::shared_ptr<Elbow> AddElbow();
    std::shared_ptr<Cuboid> AddCuboid();
    std::shared_ptr<Lattice> AddLattice();

    void RemovePlan(std::shared_ptr<Plan> plan);
    void RemoveDisk(std::shared_ptr<Disk> disk);
    void RemoveCone(std::shared_ptr<Cone> cone);
    void RemoveElbow(std::shared_ptr<Elbow> elbow);
    void RemoveCuboid(std::shared_ptr<Cuboid> cuboid);
    void RemoveLattice(std::shared_ptr<Lattice> lattice);


    std::shared_ptr<Cone> GetCone(int index);
    std::shared_ptr<Cuboid> GetCuboid(int index);
    std::shared_ptr<Setup> GetSetup();
    int GetIndexOfCone(std::shared_ptr<Cone> cone);
    int GetIndexOfCuboid(std::shared_ptr<Cuboid> cuboid);

    void Export(std::string directory);
    bool ImportStartStop(std::string directory);
    void ExportStartStop(std::string directory);

    bool isImportMode() const { return importMode; }

    double ComputeZoom();

    int planCount();
    std::shared_ptr<Plan> getPlanAtIndex(int index);
    int diskCount();
    std::shared_ptr<Disk> getDiskAtIndex(int index);
    int coneCount();
    std::shared_ptr<Cone> getConeAtIndex(int index);
    int elbowCount();
    std::shared_ptr<Elbow> getElbowAtIndex(int index);
    int cuboidCount();
    std::shared_ptr<Cuboid> getCuboidAtIndex(int index);
    int latticeCount();
    std::shared_ptr<Lattice> getLatticeAtIndex(int index);



private:
    ContainerRepository(); // Prevent construction
    ContainerRepository(const ContainerRepository&) = default; // Prevent construction by copying
    ContainerRepository& operator=(const ContainerRepository&) = default; // Prevent assignment
    ~ContainerRepository() = default; // Prevent unwanted destruction

    void exportContainer(std::string &directory);
    void exportGrain(std::string &directory);

    bool importStartStopContainer(std::string &directory);
    bool importStartStopData(std::string &directory);
    bool importStartStopGrain(std::string &directory) {
        char filename[1024];
        sprintf(filename, "%s/grain.txt", directory.c_str());
        FILE *ft = fopen(filename, "r");
        if (!ft) {
            std::cout << "No grain.txt found (optional)" << std::endl;
            return false;
        }

        int Nsph;

        std::shared_ptr<Lattice> importedLattice = this->AddLattice();


        fscanf(ft, "%d", &Nsph);
        std::cout << "Import " << Nsph << " grains from Start_stop" << std::endl;

        for (int i = 0; i < Nsph; i++) {
            Granule grain{};
            grain.readStartStopFromFile(ft);
            importedLattice->gr.push_back(grain);
            //importedGranules.push_back(grain);
        }
        importedLattice->N = importedLattice->gr.size();
        importedLattice->autoPosition = false;
        fclose(ft);

        return true;
    }
    bool importStartStopBodies(std::string &directory);
    bool importStartStopHollowBall(std::string &directory);

    void exportStartStopContainer(std::string &directory);
    void exportStartStopData(std::string &directory);
    void exportStartStopGrain(std::string &directory);
    void exportStartStopBodies(std::string &directory);
    void exportStartStopHollowBall(std::string &directory);

    std::vector< std::shared_ptr<Plan> > plans {};
    std::vector< std::shared_ptr<Disk> > disks {};
    std::vector< std::shared_ptr<Cone> > cones {};
    std::vector< std::shared_ptr<Elbow> > elbows {};
    std::vector< std::shared_ptr<Cuboid> > cuboids {};
    std::vector< std::shared_ptr<Lattice> > lattices {};
    std::shared_ptr<Setup> setup;
    std::shared_ptr<LinkedCells> linkedCells;

    bool importMode = false;
    std::vector<ImportedGranule> importedGranules {};
    std::vector<ImportedBody> importedBodies {};
    std::vector<ImportedHollowBall> importedHollowBalls {};

    friend Json::Value JsonSerializer::DesignToJsonValue();
    friend void JsonSerializer::DesignFromJsonValue(std::string jsonAsString);
};

#endif // CONTAINERREPOSITORY_H
