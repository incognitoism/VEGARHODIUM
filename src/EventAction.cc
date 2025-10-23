// src/EventAction.cc
#include "EventAction.hh"
#include "IORecorder.hh"            // needed so we can call ioRecorder->WriteEvent()
#include "G4Event.hh"
#include "G4SystemOfUnits.hh"

#include <algorithm>
#include <utility>

// Constructor / destructor
EventAction::EventAction(IORecorder* recorder)
    : ioRecorder(recorder)
{
    // currentEvent already default-initialized
}

EventAction::~EventAction() = default;

// G4 callback: Begin of event
void EventAction::BeginOfEventAction(const G4Event* event)
{
    // Reset per-event buffers
    currentEvent.Hits.clear();
    currentEvent.Tracks.clear();
    currentEvent.EventID = event ? static_cast<int64_t>(event->GetEventID()) : -1;

    trackBuffer.clear();
    pathLengthBuffer_m.clear();
    energyLossBuffer_GeV.clear();
    voxelBuffer.clear();
}

// G4 callback: End of event
void EventAction::EndOfEventAction(const G4Event* /*event*/)
{
    // Finalize any remaining tracks
    for (auto &kv : trackBuffer) {
        FinalizeTrack(kv.first);
    }

    // (Removed check against nonexistent VersionInfo::version_string.)
    // If you want to attach run metadata to tracks, add a real field in VersionInfo
    // and handle it here.

    // Write event through IORecorder if present. Guard with mutex in case IORecorder is shared.
    if (ioRecorder) {
        std::lock_guard<std::mutex> lock(ioMutex);
        ioRecorder->WriteEvent(currentEvent);
    }
}

// Track lifecycle APIs
void EventAction::StartTrack(int64_t trackID)
{
    GroundTruthData gt;
    gt.TrackID = trackID;
    gt.EventID = currentEvent.EventID;
    trackBuffer[trackID] = std::move(gt);
    pathLengthBuffer_m[trackID] = 0.0;
    energyLossBuffer_GeV[trackID] = 0.0;
    voxelBuffer[trackID] = {};
}

void EventAction::RecordTrackEntry(int64_t trackID, const GroundTruthData& entry)
{
    trackBuffer[trackID] = entry;
    trackBuffer[trackID].TrackID = trackID;
    trackBuffer[trackID].EventID = currentEvent.EventID;
}

void EventAction::AppendVoxelID(int64_t trackID, int voxelID)
{
    voxelBuffer[trackID].push_back(voxelID);
}

void EventAction::AddPathLength(int64_t trackID, double dl_m)
{
    // accumulate; initialize if needed
    pathLengthBuffer_m[trackID] += dl_m;
}

void EventAction::AddEnergyLoss(int64_t trackID, double dE_GeV)
{
    energyLossBuffer_GeV[trackID] += dE_GeV;
}

void EventAction::RecordTrackExit(int64_t trackID, const GroundTruthData& exitInfo)
{
    auto &buf = trackBuffer[trackID];
    // copy exit coordinates/dirs into buf
    buf.exit_x_m = exitInfo.exit_x_m;
    buf.exit_y_m = exitInfo.exit_y_m;
    buf.exit_z_m = exitInfo.exit_z_m;
    buf.exit_dx = exitInfo.exit_dx;
    buf.exit_dy = exitInfo.exit_dy;
    buf.exit_dz = exitInfo.exit_dz;
    buf.TransmissionFlag = exitInfo.TransmissionFlag;
    buf.StopFlag = exitInfo.StopFlag;
}

std::vector<int> EventAction::FetchVoxelIDs(int64_t trackID) const
{
    auto it = voxelBuffer.find(trackID);
    if (it == voxelBuffer.end()) return {};
    return it->second;
}

bool EventAction::FetchTrackEntry(int64_t trackID, GroundTruthData& out) const
{
    auto it = trackBuffer.find(trackID);
    if (it == trackBuffer.end()) return false;
    out = it->second;
    return true;
}

void EventAction::FinalizeTrack(int64_t trackID)
{
    auto it = trackBuffer.find(trackID);
    if (it == trackBuffer.end()) return;

    GroundTruthData finalEntry = it->second;

    // Add accumulated path length and energy loss if present
    auto pit = pathLengthBuffer_m.find(trackID);
    if (pit != pathLengthBuffer_m.end()) {
        finalEntry.PathLengthInMaterial_m += pit->second;
    }
    auto eit = energyLossBuffer_GeV.find(trackID);
    if (eit != energyLossBuffer_GeV.end()) {
        finalEntry.EnergyLoss_GeV += eit->second;
    }

    // Move voxel list
    finalEntry.VoxelIDsTraversed = std::move(voxelBuffer[trackID]);
    finalEntry.NumberOfVoxelsCrossed = static_cast<int>(finalEntry.VoxelIDsTraversed.size());

    // Append to per-event tracks
    currentEvent.Tracks.push_back(std::move(finalEntry));

    // Clean up per-track temporary storage
    trackBuffer.erase(trackID);
    pathLengthBuffer_m.erase(trackID);
    energyLossBuffer_GeV.erase(trackID);
    voxelBuffer.erase(trackID);
}

void EventAction::AddHit(const HitData& hit)
{
    currentEvent.Hits.push_back(hit);
}

void EventAction::SetRunMetadata(const VersionInfo& vinfo)
{
    runVersionInfo = vinfo;
}
