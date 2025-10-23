#ifndef TRACKINGATION_HH
#define TRACKINGATION_HH

#include "G4UserTrackingAction.hh"
#include "globals.hh"

class EventAction; 
class TrackingAction : public G4UserTrackingAction
{
public:
    explicit TrackingAction(EventAction* eventAction);
    ~TrackingAction() override = default;

    //thread for tracking initial 

    void PreUserTrackingAction(const G4Track* aTrack) override;

    void PostUserTrackingAction(const G4Track* aTrack) override;

    //prevent accidental slicing 

    TrackingAction(const TrackingAction&) = delete;
    TrackingAction& operator=(const TrackingAction&) = delete;
    TrackingAction(TrackingAction&&) = delete;
    TrackingAction& operator=(TrackingAction&&) = delete;

    private:
    EventAction* fEventAction; //not owned 
};  

#endif 