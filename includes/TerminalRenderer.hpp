#pragma once 
#include "EyeGenerator.hpp"
#include "Colorizer.hpp"
#include "EyeSpecs.hpp"

class TerminalRenderer {
 private:
  EyeSpec spec_;

 public:
  EyeGenerator generator;
  Colorizer colorizer;
  TerminalRenderer(const EyeSpec&);
  void Render();
  void SetEyeState(double, double, double);
  void SetPupilRadius(int);
  void ClearScreen();
};