#include "DetectorMessenger.hh"
#include "DetectorConstruction.hh"

#include "G4UIdirectory.hh"
#include "G4UIcmdWithAString.hh"
#include "G4UIcmdWith3VectorAndUnit.hh"
#include "G4UIcmdWithoutParameter.hh"
#include "G4Tokenizer.hh"
#include "G4RunManager.hh"

// --- Constructor ---
// This is where we create all our custom commands, define what they do,
// and set their help text.
DetectorMessenger::DetectorMessenger(DetectorConstruction* det)
: G4UImessenger(), fDetectorConstruction(det)
{
    // Create a directory for our commands to keep them organized.
    // This creates the top-level "/VegaSim/" command directory.
    fVegaSimDir = new G4UIdirectory("/VegaSim/");
    fVegaSimDir->SetGuidance("UI commands specific to the VegaSim application.");

    // Create a subdirectory for detector-specific commands.
    fDetDir = new G4UIdirectory("/VegaSim/det/");
    fDetDir->SetGuidance("Detector construction control commands.");

    // Command to change the target material.
    // It takes one string argument.
    fTargetMatCmd = new G4UIcmdWithAString("/VegaSim/det/setTargetMaterial", this);
    fTargetMatCmd->SetGuidance("Select the material of the target block (e.g., G4_CONCRETE).");
    fTargetMatCmd->SetParameterName("MaterialName", false); // 'false' means the parameter is not optional
    fTargetMatCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    // Command to add a box-shaped air void.
    // It takes a G4ThreeVector and a unit. We'll parse it manually to handle two vectors.
    fVoidCmd = new G4UIcmdWith3VectorAndUnit("/VegaSim/det/addVoid", this);
    fVoidCmd->SetGuidance("Add an air void. Requires 2 arguments: size (X Y Z unit) and position (X Y Z unit).");
    fVoidCmd->AvailableForStates(G4State_PreInit, G4State_Idle);
    
    // Command to add a cylindrical steel rebar.
    fRebarCmd = new G4UIcmdWith3VectorAndUnit("/VegaSim/det/addRebar", this);
    fRebarCmd->SetGuidance("Add a steel rebar. Args: radius length 0 unit posX posY posZ unit");
    fRebarCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    // Command to clear all added anomalies.
    // It takes no parameters.
    fClearAnomaliesCmd = new G4UIcmdWithoutParameter("/VegaSim/det/clearAnomalies", this);
    fClearAnomaliesCmd->SetGuidance("Remove all voids and rebar from the target.");
    fClearAnomaliesCmd->AvailableForStates(G4State_PreInit, G4State_Idle);
}

// --- Destructor ---
// Deletes the command objects to prevent memory leaks when the program closes.
DetectorMessenger::~DetectorMessenger()
{
    delete fTargetMatCmd;
    delete fVoidCmd;
    delete fRebarCmd;
    delete fClearAnomaliesCmd;
    delete fDetDir;
    delete fVegaSimDir;
}

// --- SetNewValue Method ---
// This function is the heart of the messenger. It's called by Geant4 whenever a user
// types one of our custom commands. It checks which command was used and then
// calls the appropriate public function in the DetectorConstruction class.
void DetectorMessenger::SetNewValue(G4UIcommand* command, G4String newValue)
{
    if (command == fTargetMatCmd) {
        fDetectorConstruction->SetTargetMaterial(newValue);
    } 
    else if (command == fVoidCmd) {
        // G4UIcmdWith3VectorAndUnit is designed for one vector, but our command needs two (size and position).
        // A standard trick is to parse the input string manually using G4Tokenizer.
        G4Tokenizer next(newValue);
        G4double sx = StoD(next()); G4double sy = StoD(next()); G4double sz = StoD(next());
        G4String unit1 = next();
        G4double px = StoD(next()); G4double py = StoD(next()); G4double pz = StoD(next());
        G4String unit2 = next();
        fDetectorConstruction->AddVoid(G4ThreeVector(sx, sy, sz) * G4UIcommand::ValueOf(unit1), 
                                     G4ThreeVector(px, py, pz) * G4UIcommand::ValueOf(unit2));
    }
    else if (command == fRebarCmd) {
        G4Tokenizer next(newValue);
        G4double radius = StoD(next()); G4double length = StoD(next());
        next(); // Skip the 3rd vector component (it's a cylinder, so this value is ignored)
        G4String unit1 = next();
        G4double px = StoD(next()); G4double py = StoD(next()); G4double pz = StoD(next());
        G4String unit2 = next();
        fDetectorConstruction->AddRebar(radius * G4UIcommand::ValueOf(unit1), 
                                      length * G4UIcommand::ValueOf(unit1), 
                                      G4ThreeVector(px, py, pz) * G4UIcommand::ValueOf(unit2));
    }
    else if (command == fClearAnomaliesCmd) {
        fDetectorConstruction->ClearAnomalies();
    }

    // After changing the geometry, we MUST tell the RunManager that the world has changed
    // and needs to be rebuilt before the next run starts.
    G4RunManager::GetRunManager()->ReinitializeGeometry();
}

