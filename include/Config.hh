#ifndef CONFIG_HH
#define CONFIG_HH

#include <string>
#include <vector>

struct DetectorPlaneConfig {
    int plane_id = 0;
    double z_m = 0.0;           // position in world frame
    double plane_size_x_m = 1.0;
    double plane_size_y_m = 1.0;
    double segmentation_x_m = 0.01; // pixel / strip pitch (approx)
    double segmentation_y_m = 0.01;
};

struct TargetGeometryConfig {
    double width_m = 1.0;
    double height_m = 1.0;
    double depth_m = 1.0;
    // voxel grid (optional)
    int voxels_x = 64;
    int voxels_y = 64;
    int voxels_z = 64;
    std::string material_name = "Concrete";
    double material_density_g_cm3 = 2.3; // optional convenience field
};

struct RunConfig {
    std::string run_name = "vega_run";
    int64_t seed = 0;
    int num_events = 1000;
    bool multithread = true;
    int num_threads = 4;
    std::string physics_list = "FTFP_BERT";

    // Detector planes in order (top -> bottom)
    std::vector<DetectorPlaneConfig> detector_planes;

    // Target geometry
    TargetGeometryConfig target;

    // Output
    std::string output_prefix = "run_output";
    bool use_hdf5 = true;

    // Primary generator options
    bool use_monoenergetic = false;
    double mono_energy_GeV = 5.0;
    double muon_spectrum_min_GeV = 1.0;
    double muon_spectrum_max_GeV = 100.0;
};

#endif // CONFIG_HH