#include <iostream>
#include "TerminalRenderer.hpp"
#include "Colorizer.hpp"
#include "EyeSpecs.hpp"

TerminalRenderer::TerminalRenderer(const EyeSpec& spec) : spec_(spec), generator(spec, 1.0, 0.0, 0.0), colorizer(spec, generator) {
}

void TerminalRenderer::Render() {
  generator.DrawBackground();
  generator.DrawSclera();
  generator.DrawIris();
  generator.DrawPupil();
  generator.DrawHighlight();
  generator.DrawEyelid();
  colorizer.DrawWindow();
  std::cout << "\033[H";
  for (int y = 0; y < generator.height; y++) {
    for (int x = 0; x < generator.width; x++) {
       int index = y * generator.width + x;
       std::cout << colorizer.window[index].color.MakeColorString();
       std::cout << colorizer.window[index].symbol;
    }
    std::cout << "\n";
  }
  std::cout << "\033[0m";
}

void TerminalRenderer::SetEyeState(double openess, double x_dir, double y_dir) {
  generator.openess = openess;
  generator.x_dir = x_dir;
  generator.y_dir = y_dir;
}

void TerminalRenderer::ClearScreen() {
    std::cout << "\033[?25l";
    std::cout << "\033[2J\033[H";
}

void TerminalRenderer::SetPupilRadius(int radius) {
  generator.pupil_radius = radius;
}