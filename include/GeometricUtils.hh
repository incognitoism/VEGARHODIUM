#ifndef GEOMETRICUTILS_HH
#define GEOMETRICUTILS_HH

namespace GeometryUtils {
    bool PointInsideBox(double px, double py, double pz,
                        double cx, double cy, double cz,
                        double hx, double hy, double hz);

    bool WorldToVoxelIndices(double wx, double wy, double wz,
                             double origin_x, double origin_y, double origin_z,
                             double vx, double vy, double vz,
                             int nx, int ny, int nz,
                             int& ix, int& iy, int& iz);
}

#endif // GEOMETRICUTILS_HH
