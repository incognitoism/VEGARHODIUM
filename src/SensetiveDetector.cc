#include "SensitiveDetector.hh"
#include "G4SDManager.hh"
#include "G4HCofThisEvent.hh"
#include "G4Step.hh"
#include "G4TouchableHistory.hh"
#include "G4SystemOfUnits.hh"    // ns, m, GeV, MeV
#include "G4ThreeVector.hh"
#include "G4Track.hh"
#include "G4VProcess.hh"
#include "G4ios.hh"

// Constructor — accepts optional collection name and stores it in the vector.
SensitiveDetector::SensitiveDetector(const G4String& name, const G4String& hitsCollectionName)
  : G4VSensitiveDetector(name),
    hitsCollection_(nullptr)
{
    hitsCollectionName_.clear();
    hitsCollectionName_.push_back(hitsCollectionName);
}

SensitiveDetector::~SensitiveDetector() = default;

void SensitiveDetector::Initialize(G4HCofThisEvent* hce) {
    // create hits collection and register it
    hitsCollection_ = new G4THitsCollection<HitData>(SensitiveDetectorName, hitsCollectionName_[0]);

    G4SDManager* sdman = G4SDManager::GetSDMpointer();
    G4int hcID = sdman->GetCollectionID(hitsCollectionName_[0]);
    if (hcID < 0) {
        sdman->AddNewCollection(SensitiveDetectorName, hitsCollectionName_[0]);
        hcID = sdman->GetCollectionID(hitsCollectionName_[0]);
    }
    if (hcID >= 0 && hce) hce->AddHitsCollection(hcID, hitsCollection_);
}

G4bool SensitiveDetector::ProcessHits(G4Step* step, G4TouchableHistory* ) {
    if (!step) return false;

    // allocate full HitData (DataStructures.hh included in header)
    auto* hit = new HitData();

    // Fill fields (convert units)
    hit->HitID = 0;
    hit->TimeStamp_ns = step->GetPreStepPoint()->GetGlobalTime() / ns;

    auto pos = step->GetPreStepPoint()->GetPosition();
    hit->x_m = pos.x() / m;
    hit->y_m = pos.y() / m;
    hit->z_m = pos.z() / m;

    auto mom = step->GetPreStepPoint()->GetMomentum();
    hit->px_GeV = mom.x() / GeV;
    hit->py_GeV = mom.y() / GeV;
    hit->pz_GeV = mom.z() / GeV;
    hit->p_GeV  = step->GetPreStepPoint()->GetTotalEnergy() / GeV;
    hit->KineticEnergy_GeV = step->GetPreStepPoint()->GetKineticEnergy() / GeV;

    hit->HitCharge = step->GetTotalEnergyDeposit() / MeV;

    if (hitsCollection_) hitsCollection_->insert(hit);
    else delete hit;

    return true;
}

void SensitiveDetector::EndOfEvent(G4HCofThisEvent* ) {
    // nothing required for now
}
