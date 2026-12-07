#pragma once
#include <termios.h>
#include <unistd.h>
#include <string>
#include "EyeSpecs.hpp"

class MouseController {
 private:
  EyeSpec spec_;
  std::string buffer_;
  struct termios old_settings_;

 public:
  int width;
  int height;
  double x_dir;
  double y_dir;
  MouseController(const EyeSpec&);
  void EnableMouseTracking();
  void DisableMouseTracking();
  bool ReadMouse();
};