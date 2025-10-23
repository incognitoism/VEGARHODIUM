// RunAction.cc
#include "RunAction.hh"
#include "IORecorder.hh"
#include "VersionInfo.hh"
#include "G4Run.hh"

RunAction::RunAction(IORecorder* recorder)
    : ioRecorder(recorder)
{}


RunAction::~RunAction() = default;

void RunAction::BeginOfRunAction(const G4Run*) {
    if (ioRecorder) ioRecorder->Initialize();
}

void RunAction::EndOfRunAction(const G4Run*) {
    if (ioRecorder) ioRecorder->Finalize();
}

void RunAction::SetVersionInfo(const VersionInfo& vinfo) {
    runVersionInfo = vinfo;
}
