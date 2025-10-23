/*
  src/DetectorConstruction.cc
  Implementation matching include/DetectorConstruction.hh exactly.

  Fix: use G4TouchableHandle correctly (call GetCopyNumber on the handle).
*/

#include "DetectorConstruction.hh"

#include "G4NistManager.hh"
#include "G4Material.hh"
#include "G4Box.hh"
#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4SystemOfUnits.hh"
#include "G4VisAttributes.hh"
#include "G4Colour.hh"
#include "G4RunManager.hh"
#include "G4ThreeVector.hh"
#include "G4UIcommand.hh"
#include "G4TouchableHandle.hh"

#include <algorithm>
#include <sstream>
#include <cmath>

DetectorConstruction::DetectorConstruction()
: G4VUserDetectorConstruction(),
  vox_x(64), vox_y(64), vox_z(64),
  target_width_m(1.0), target_height_m(1.0), target_depth_m(1.0),
  detectorPlaneZs_m({1.2, -1.2}),
  geometryVersion("v0.0-default"),
  voxel_size_x_m(0.0), voxel_size_y_m(0.0), voxel_size_z_m(0.0),
  worldPhysical(nullptr),
  targetLogical(nullptr)
{
}

DetectorConstruction::DetectorConstruction(const std::string& geomVersionTag)
: DetectorConstruction()
{
    geometryVersion = geomVersionTag;
}

DetectorConstruction::~DetectorConstruction() = default;

G4VPhysicalVolume* DetectorConstruction::Construct()
{
    BuildMaterials();
    BuildWorldAndTarget();
    BuildDetectorPlanes();
    return worldPhysical;
}

void DetectorConstruction::BuildMaterials()
{
    G4NistManager* nist = G4NistManager::Instance();

    // Local materials (we don't store material pointers in header)
    G4Material* worldMat = nist->FindOrBuildMaterial("G4_AIR");
    if (!worldMat) worldMat = nist->FindOrBuildMaterial("G4_Galactic");

    G4Material* targetMat = nist->FindOrBuildMaterial("G4_CONCRETE");
    if (!targetMat) {
        targetMat = nist->FindOrBuildMaterial("G4_STONE");
        if (!targetMat) targetMat = nist->FindOrBuildMaterial("G4_Si");
    }

    (void)worldMat; (void)targetMat;
}

void DetectorConstruction::BuildWorldAndTarget()
{
    const double margin = 2.0 * std::max({target_width_m, target_height_m, target_depth_m});
    const double world_x = std::max(5.0, target_width_m + margin);
    const double world_y = std::max(5.0, target_height_m + margin);
    const double world_z = std::max(10.0, target_depth_m + margin + 4.0);

    G4Box* worldSolid = new G4Box("WorldSolid",
                                  world_x*0.5 * m,
                                  world_y*0.5 * m,
                                  world_z*0.5 * m);

    G4NistManager* nist = G4NistManager::Instance();
    G4Material* worldMat = nist->FindOrBuildMaterial("G4_AIR");
    if (!worldMat) worldMat = nist->FindOrBuildMaterial("G4_Galactic");

    G4Material* targetMat = nist->FindOrBuildMaterial("G4_CONCRETE");
    if (!targetMat) targetMat = nist->FindOrBuildMaterial("G4_STONE");

    G4LogicalVolume* worldLogical = new G4LogicalVolume(worldSolid, worldMat, "WorldLV");

    worldPhysical = new G4PVPlacement(nullptr,
                                      G4ThreeVector(),
                                      worldLogical,
                                      "WorldPV",
                                      nullptr,
                                      false,
                                      0,
                                      true);

    G4Box* targetSolid = new G4Box("TargetSolid",
                                   target_width_m*0.5 * m,
                                   target_height_m*0.5 * m,
                                   target_depth_m*0.5 * m);

    targetLogical = new G4LogicalVolume(targetSolid, targetMat, "TargetLV");

    new G4PVPlacement(nullptr,
                      G4ThreeVector(0,0,0),
                      targetLogical,
                      "TargetPV",
                      worldLogical,
                      false,
                      0);

    voxel_size_x_m = target_width_m / static_cast<double>(vox_x);
    voxel_size_y_m = target_height_m / static_cast<double>(vox_y);
    voxel_size_z_m = target_depth_m / static_cast<double>(vox_z);
}

void DetectorConstruction::BuildDetectorPlanes()
{
    G4NistManager* nist = G4NistManager::Instance();
    G4Material* planeMat = nist->FindOrBuildMaterial("G4_AIR");
    if (!planeMat) planeMat = nist->FindOrBuildMaterial("G4_Galactic");

    const double plane_thickness_m = 0.01; // 1 cm

    if (!worldPhysical) return;
    G4LogicalVolume* worldLogical = worldPhysical->GetLogicalVolume();
    if (!worldLogical) return;

    for (size_t i = 0; i < detectorPlaneZs_m.size(); ++i) {
        std::ostringstream name;
        name << "DetPlane_" << i;

        G4Box* planeSolid = new G4Box((name.str() + "_solid"),
                                      target_width_m * 0.6 * 0.5 * m,
                                      target_height_m * 0.6 * 0.5 * m,
                                      plane_thickness_m * 0.5 * m);

        G4LogicalVolume* planeLV = new G4LogicalVolume(planeSolid, planeMat, (name.str() + "_lv"));

        double z = detectorPlaneZs_m[i] * m;
        new G4PVPlacement(nullptr,
                          G4ThreeVector(0., 0., z),
                          planeLV,
                          (name.str() + "_pv"),
                          worldLogical,
                          false,
                          static_cast<G4int>(i));
    }
}

int DetectorConstruction::GetVoxelIndexFromWorldXYZ(double x_m, double y_m, double z_m) const
{
    const double half_x = target_width_m * 0.5;
    const double half_y = target_height_m * 0.5;
    const double half_z = target_depth_m * 0.5;

    if (x_m < -half_x || x_m >= half_x) return -1;
    if (y_m < -half_y || y_m >= half_y) return -1;
    if (z_m < -half_z || z_m >= half_z) return -1;

    double ux = (x_m + half_x) / target_width_m;
    double uy = (y_m + half_y) / target_height_m;
    double uz = (z_m + half_z) / target_depth_m;

    int ix = std::min(static_cast<int>(ux * vox_x), vox_x - 1);
    int iy = std::min(static_cast<int>(uy * vox_y), vox_y - 1);
    int iz = std::min(static_cast<int>(uz * vox_z), vox_z - 1);

    return ix + vox_x * (iy + vox_y * iz);
}

int DetectorConstruction::GetVoxelIndexFromTouchable(const G4TouchableHandle& touchable, int depth) const
{
    // Correct usage: G4TouchableHandle behaves like a smart handle to a touchable history.
    // You can call GetCopyNumber(depth) on the touchable handle directly.
    if (!touchable) return -1;

    // Call GetCopyNumber on the handle; if invalid or negative, return -1.
    int copy = -1;
    copy = touchable->GetCopyNumber(depth);
    if (copy < 0) return -1;
    return copy;
}

void DetectorConstruction::SetVoxelGrid(int nx, int ny, int nz)
{
    if (nx > 0) vox_x = nx;
    if (ny > 0) vox_y = ny;
    if (nz > 0) vox_z = nz;
    voxel_size_x_m = target_width_m / static_cast<double>(vox_x);
    voxel_size_y_m = target_height_m / static_cast<double>(vox_y);
    voxel_size_z_m = target_depth_m / static_cast<double>(vox_z);
}

void DetectorConstruction::SetTargetDimensions(double wx, double hy, double dz)
{
    target_width_m  = std::max(1e-6, wx);
    target_height_m = std::max(1e-6, hy);
    target_depth_m  = std::max(1e-6, dz);

    voxel_size_x_m = target_width_m / static_cast<double>(vox_x);
    voxel_size_y_m = target_height_m / static_cast<double>(vox_y);
    voxel_size_z_m = target_depth_m / static_cast<double>(vox_z);
}

void DetectorConstruction::SetDetectorPlanes(const std::vector<double>& plane_zs)
{
    detectorPlaneZs_m = plane_zs;
}

void DetectorConstruction::SetTargetMaterial(const std::string& materialName)
{
    if (!targetLogical) {
        G4cerr << "SetTargetMaterial: targetLogical not yet constructed." << G4endl;
        return;
    }
    G4NistManager* nist = G4NistManager::Instance();
    G4Material* mat = nist->FindOrBuildMaterial(materialName);
    if (!mat) {
        G4cerr << "SetTargetMaterial: material '" << materialName << "' not found." << G4endl;
        return;
    }
    targetLogical->SetMaterial(mat);
}

void DetectorConstruction::AddVoid(const G4ThreeVector& center, const G4ThreeVector& size)
{
    VoidRegion v;
    v.center = center;
    v.size = size;
    voids.push_back(v);
}

void DetectorConstruction::AddRebar(double radius_m, const G4ThreeVector& start, const G4ThreeVector& end)
{
    Rebar r;
    r.radius = radius_m;
    r.start = start;
    r.end = end;
    rebars.push_back(r);
}

void DetectorConstruction::AddRebar(double radius_m, double length_m, const G4ThreeVector& dir)
{
    G4ThreeVector norm = dir;
    if (norm.mag() == 0) norm = G4ThreeVector(0,0,1);
    norm = norm.unit();
    G4ThreeVector half = 0.5 * length_m * norm;
    AddRebar(radius_m, -half, half);
}

void DetectorConstruction::ClearAnomalies()
{
    voids.clear();
    rebars.clear();
}
