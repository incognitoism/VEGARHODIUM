#ifndef DETECTORMESSENGER_HH
#define DETECTORMESSENGER_HH

#include "G4UImessenger.hh"
#include "globals.hh"

// Forward declarations to speed up compilation
class DetectorConstruction;
class G4UIdirectory;
class G4UIcmdWithAString;
class G4UIcmdWith3VectorAndUnit;
class G4UIcmdWithoutParameter;

// The DetectorMessenger class inherits from G4UImessenger, which gives it
// the ability to process commands.
class DetectorMessenger : public G4UImessenger {
public:
    // The constructor takes a pointer to the DetectorConstruction so it
    // knows which object to send the commands to.
    DetectorMessenger(DetectorConstruction* det);
    ~DetectorMessenger() override;

    // This is the main method that Geant4 calls when one of our custom commands is used.
    void SetNewValue(G4UIcommand* command, G4String newValue) override;

private:
    DetectorConstruction* fDetectorConstruction;
    G4UIdirectory* fVegaSimDir;
    G4UIdirectory* fDetDir;

    // Pointers to the command objects we will create
    G4UIcmdWithAString* fTargetMatCmd;
    G4UIcmdWith3VectorAndUnit* fVoidCmd;
    G4UIcmdWith3VectorAndUnit* fRebarCmd;
    G4UIcmdWithoutParameter* fClearAnomaliesCmd;
};
#endif