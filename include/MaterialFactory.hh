#ifndef MATERIALFACTORY_HH
#define MATERIALFACTORY_HH

#include <string>
#include <unordered_map>

class G4Material;

class MaterialFactory {
public:
    MaterialFactory();
    ~MaterialFactory();

    G4Material* GetOrCreateMaterial(const std::string& name);

private:
    std::unordered_map<std::string, G4Material*> cache;
};

#endif // MATERIALFACTORY_HH
