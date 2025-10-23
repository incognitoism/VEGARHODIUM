#include "PrimaryGeneratorAction.hh"

#include "G4ParticleGun.hh"
#include "G4ParticleTable.hh"
#include "G4ParticleDefinition.hh"
#include "G4SystemOfUnits.hh"
#include "Randomize.hh" // Geant4's random number generator header
#include <cmath>       // For std::pow

// --- Constructor ---
// This is where we set up the particle gun with default properties.
PrimaryGeneratorAction::PrimaryGeneratorAction()
 : G4VUserPrimaryGeneratorAction()
{
    // The gun will shoot 1 particle per event by default.
    fParticleGun = new G4ParticleGun(1);

    // Set up the default particle properties. These can be overridden per-event.
    G4ParticleTable* particleTable = G4ParticleTable::GetParticleTable();
    G4ParticleDefinition* particle = particleTable->FindParticle("mu-");
    fParticleGun->SetParticleDefinition(particle);
    // Set the default momentum direction to be straight down the Z-axis.
    fParticleGun->SetParticleMomentumDirection(G4ThreeVector(0., 0., 1.));
}

// --- Destructor ---
// Frees the memory allocated for the particle gun.
PrimaryGeneratorAction::~PrimaryGeneratorAction()
{
    delete fParticleGun;
}

// --- GeneratePrimaries Method ---
// This function is called automatically by Geant4 at the beginning of each event.
// We set the particle's energy and starting position here to simulate a wide beam
// of cosmic ray muons.
void PrimaryGeneratorAction::GeneratePrimaries(G4Event* anEvent)
{
    // --- Set a realistic energy spectrum for cosmic ray muons ---
    // The energy spectrum of cosmic muons can be approximated by a power law.
    // We use the inverse transform sampling method to generate random energies
    // that follow this distribution, E = E_min * U^(-1/gamma), where U is a
    // uniform random number and gamma is the spectral index (~2.7).
    G4double energy = -1.;
    G4double minEnergy = 1.0 * GeV; // Set a minimum energy to avoid low-energy issues.
    G4double gamma = 2.7;
    
    // Sample until we get an energy within a reasonable range (e.g., < 1 TeV)
    // to prevent extremely high-energy, unphysical events.
    while (energy < minEnergy || energy > 1.0 * TeV) {
      energy = minEnergy / std::pow(G4UniformRand(), 1.0 / gamma);
    }
    fParticleGun->SetParticleEnergy(energy);

    // --- Set a random starting position to simulate a uniform flux ---
    // The plane size (1.5m) is chosen to be slightly larger than the detector.
    G4double size = 1.5 * m;
    G4double x0 = size * (G4UniformRand() - 0.5); // Random x in [-0.75m, 0.75m]
    G4double y0 = size * (G4UniformRand() - 0.5); // Random y in [-0.75m, 0.75m]
    G4double z0 = -2.0 * m; // Start 2 meters above the origin (well above the first detector).

    fParticleGun->SetParticlePosition(G4ThreeVector(x0, y0, z0));

    // Create the primary vertex (the starting point of the track) for this event.
    // This effectively "fires" the gun with the properties we just set.
    fParticleGun->GeneratePrimaryVertex(anEvent);
}