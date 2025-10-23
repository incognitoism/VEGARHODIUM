#ifndef IORECORDER_HH
#define IORECORDER_HH

#include <string>
#include <memory>
#include <vector> 
#include <cstdint>
#include "DataStructures.hh"

class IORecorder {
public:
    IORecorder(const std::string& out_prefix, bool use_hdf5 = true);
    ~IORecorder();

    bool Initialize();
    bool WriteEvent(const EventRecord& event);
    
    bool Finalize();

    void SetRunMetadata(const std::string& git_commit,
                        const std::string& geant4_version,
                        const std::string& physics_list,
                        const std::string& geometry_hash,
                        uint64_t rng_seed);

    // Optional: produce a small diagnostic file (CSV) for quick debugging
    bool WriteDebugCSV(const EventRecord& event);

    // Disable copy/move semantics
    IORecorder(const IORecorder&) = delete;
    IORecorder& operator=(const IORecorder&) = delete;
    IORecorder(IORecorder&&) = delete;
    IORecorder& operator=(IORecorder&&) = delete;

private:
    struct Impl;
    std::unique_ptr<Impl> pimpl_;
};

#endif