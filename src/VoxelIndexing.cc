#include "VoxelIndexing.hh"
#include "G4Step.hh"
#include "G4TouchableHandle.hh"
#include "DetectorConstruction.hh"

VoxelIndexing::VoxelIndexing(DetectorConstruction* detCon) : detCon_(detCon) {}
VoxelIndexing::~VoxelIndexing() = default;

void VoxelIndexing::SetStrategy(Strategy s) { strategy_ = s; }

int VoxelIndexing::GetVoxelIndexFromTouchable(const G4TouchableHandle& touchable, int depth) const {
    if (!touchable) return -1;
    if (strategy_ == Strategy::ReplicaCopyNumber) {
        return touchable->GetCopyNumber(depth);
    }
    // SpatialHash or other strategies could be implemented here
    return -1;
}

int VoxelIndexing::GetVoxelIndexFromStep(const G4Step* step) const {
    if (!step || !step->GetPreStepPoint()) return -1;
    return GetVoxelIndexFromTouchable(step->GetPreStepPoint()->GetTouchableHandle(), 0);
}

void VoxelIndexing::ConfigureSpatialHash(double ox, double oy, double oz,
                                         double vx, double vy, double vz,
                                         int nx_, int ny_, int nz_) {
    origin_x = ox; origin_y = oy; origin_z = oz;
    voxel_x = vx; voxel_y = vy; voxel_z = vz;
    nx = nx_; ny = ny_; nz = nz_;
}
