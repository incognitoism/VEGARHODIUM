// TrackingAction.cc
#include "TrackingAction.hh"
#include "EventAction.hh"
#include "G4Track.hh"

TrackingAction::TrackingAction(EventAction* eventAction)
    : fEventAction(eventAction) {}

void TrackingAction::PreUserTrackingAction(const G4Track* track) {
    if (track->GetParentID() == 0)
        fEventAction->StartTrack(track->GetTrackID());
}

void TrackingAction::PostUserTrackingAction(const G4Track* track) {
    fEventAction->FinalizeTrack(track->GetTrackID());
}
