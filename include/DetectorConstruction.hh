#ifndef DETECTORCONSTRUCTION_HH
#define DETECTORCONSTRUCTION_HH

#include "G4VUserDetectorConstruction.hh"
#include "G4TouchableHandle.hh"
#include "G4ThreeVector.hh"
#include "globals.hh"
#include <vector>
#include <string>

class DetectorConstruction : public G4VUserDetectorConstruction {
public:
    DetectorConstruction();
    explicit DetectorConstruction(const std::string& geomVersionTag);
    ~DetectorConstruction() override;

    G4VPhysicalVolume* Construct() override;

    void InitializeGeometryHelpers();
    int GetVoxelIndexFromWorldXYZ(double x_m, double y_m, double z_m) const;

    int GetVoxelIndexFromTouchable(const G4TouchableHandle& touchable, int depth = 0) const;

    std::vector<double> GetDetectorPlaneZs() const { return detectorPlaneZs_m; }
    std::string GetGeometryVersionTag() const { return geometryVersion; }

    void SetVoxelGrid(int nx, int ny, int nz);
    void SetTargetDimensions(double wx, double hy, double dz);
    void SetDetectorPlanes(const std::vector<double>& plane_zs);

    // Runtime geometry control (used by DetectorMessenger)
    void SetTargetMaterial(const std::string& materialName);
    void AddVoid(const G4ThreeVector& center, const G4ThreeVector& size);

    // Primary API: explicit start/end points
    void AddRebar(double radius_m, const G4ThreeVector& start, const G4ThreeVector& end);

    // Convenience overload: messenger supplies (radius, length, direction)
    // We'll convert length + direction into a start/end pair internally.
    void AddRebar(double radius_m, double length_m, const G4ThreeVector& dir);

    void ClearAnomalies();

    DetectorConstruction(const DetectorConstruction&) = delete;
    DetectorConstruction& operator=(const DetectorConstruction&) = delete;

private:
    void BuildMaterials();
    void BuildWorldAndTarget();
    void BuildDetectorPlanes();

    int vox_x = 64;
    int vox_y = 64;
    int vox_z = 64;
    double target_width_m = 1.0;
    double target_height_m = 1.0;
    double target_depth_m = 1.0;

    std::vector<double> detectorPlaneZs_m;
    std::string geometryVersion;
    double voxel_size_x_m = 0.0;
    double voxel_size_y_m = 0.0;
    double voxel_size_z_m = 0.0;

    G4VPhysicalVolume* worldPhysical = nullptr;
    G4LogicalVolume* targetLogical = nullptr;

    struct VoidRegion { G4ThreeVector center; G4ThreeVector size; };
    std::vector<VoidRegion> voids;
    struct Rebar { double radius; G4ThreeVector start; G4ThreeVector end; };
    std::vector<Rebar> rebars;
};

#endif // DETECTORCONSTRUCTION_HH
