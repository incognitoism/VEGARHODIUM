#ifndef STEPPINGACTION_HH
#define STEPPINGACTION_HH

// SteppingAction.hh
// Handles per-step logic: detect first-in-target entry, accumulate voxel IDs,
// path length, and energy loss, and optionally detect exit steps and record exit info.
//
// NOTE:
// - Keep this method lightweight: only perform small operations and calls into EventAction.
// - If you need heavy work (string ops, HDF5), defer to EndOfEventAction.

#include "G4UserSteppingAction.hh"
#include "globals.hh"
#include "G4VPhysicalVolume.hh"
#include <string>

class EventAction;
class DetectorConstruction;

class SteppingAction : public G4UserSteppingAction {
public:
    // Pass pointers to EventAction (for buffering) and DetectorConstruction (for voxel mapping)
    explicit SteppingAction(EventAction* evtAction, DetectorConstruction* detCon);
    ~SteppingAction() override = default;

    // Called for every step
    void UserSteppingAction(const G4Step* step) override;

    // Helper to map step -> voxel index. Implemented in SteppingAction.cc using DetectorConstruction.
    int GetVoxelIndex(const G4Step* step) const;

    // Non-copyable
    SteppingAction(const SteppingAction&) = delete;
    SteppingAction& operator=(const SteppingAction&) = delete;

private:
    EventAction* fEventAction;                 // not owned
    DetectorConstruction* fDetectorConstruction; // not owned

    // Cached target logical volume pointer (optional) obtained from DetectorConstruction during construction
    G4VPhysicalVolume* targetPhysical = nullptr;
};

#endif // STEPPINGACTION_HH
