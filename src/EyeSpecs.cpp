#include <fstream>
#include <nlohmann/json.hpp>
#include <string>
#include "EyeSpecs.hpp"

LoadSpec::LoadSpec(const std::string config_file_name) : config_file_name_(config_file_name) {
};

void LoadSpec::load_spec(EyeSpec& spec) {
  std::ifstream file(config_file_name_);
  nlohmann::json json;
  file >> json;
  spec.width = json["window"]["width"].get<int>();
  spec.height = json["window"]["height"].get<int>();
  spec.bottom_ellypse_b = json["geometry"]["bottom ellypse b"].get<int>();
  spec.top_ellypse_b = json["geometry"]["top ellypse b"].get<int>();
  spec.ellypse_a = json["geometry"]["ellypse a"].get<int>();
  spec.eye_radius = json["geometry"]["eye radius"].get<int>();
  spec.highlight_size = json["geometry"]["highlight size"].get<int>();
  spec.pupil_radius = json["geometry"]["pupil radius"].get<int>();
  spec.sclera_color_a = json["Stilistics"]["sclera"]["a"].get<std::string>();
  spec.sclera_color_b = json["Stilistics"]["sclera"]["b"].get<std::string>();
  spec.background_color = json["Stilistics"]["background"].get<std::string>();
  spec.highlight_color = json["Stilistics"]["highlight"].get<std::string>();
  spec.iris_color_a = json["Stilistics"]["iris"]["a"].get<std::string>();
  spec.iris_color_b = json["Stilistics"]["iris"]["b"].get<std::string>();
  spec.symbols = json["Stilistics"]["symbols"].get<std::string>();
  spec.eyelid_color = json["Stilistics"]["eyelid"].get<std::string>();
  spec.fps = json["Animation"]["fps"].get<int>();
  spec.blink_shots = json["Animation"]["blink shots"].get<int>();
  spec.shots_before_blink = json["Animation"]["shots before blink"].get<int>();
  spec.shots_before_tremble = json["Animation"]["shots before tremble"].get<int>();
  spec.tremble_shots = json["Animation"]["tremble shots"].get<int>();
}