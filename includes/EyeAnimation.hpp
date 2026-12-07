#pragma once
#include "EyeGenerator.hpp"
#include "EyeSpecs.hpp"
#include "TerminalRenderer.hpp"
#include "Colorizer.hpp"
#include "MouseController.hpp"

class EyeAnimation {
 private:
  EyeSpec spec_;

 public:
  TerminalRenderer terminal;
  int fps;
  bool is_blinking;
  int blink_shots;
  bool blink_closing;
  int shots_before_blink;
  int blink_cnt;
  int tremble_shots;
  int shots_before_tremble;
  int tremble_cnt;
  bool is_trembling;
  MouseController mouse;
  double x_dir;
  double y_dir;
  std::mt19937 gen;

  EyeAnimation(const EyeSpec& spec);
  void UpdateMovement();
  void StartAnimation();
};