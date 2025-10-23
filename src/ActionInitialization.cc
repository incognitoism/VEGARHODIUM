#include "ActionInitialization.hh"
#include "PrimaryGeneratorAction.hh"
#include "RunAction.hh"
#include "EventAction.hh"
#include "SteppingAction.hh"
#include "TrackingAction.hh"
#include "DetectorConstruction.hh"

// ctor / dtor
ActionInitialization::ActionInitialization(DetectorConstruction* det)
  : G4VUserActionInitialization(), fDetConstruction(det)
{ }

ActionInitialization::~ActionInitialization() = default;

// Build() is const in Geant4's interface; create objects and register them.
// Make sure types you pass match Geant4's overloaded SetUserAction signatures.
void ActionInitialization::Build() const {
    // Primary generator (must be a G4VUserPrimaryGeneratorAction)
    SetUserAction(new PrimaryGeneratorAction());

    // Run and Event actions
    RunAction* runAct = new RunAction(/* optional IORecorder ptr */);
    SetUserAction(runAct); // matches G4UserRunAction*

    EventAction* evtAct = new EventAction(/* optional IORecorder ptr */);
    SetUserAction(evtAct); // matches G4UserEventAction*

    // Tracking/stepping/others - use correct constructors and pass pointers
    SetUserAction(new TrackingAction(evtAct));
    SetUserAction(new SteppingAction(evtAct, fDetConstruction)); // matches your SteppingAction(EventAction*, DetectorConstruction*)
}
