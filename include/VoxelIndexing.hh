#ifndef VOXELINDEXING_HH
#define VOXELINDEXING_HH

#include "G4TouchableHandle.hh"
#include "globals.hh"

class DetectorConstruction;
class G4Step;

class VoxelIndexing {
public:
    enum class Strategy { ReplicaCopyNumber, SpatialHash };

    explicit VoxelIndexing(DetectorConstruction* detCon);
    ~VoxelIndexing();

    void SetStrategy(Strategy s);

    int GetVoxelIndexFromTouchable(const G4TouchableHandle& touchable, int depth = 0) const;
    int GetVoxelIndexFromStep(const G4Step* step) const;

    void ConfigureSpatialHash(double origin_x_m, double origin_y_m, double origin_z_m,
                              double vx_m, double vy_m, double vz_m,
                              int nx, int ny, int nz);

private:
    DetectorConstruction* detCon_; // not owned
    Strategy strategy_ = Strategy::ReplicaCopyNumber;

    double origin_x = 0.0, origin_y = 0.0, origin_z = 0.0;
    double voxel_x = 0.0, voxel_y = 0.0, voxel_z = 0.0;
    int nx = 0, ny = 0, nz = 0;
};

#endif // VOXELINDEXING_HH
