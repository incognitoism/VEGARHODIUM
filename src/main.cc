/*
  VegaSim main runner — fixed full version.
  ✅ Registers detector, physics (via factory), and actions (with detector pointer)
  ✅ Produces run_metadata.json in the output dir
  ✅ Supports both --macro and --events usage
*/

#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include <sys/stat.h>

// Geant4 core includes
#include "G4RunManagerFactory.hh"
#include "G4UImanager.hh"
#include "G4PhysListFactory.hh"
#include "G4VModularPhysicsList.hh"

// Project headers
#include "DetectorConstruction.hh"
#include "ActionInitialization.hh"

static bool ensure_dir(const std::string &path) {
    struct stat info;
    if (stat(path.c_str(), &info) == 0 && (info.st_mode & S_IFDIR))
        return true;
#if defined(_WIN32)
    return _mkdir(path.c_str()) == 0;
#else
    return mkdir(path.c_str(), 0755) == 0;
#endif
}

static std::string now_iso8601() {
    std::time_t t = std::time(nullptr);
    char buf[64];
    std::strftime(buf, sizeof(buf), "%Y-%m-%dT%H:%M:%SZ", std::gmtime(&t));
    return buf;
}

int main(int argc, char** argv) {
    std::string macro_file;
    std::string out_dir = "out_local";
    int events = -1;
    bool verbose = false;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if ((arg == "-m" || arg == "--macro") && i + 1 < argc) macro_file = argv[++i];
        else if ((arg == "--events" || arg == "--beamOn") && i + 1 < argc) events = std::stoi(argv[++i]);
        else if ((arg == "--output" || arg == "-o") && i + 1 < argc) out_dir = argv[++i];
        else if (arg == "--verbose" || arg == "-v") verbose = true;
    }

    ensure_dir(out_dir);

    std::ofstream meta(out_dir + "/run_metadata.json");
    meta << "{\n"
         << "  \"timestamp\": \"" << now_iso8601() << "\",\n"
         << "  \"macro\": \"" << macro_file << "\",\n"
         << "  \"events_requested\": " << (events < 0 ? 0 : events) << ",\n"
         << "  \"verbose\": " << (verbose ? "true" : "false") << "\n"
         << "}\n";
    meta.close();

    if (verbose) std::cout << "Starting VegaSim with Geant4 core..." << std::endl;

    // Create the RunManager
    auto* runManager = G4RunManagerFactory::CreateRunManager();

    // Register detector construction
    auto* det = new DetectorConstruction();
    runManager->SetUserInitialization(det);

    // Register physics list using the Geant4 factory (ensures proper G4 type)
    G4PhysListFactory factory;
    G4VModularPhysicsList* phys = factory.GetReferencePhysList("FTFP_BERT");
    if (!phys) {
        std::cerr << "Failed to load FTFP_BERT physics list. Aborting." << std::endl;
        delete runManager;
        return 1;
    }
    runManager->SetUserInitialization(phys);

    // Register user actions (pass detector pointer as required by ctor)
    runManager->SetUserInitialization(new ActionInitialization(det));

    // Initialize the kernel
    runManager->Initialize();

    // ----- AUTO-RUN FOR LOCAL SMOKE TEST (temporary) -----
    // Force Geant4 to initialize and execute a small number of events
    // (useful when piping/macros are not being respected). Remove when done.
    G4UImanager* ui = G4UImanager::GetUIpointer();
    ui->ApplyCommand("/run/initialize");
    ui->ApplyCommand("/run/beamOn 10");
    // ------------------------------------------------------

    // Get UI manager
    auto* UImanager = G4UImanager::GetUIpointer();

    if (!macro_file.empty()) {
        if (verbose) std::cout << "Executing macro: " << macro_file << std::endl;
        UImanager->ApplyCommand("/control/execute " + macro_file);
    }

    if (events > 0) {
        if (verbose) std::cout << "Starting beamOn with " << events << " events." << std::endl;
        UImanager->ApplyCommand("/run/beamOn " + std::to_string(events));
    }

    delete runManager;
    if (verbose) std::cout << "Run complete. Metadata written to " << out_dir << std::endl;
    return 0;
}
