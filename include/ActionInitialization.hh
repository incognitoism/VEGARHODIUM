#ifndef ACTIONINITIALIZATION_HH
#define ACTIONINITIALIZATION_HH 

#include "G4VUserActionInitialization.hh"
#include "globals.hh"

class DetectorConstruction;

class ActionInitialization : public G4VUserActionInitialization
{
    public:
        ActionInitialization(DetectorConstruction* det);
        ~ActionInitialization() override;

        void Build() const override;

    private:
        DetectorConstruction* fDetConstruction;
};

#endif