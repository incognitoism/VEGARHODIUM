#include "MaterialFactory.hh"
#include "G4NistManager.hh"
#include "G4Material.hh"
#include <mutex>

MaterialFactory::MaterialFactory() = default;
MaterialFactory::~MaterialFactory() = default;

G4Material* MaterialFactory::GetOrCreateMaterial(const std::string& name) {
    static std::mutex mtx;
    std::lock_guard<std::mutex> lock(mtx);

    auto it = cache.find(name);
    if (it != cache.end()) return it->second;

    G4NistManager* nist = G4NistManager::Instance();
    if (!nist) return nullptr;

    // Primary attempt: look up the material by the given name.
    G4Material* mat = nist->FindOrBuildMaterial(name);

    // Fallback: try the common Geant4 'G4_' prefix (e.g., "G4_WATER", "G4_Al").
    if (!mat) {
        std::string alt = std::string("G4_") + name;
        mat = nist->FindOrBuildMaterial(alt);
    }

    // If still not found, return nullptr (caller must handle).
    if (mat) cache[name] = mat;
    return mat;
}
