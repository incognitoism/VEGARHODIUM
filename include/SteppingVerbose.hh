#ifndef STEPPINGVERBOSE_HH
#define STEPPINGVERBOSE_HH

#include "G4SteppingVerbose.hh"
#include "globals.hh"

class SteppingVerbose : public G4SteppingVerbose {
public:
    SteppingVerbose();
    ~SteppingVerbose() override;

    // Override to control what gets printed at each step
    void StepInfo() override;

    // Nice-to-have: control verbosity level
    void SetVerboseLevel(int v) { verboseLevel = v; }

private:
    int verboseLevel = 0;
};

#endif // STEPPINGVERBOSE_HH

