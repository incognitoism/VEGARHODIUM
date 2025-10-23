#ifndef PRIMARYGENERATOR_HH
#define PRIMARYGENERATOR_HH

// PrimaryGenerator.hh
// Implements a configurable cosmic muon generator. Supports:
//  - Monoenergetic beam (debug)
//  - Parametric cosmic spectrum (Gaisser or power-law)
//  - Angular distribution (cos^n theta)
// The generator writes primary particles into the G4Event when called.
//
// Note: keep the generator deterministic under seed control for reproducibility.

#include "G4VUserPrimaryGeneratorAction.hh"
#include "globals.hh"
#include <string>

class PrimaryGenerator : public G4VUserPrimaryGeneratorAction {
public:
    PrimaryGenerator();
    ~PrimaryGenerator() override;

    // Configure the generator before runs
    void SetMonoEnergyGeV(double E) { monoEnergy_GeV = E; useMono = true; }
    void UseSpectrum(double emin_GeV, double emax_GeV);
    void SetAngularDistributionCosPower(double power) { cosPower = power; }

    // G4 override: generate primary for each event
    void GeneratePrimaries(G4Event* anEvent) override;

    // Set random seed externally (main.cc should call this to ensure reproducibility)
    void SetRNGSeed(uint64_t seed);

    // Accessors for debugging / metadata
    bool IsMono() const { return useMono; }
    double MonoEnergy() const { return monoEnergy_GeV; }
    double SpectrumMin() const { return spectrum_min_GeV; }
    double SpectrumMax() const { return spectrum_max_GeV; }

private:
    // Sampling helpers (implemented in .cc)
    double SampleEnergy_GeV();
    void SampleDirection(double& theta, double& phi);

    // Parameters
    bool useMono = false;
    double monoEnergy_GeV = 5.0;
    double spectrum_min_GeV = 1.0;
    double spectrum_max_GeV = 100.0;
    double cosPower = 2.0; // angular distribution ~ cos^cosPower(theta)

    // Internal RNG state (seeded externally)
    uint64_t rng_seed = 0;
};

#endif // PRIMARYGENERATOR_HH
