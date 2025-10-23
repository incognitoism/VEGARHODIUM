#ifndef PRIMARYGENERATORACTION_HH
#define PRIMARYGENERATORACTION_HH

#include "G4VUserPrimaryGeneratorAction.hh"
#include "G4ThreeVector.hh"
#include "G4ParticleGun.hh"
#include "globals.hh"

#include <string>

/**
 * PrimaryGeneratorAction.hh
 * -------------------------
 * This class defines how primary particles (e.g., muons, electrons, etc.)
 * are generated in the simulation.
 *
 * You can customize:
 *   - Particle type (muon, proton, etc.)
 *   - Initial position / direction
 *   - Energy distribution
 *
 * In batch runs, this class defines the “input beam” for every event.
 */
class G4Event;
class G4ParticleGun;

class PrimaryGeneratorAction : public G4VUserPrimaryGeneratorAction
{
public:
    PrimaryGeneratorAction();
    ~PrimaryGeneratorAction() override;

    // This is called once per event — defines the primary particle(s)
    void GeneratePrimaries(G4Event* anEvent) override;

    // Helper setters for configuration flexibility
    void SetParticleType(const std::string& name);
    void SetEnergy(G4double energy);
    void SetDirection(const G4ThreeVector& dir);
    void SetPosition(const G4ThreeVector& pos);

private:
    G4ParticleGun* fParticleGun;  // responsible for firing the primary particle

    // Default beam properties
    std::string fParticleName;
    G4double    fEnergy_GeV;
    G4ThreeVector fDirection;
    G4ThreeVector fPosition;
};

#endif // PRIMARYGENERATORACTION_HH
