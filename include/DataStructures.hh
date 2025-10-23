#ifndef DATASTRUCTURES_HH
#define DATASTRUCTURES_HH

// DataStructures.hh
// Core ground-truth and hit data schemas for Vega Geant4 simulator.
// Units: positions in meters (_m), momentum/energy in GeV (_GeV), angles in radians (_rad), time in ns (_ns).

#include "G4VHit.hh"
#include "globals.hh"
#include <vector>
#include <string>
#include <cstdint>

// Minimal G4 hit to satisfy G4THitsCollection expectations
struct HitData : public G4VHit {
    int64_t HitID = -1;
    int DetectorPlaneID = -1;
    int DetectorLocalID = -1;
    double TimeStamp_ns = 0.0;
    double x_m = 0.0, y_m = 0.0, z_m = 0.0;
    double px_GeV = 0.0, py_GeV = 0.0, pz_GeV = 0.0;
    double p_GeV = 0.0;
    double KineticEnergy_GeV = 0.0;
    double HitCharge = 0.0;
    double sigma_x_m = 0.0, sigma_y_m = 0.0, sigma_z_m = 0.0;
    int ParticlePDG = 0;

    void Draw() override {}
    void Print() override {
        G4cout << "HitID=" << HitID << " pos=(" << x_m << "," << y_m << "," << z_m << ") m "
               << "E=" << KineticEnergy_GeV << " GeV" << G4endl;
    }
};

struct GroundTruthData {
    int64_t EventID = -1;
    int64_t TrackID = -1;
    bool PrimaryFlag = false;
    double entry_x_m = 0.0, entry_y_m = 0.0, entry_z_m = 0.0;
    double entry_dx = 0.0, entry_dy = 0.0, entry_dz = 0.0;
    double exit_x_m = 0.0, exit_y_m = 0.0, exit_z_m = 0.0;
    double exit_dx = 0.0, exit_dy = 0.0, exit_dz = 0.0;
    double TrueScatteringAngle_rad = 0.0;
    double PathLengthInMaterial_m = 0.0;
    double EnergyLoss_GeV = 0.0;
    bool TransmissionFlag = false;
    bool StopFlag = false;
    std::vector<int> VoxelIDsTraversed;
    int NumberOfVoxelsCrossed = 0;

    void Clear() {
        EventID = -1; TrackID = -1; PrimaryFlag = false;
        entry_x_m = entry_y_m = entry_z_m = 0.0;
        entry_dx = entry_dy = entry_dz = 0.0;
        exit_x_m = exit_y_m = exit_z_m = 0.0;
        exit_dx = exit_dy = exit_dz = 0.0;
        TrueScatteringAngle_rad = 0.0;
        PathLengthInMaterial_m = 0.0;
        EnergyLoss_GeV = 0.0;
        TransmissionFlag = false; StopFlag = false;
        VoxelIDsTraversed.clear(); NumberOfVoxelsCrossed = 0;
    }
};

struct EventRecord {
    int64_t EventID = -1;
    std::vector<HitData> Hits;
    std::vector<GroundTruthData> Tracks;
};

#endif // DATASTRUCTURES_HH
