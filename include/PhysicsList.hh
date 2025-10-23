#ifndef PHYSICSLIST_HH
#define PHYSICSLIST_HH

// PhysicsList.hh
// Minimal wrapper to select and configure a Geant4 physics list.
// Designed to be swapped or extended for production (e.g. FTFP_BERT, QGSP_BIC).
//
// This header declares a thin adapter around G4VModularPhysicsList to keep
// the rest of the codebase independent of Geant4's exact physics class names.

#include "G4VModularPhysicsList.hh"
#include <string>
#include <memory>

class PhysicsList {
public:
    // ctor: accepts a short name (e.g. "FTFP_BERT") and any extra tuning parameters.
    explicit PhysicsList(const std::string& physicsListName = "FTFP_BERT");
    ~PhysicsList();

    // Install/return a pointer to the configured G4VModularPhysicsList.
    // Ownership: caller (main) registers this with G4RunManager.
    G4VModularPhysicsList* GetG4PhysicsList();

    // Allow runtime tweaks (e.g., EM step limits) before the run starts.
    void SetVerbose(int v);
    void SetCutsPerRegion(bool useRegionCuts);

    // Non-copyable
    PhysicsList(const PhysicsList&) = delete;
    PhysicsList& operator=(const PhysicsList&) = delete;

    // Return the chosen physics list name for metadata recording
    std::string GetPhysicsListName() const { return physicsListName; }

private:
    std::string physicsListName;
    std::unique_ptr<G4VModularPhysicsList> g4PhysicsList; // created in .cc
};

#endif // PHYSICSLIST_HH