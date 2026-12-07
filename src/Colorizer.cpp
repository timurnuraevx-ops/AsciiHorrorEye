#include <random>
#include "Colorizer.hpp"

std::string RGB::MakeColorString() const {
  std::string str = "\033[38;2;";
  std::string red = std::to_string(r);
  std::string green = std::to_string(g);
  std::string blue = std::to_string(b);
  return str + red + ';' + green + ';' + blue + 'm';
}

Colorizer::Colorizer(const EyeSpec& spec, const EyeGenerator& generator) 
          : spec_(spec), generator(generator), gen(std::random_device{}()) {
  symbols = spec.symbols;
  sclera_color_a = spec.sclera_color_a;
  sclera_color_b = spec.sclera_color_b;
  iris_color_a = spec.iris_color_a;
  iris_color_b = spec.iris_color_b;
  eyelid_color = spec.eyelid_color;
  background_color = spec.background_color;
  highlight_color = spec.highlight_color;
  window.resize(generator.height * generator.width);
}

char Colorizer::ChooseSymbol(double intensity) {
  int size = symbols.size();
  int num = static_cast<int>(intensity * (static_cast<double>(size) - 1)) - 1;
  if (num < 0) {
    num = 0;
  }
  int offset = 0;
  if (num == 0) {
    std::uniform_int_distribution dist(0, 1);
    offset = dist(gen);
  } else {
    std::uniform_int_distribution dist(-1, 1);
    offset = dist(gen);
  }
  return symbols[num + offset];
}

void Colorizer::DrawCell(int pixel_num) {
  GeometryFrame pixel = generator.window_pixel_type[pixel_num];
  char symbol = Colorizer::ChooseSymbol(pixel.intensity);
  int r = 0;
  int g = 0;
  int b = 0;
  if (pixel.pixel_type == PixelType::Background) {
    r = static_cast<int>(std::stoi(background_color.substr(0, 3))) * pixel.intensity;
    g = static_cast<int>(std::stoi(background_color.substr(3, 3))) * pixel.intensity;
    b = static_cast<int>(std::stoi(background_color.substr(6, 3))) * pixel.intensity;
  } else if (pixel.pixel_type == PixelType::Highlight) {
    r = static_cast<int>(std::stoi(highlight_color.substr(0, 3))) * pixel.intensity;
    g = static_cast<int>(std::stoi(highlight_color.substr(3, 3))) * pixel.intensity;
    b = static_cast<int>(std::stoi(highlight_color.substr(6, 3))) * pixel.intensity;
  } else if (pixel.pixel_type == PixelType::Iris) {
    double t = pixel.intensity;
    r = static_cast<int>(std::stoi(iris_color_a.substr(0, 3)) - 
            static_cast<int>((static_cast<double>(std::stoi(iris_color_a.substr(0, 3))) - static_cast<double>(std::stoi(iris_color_b.substr(0, 3)))) * t));
    g = static_cast<int>(std::stoi(iris_color_a.substr(3, 3)) - 
            static_cast<int>((static_cast<double>(std::stoi(iris_color_a.substr(3, 3))) - static_cast<double>(std::stoi(iris_color_b.substr(3, 3)))) * t));
    b = static_cast<int>(std::stoi(iris_color_a.substr(6, 3)) - 
            static_cast<int>((static_cast<double>(std::stoi(iris_color_a.substr(6, 3))) - static_cast<double>(std::stoi(iris_color_b.substr(6, 3)))) * t));
  } else if (pixel.pixel_type == PixelType::Sclera) {
    double t = pixel.intensity;
    r = static_cast<int>(std::stoi(sclera_color_a.substr(0, 3)) - 
            static_cast<int>((static_cast<double>(std::stoi(sclera_color_a.substr(0, 3))) - static_cast<double>(std::stoi(sclera_color_b.substr(0, 3)))) * t));
    g = static_cast<int>(std::stoi(sclera_color_a.substr(3, 3)) - 
            static_cast<int>((static_cast<double>(std::stoi(sclera_color_a.substr(3, 3))) - static_cast<double>(std::stoi(sclera_color_b.substr(3, 3)))) * t));
    b = static_cast<int>(std::stoi(sclera_color_a.substr(6, 3)) - 
            static_cast<int>((static_cast<double>(std::stoi(sclera_color_a.substr(6, 3))) - static_cast<double>(std::stoi(sclera_color_b.substr(6, 3)))) * t));
  } else if (pixel.pixel_type == PixelType::Eyelid) {
    r = static_cast<int>(std::stoi(eyelid_color.substr(0, 3))) * pixel.intensity;
    g = static_cast<int>(std::stoi(eyelid_color.substr(3, 3))) * pixel.intensity;
    b = static_cast<int>(std::stoi(eyelid_color.substr(6, 3))) * pixel.intensity;
  } else {
    r = 0;
    g = 0;
    b = 0;
  }
  RGB color;
  color.r = r;
  color.b = b;
  color.g = g;
  window[pixel_num].color = color;
  if (pixel.pixel_type == PixelType::Background) {
    window[pixel_num].symbol = symbols[0];
  } else if (pixel.pixel_type == PixelType::Pupil) {
    window[pixel_num].symbol = ' ';
  } else if (pixel.pixel_type == PixelType::Highlight) {
    window[pixel_num].symbol = symbols[symbols.size() - 1];
  } else {
    window[pixel_num].symbol = symbol;
  }
}

void Colorizer::DrawWindow() {
  for (int i = 0; i < static_cast<int>(window.size()); i++) {
    DrawCell(i);
  }
}