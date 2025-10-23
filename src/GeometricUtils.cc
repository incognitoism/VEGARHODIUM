#include "GeometricUtils.hh"
#include "G4ThreeVector.hh"
#include "G4SystemOfUnits.hh"
#include <cmath>

// A small utility namespace used by tests and geometry helpers.
namespace GeometryUtils {

bool PointInsideBox(double px, double py, double pz,
                    double cx, double cy, double cz,
                    double hx, double hy, double hz) {
    // Box centered at (cx,cy,cz) with half-dimensions (hx,hy,hz)
    return (std::abs(px - cx) <= hx) &&
           (std::abs(py - cy) <= hy) &&
           (std::abs(pz - cz) <= hz);
}

// Convert world coordinates to voxel indices given origin + voxel sizes + grid dims.
// Returns true on success, false if point is outside grid.
bool WorldToVoxelIndices(double wx, double wy, double wz,
                         double origin_x, double origin_y, double origin_z,
                         double vx, double vy, double vz,
                         int nx, int ny, int nz,
                         int& ix, int& iy, int& iz) {
    if (vx <= 0 || vy <= 0 || vz <= 0) return false;
    double dx = wx - origin_x;
    double dy = wy - origin_y;
    double dz = wz - origin_z;

    ix = static_cast<int>(std::floor(dx / vx));
    iy = static_cast<int>(std::floor(dy / vy));
    iz = static_cast<int>(std::floor(dz / vz));

    if (ix < 0 || ix >= nx) return false;
    if (iy < 0 || iy >= ny) return false;
    if (iz < 0 || iz >= nz) return false;
    return true;
}

} // namespace GeometryUtils
