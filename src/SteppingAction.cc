// src/SteppingAction.cc
#include "SteppingAction.hh"
#include "EventAction.hh"
#include "DetectorConstruction.hh"

#include "G4Step.hh"
#include "G4Track.hh"
#include "G4TouchableHandle.hh"
#include "G4VPhysicalVolume.hh"
#include "G4StepPoint.hh"
#include "G4SystemOfUnits.hh"

#include <string>

SteppingAction::SteppingAction(EventAction* evtAct, DetectorConstruction* det)
    : G4UserSteppingAction(),
      fEventAction(evtAct),
      fDetectorConstruction(det)
{
}

// Note: destructor is defaulted in the header; do NOT define it again here.

void SteppingAction::UserSteppingAction(const G4Step* step)
{
    if (!step) return;

    const G4StepPoint* prePoint = step->GetPreStepPoint();
    if (!prePoint) return;

    G4TouchableHandle touchable = prePoint->GetTouchableHandle();
    if (!touchable) return;

    const G4VPhysicalVolume* physVol = touchable->GetVolume();
    if (!physVol) return;

    // copy name into a local std::string to avoid possible dangling refs
    std::string volumeName = physVol->GetName();

    if (volumeName == "TargetPV") {
        const G4Track* track = step->GetTrack();
        if (track && fEventAction) {
            long long trackID = static_cast<long long>(track->GetTrackID());
            double dE_MeV = step->GetTotalEnergyDeposit() / MeV;
            double dl_m = step->GetStepLength() / m;

            // If EventAction is shared across threads these calls must be thread-safe.
            fEventAction->AddEnergyLoss(trackID, dE_MeV);
            fEventAction->AddPathLength(trackID, dl_m);
        }
    }
}
