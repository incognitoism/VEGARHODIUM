#ifndef SENSITIVEDETECTOR_HH
#define SENSITIVEDETECTOR_HH

// SensitiveDetector.hh
// Clean, authoritative header for the sensitive detector.

#include "G4VSensitiveDetector.hh"
#include "G4THitsCollection.hh"
#include "globals.hh"
#include "DataStructures.hh"   // declare HitData here so allocation is allowed in .cc
#include <vector>
#include <string>

class SensitiveDetector : public G4VSensitiveDetector {
public:
    // single-arg constructor is fine; second arg optional for custom collection name
    explicit SensitiveDetector(const G4String& name, const G4String& hitsCollectionName = "VegaHitsCollection");
    ~SensitiveDetector() override;

    void Initialize(G4HCofThisEvent* hce) override;
    G4bool ProcessHits(G4Step* aStep, G4TouchableHistory* hist) override;
    void EndOfEvent(G4HCofThisEvent* hce) override;

    SensitiveDetector(const SensitiveDetector&) = delete;
    SensitiveDetector& operator=(const SensitiveDetector&) = delete;

private:
    // store one or more collection names; Geant4 expects G4String (typedef std::string)
    std::vector<G4String> hitsCollectionName_;
    G4THitsCollection<HitData>* hitsCollection_ = nullptr;
};

#endif // SENSITIVEDETECTOR_HH
