#ifndef EVENTACTION_HH
#define EVENTACTION_HH

// EventAction.hh
// Collects per-event hits and per-track ground truth. Responsible for
// accumulating data during SteppingAction/TrackingAction and calling IORecorder
// to persist the event at EndOfEventAction.
//
// Threading model:
// - In Geant4 MT, each worker thread runs events independently; EventAction
//   objects are per-run but executed in the worker thread context. Avoid global
//   shared state here. IORecorder writes should be done by a single writer or
//   made thread-safe (prefer buffering per-thread then centralized flush).

#include "G4UserEventAction.hh"
#include "globals.hh"
#include <vector>
#include <unordered_map>
#include <mutex>
#include "DataStructures.hh"
#include "VersionInfo.hh"


class IORecorder; // forward

class EventAction : public G4UserEventAction {
public:
    explicit EventAction(IORecorder* recorder = nullptr);
    ~EventAction() override;

    // G4 callbacks
    void BeginOfEventAction(const G4Event* event) override;
    void EndOfEventAction(const G4Event* event) override;

    // Track lifecycle APIs used by SteppingAction / TrackingAction
    // Start a new track (initialize per-track containers)
    void StartTrack(int64_t trackID);

    // Record the first in-target entry for a track
    void RecordTrackEntry(int64_t trackID, const GroundTruthData& entry);

    // Append voxel id for a track (called from SteppingAction)
    void AppendVoxelID(int64_t trackID, int voxelID);

    // Add path length and energy loss accumulators (per-step)
    void AddPathLength(int64_t trackID, double dl_m);
    void AddEnergyLoss(int64_t trackID, double dE_GeV);

    // Record exit info (called when leaving target)
    void RecordTrackExit(int64_t trackID, const GroundTruthData& exitInfo);

    // Fetch collected voxel ids for a track (used by TrackingAction)
    std::vector<int> FetchVoxelIDs(int64_t trackID) const;

    // Fetch recorded entry (if any)
    bool FetchTrackEntry(int64_t trackID, GroundTruthData& out) const;

    // Finalize a track and append to per-event Tracks vector (called by tracking or end of event)
    void FinalizeTrack(int64_t trackID);

    // Add a raw hit (from detector sensitive detector or stepping) — used to collect hit list
    void AddHit(const HitData& hit);

    // Set run-level metadata (copied to per-event GroundTruthData on finalize)
    void SetRunMetadata(const VersionInfo& vinfo);

private:
    // Per-event buffer
    EventRecord currentEvent;

    // Temporary per-track working storage (map trackID -> partial GT)
    std::unordered_map<int64_t, GroundTruthData> trackBuffer;

    // Per-track accumulators for path length & energy loss
    std::unordered_map<int64_t, double> pathLengthBuffer_m;
    std::unordered_map<int64_t, double> energyLossBuffer_GeV;

    // Per-track voxel lists
    std::unordered_map<int64_t, std::vector<int>> voxelBuffer;

    // Pointer to IO writer (not owned). Prefer single writer in the main thread, or guard write with mutex.
    IORecorder* ioRecorder;

    // Run-level metadata to attach to tracks at finalize
    VersionInfo runVersionInfo;

    // If IORecorder is shared across threads, guard writes with this mutex.
    mutable std::mutex ioMutex;
};

#endif // EVENTACTION_HH
