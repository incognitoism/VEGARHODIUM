#ifndef RUNACTION_HH
#define RUNACTION_HH

#include "G4UserRunAction.hh"
#include "globals.hh"
#include "VersionInfo.hh"   // make sure this is the real header, not a forward-declare
#include <string>

class IORecorder;

class RunAction : public G4UserRunAction {
public:
    explicit RunAction(IORecorder* recorder = nullptr);
    ~RunAction() override;

    void BeginOfRunAction(const G4Run* aRun) override;
    void EndOfRunAction(const G4Run* aRun) override;

    void SetVersionInfo(const VersionInfo& vinfo);

    RunAction(const RunAction&) = delete;
    RunAction& operator=(const RunAction&) = delete;

private:
    IORecorder* ioRecorder; // not owned
    VersionInfo runVersionInfo;
};

#endif // RUNACTION_HH
