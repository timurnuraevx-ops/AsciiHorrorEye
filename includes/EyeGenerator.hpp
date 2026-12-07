#pragma once
#include <vector>
#include "GeometryFrame.hpp"
#include "EyeSpecs.hpp"

class EyeGenerator {
 private:
  EyeSpec spec_;

 public:
  std::vector<GeometryFrame> window_pixel_type;
  int width;
  int height;
  int bottom_ellypse_b;
  int top_ellypse_b;
  int ellypse_a;
  int eye_radius;
  int pupil_radius;
  int highlight_size;
  double openess;
  double x_dir;
  double y_dir;

  explicit EyeGenerator(const EyeSpec&, double, double, double);
  void DrawBackground();
  void DrawIris();
  void DrawEyelid();
  void DrawHighlight();
  void DrawPupil();
  void DrawSclera();
};