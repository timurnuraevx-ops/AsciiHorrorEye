#pragma once
#include <random>
#include "EyeSpecs.hpp"
#include "EyeGenerator.hpp"
#include "GeometryFrame.hpp"

struct RGB {
  int r;
  int g;
  int b;
  RGB() = default;
  std::string MakeColorString() const;
};

struct Cell {
  RGB color;
  char symbol;
  Cell() = default;
};

class Colorizer {
 private:
  EyeSpec spec_;

 public:
  const EyeGenerator& generator;
  std::string symbols;
  std::string sclera_color_a;
  std::string sclera_color_b;
  std::string iris_color_a;
  std::string iris_color_b;
  std::string background_color;
  std::string highlight_color;
  std::string eyelid_color;
  std::vector<Cell> window;
  std::mt19937 gen;

  explicit Colorizer(const EyeSpec&, const EyeGenerator&);
  char ChooseSymbol(double);
  void DrawCell(int);
  void DrawWindow();
};