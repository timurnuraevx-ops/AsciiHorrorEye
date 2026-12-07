#pragma once
#include <fstream>
#include <nlohmann/json.hpp>
#include <string>

class EyeSpec {
 public:
  int width;
  int height;
  int bottom_ellypse_b;
  int top_ellypse_b;
  int ellypse_a;
  int eye_radius;
  int highlight_size;
  int pupil_radius;
  int fps;
  int blink_shots;
  int shots_before_blink;
  int shots_before_tremble;
  int tremble_shots;
  std::string sclera_color_a;
  std::string sclera_color_b;
  std::string background_color;
  std::string highlight_color;
  std::string iris_color_a;
  std::string iris_color_b;
  std::string symbols;
  std::string eyelid_color;
};

class LoadSpec {
 private:
  std::string config_file_name_;
 
 public:
  LoadSpec(const std::string);
  void load_spec(EyeSpec&);
};
