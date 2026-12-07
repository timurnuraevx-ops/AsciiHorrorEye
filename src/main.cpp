#include <iostream>
#include "EyeGenerator.hpp"
#include "EyeSpecs.hpp"
#include "Colorizer.hpp"
#include "GeometryFrame.hpp"
#include "TerminalRenderer.hpp"
#include "EyeAnimation.cpp"

int main() {
  LoadSpec load_spec("../config/config.json");
  EyeSpec eye_spec;
  load_spec.load_spec(eye_spec);
  EyeAnimation animation(eye_spec);
  animation.StartAnimation();
  return 0;
}