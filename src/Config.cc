// Config.cc
#include "Config.hh"
#include <fstream>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

bool LoadConfigFromJSON(const std::string& path, RunConfig& outConfig) {
    std::ifstream f(path);
    if (!f.is_open()) return false;

    json j;
    f >> j;

    outConfig.run_name = j.value("run_name", "vega_run");
    outConfig.seed = j.value("seed", 0);
    outConfig.num_events = j.value("num_events", 1000);
    outConfig.num_threads = j.value("num_threads", 4);
    outConfig.physics_list = j.value("physics_list", "FTFP_BERT");
    outConfig.output_prefix = j.value("output_prefix", "run_output");
    outConfig.use_hdf5 = j.value("use_hdf5", true);

    auto dets = j["detector_planes"];
    for (auto& d : dets) {
        DetectorPlaneConfig dp;
        dp.plane_id = d.value("plane_id", 0);
        dp.z_m = d.value("z_m", 0.0);
        dp.plane_size_x_m = d.value("plane_size_x_m", 1.0);
        dp.plane_size_y_m = d.value("plane_size_y_m", 1.0);
        outConfig.detector_planes.push_back(dp);
    }

    auto tgt = j["target"];
    outConfig.target.width_m = tgt.value("width_m", 1.0);
    outConfig.target.height_m = tgt.value("height_m", 1.0);
    outConfig.target.depth_m = tgt.value("depth_m", 1.0);
    outConfig.target.material_name = tgt.value("material_name", "Concrete");

    return true;
}
