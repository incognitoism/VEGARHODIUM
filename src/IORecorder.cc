// IORecorder.cc
#include "IORecorder.hh"
#include "IOHelpers.hh"
#include <fstream>
#include <iostream>

struct IORecorder::Impl {
    std::string prefix;
    bool useHDF5;
    std::ofstream csv;
};

IORecorder::IORecorder(const std::string& out_prefix, bool use_hdf5)
    : pimpl_(std::make_unique<Impl>()) {
    pimpl_->prefix = out_prefix;
    pimpl_->useHDF5 = use_hdf5;
}

IORecorder::~IORecorder() = default;

bool IORecorder::Initialize() {
    if (!pimpl_->useHDF5) {
        pimpl_->csv.open(pimpl_->prefix + "_events.csv");
        if (!pimpl_->csv.is_open()) return false;
        pimpl_->csv << "EventID,TrackID,EntryX,EntryY,EntryZ,ExitX,ExitY,ExitZ,EnergyLoss_GeV\n";
    }
    return true;
}

bool IORecorder::WriteEvent(const EventRecord& event) {
    if (!pimpl_->csv.is_open()) return false;
    for (const auto& track : event.Tracks) {
        pimpl_->csv << event.EventID << ","
                    << track.TrackID << ","
                    << track.entry_x_m << ","
                    << track.entry_y_m << ","
                    << track.entry_z_m << ","
                    << track.exit_x_m << ","
                    << track.exit_y_m << ","
                    << track.exit_z_m << ","
                    << track.EnergyLoss_GeV << "\n";
    }
    return true;
}

bool IORecorder::Finalize() {
    if (pimpl_->csv.is_open()) {
        pimpl_->csv.close();
        IOHelpers::WriteMetadataJSON(pimpl_->prefix + "_metadata.json", "{}");
    }
    return true;
}

void IORecorder::SetRunMetadata(const std::string&, const std::string&, const std::string&,
                                const std::string&, uint64_t) {}

bool IORecorder::WriteDebugCSV(const EventRecord&) { return true; }
