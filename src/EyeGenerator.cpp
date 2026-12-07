#include <cstdint>
#include <cmath>
#include <algorithm>
#include "GeometryFrame.hpp"
#include "EyeGenerator.hpp"

EyeGenerator::EyeGenerator(const EyeSpec& spec, double openess, double x_dir, double y_dir) : spec_(spec), openess(openess), x_dir(x_dir), y_dir(y_dir) {
  this->window_pixel_type.resize(spec.height * spec.width);
  this->width = spec.width;
  this->height = spec.height;
  this->bottom_ellypse_b = spec.bottom_ellypse_b;
  this->top_ellypse_b = spec.top_ellypse_b;
  this->ellypse_a = spec.ellypse_a;
  this->eye_radius = spec.eye_radius;
  this->pupil_radius = spec.pupil_radius;
  this->highlight_size = spec.highlight_size;
} 

void EyeGenerator::DrawBackground() {
  for (size_t i = 0; i < window_pixel_type.size(); i++) {
    window_pixel_type[i].pixel_type = PixelType::Background;
    window_pixel_type[i].intensity = 0.8;
  }
}

void EyeGenerator::DrawIris() {
  int x_center = static_cast<int>(x_dir * static_cast<double>(ellypse_a)) / 2 + width / 2;
  int y_center = static_cast<int>(y_dir * static_cast<double>(top_ellypse_b)) / 2 + height / 2;
  for (int x = -2 * eye_radius; x <= 2 * eye_radius; x++) {
    for (int y = -eye_radius; y <= eye_radius; y++) {
      if (x * x + 4 * y * y <= 4 * eye_radius * eye_radius 
              && window_pixel_type[x + x_center + (y + y_center) * width].pixel_type == PixelType::Sclera) {
        double distance = std::sqrt(
          static_cast<double>(x * x) / 4.0 + y * y
        );
        double intensity = 1.0 - distance / eye_radius;
        window_pixel_type[x + x_center + (y + y_center) * width].intensity = intensity;
        window_pixel_type[x + x_center + (y + y_center) * width].pixel_type = PixelType::Iris;
      }
    }
  }
  for (int x = -2 * eye_radius; x <= 2 * eye_radius; x++) {
    for (int y = -eye_radius; y <= eye_radius; y++) {
      if (x * x + 4 * y * y == 4 * eye_radius * eye_radius 
              && window_pixel_type[x + x_center + (y + y_center) * width].pixel_type == PixelType::Iris) {
        window_pixel_type[x + x_center + (y + y_center) * width].intensity = 0;
      }
    }
  }
}

void EyeGenerator::DrawHighlight() {
  int x_center = static_cast<int>(x_dir * static_cast<double>(ellypse_a)) / 2 + width / 2;
  int y_center = static_cast<int>(y_dir * static_cast<double>(top_ellypse_b)) / 2 + height / 2;
  int x = 0;
  while (x * x * 5 <= pupil_radius * pupil_radius * 4) {
    x++;
  }
  for (int i = 0; i < highlight_size; i++) {
    for (int j = 0; j < highlight_size;j++) {
      if (window_pixel_type[-x - i + x_center + (-x + j + y_center) * width].pixel_type == PixelType::Pupil)
      window_pixel_type[-x - i + x_center + (-x + j + y_center) * width].pixel_type = PixelType::Highlight;
      window_pixel_type[-x - i + x_center + (-x + j + y_center) * width].intensity = 0.9;
    }
  }
}

void EyeGenerator::DrawPupil() {
  int x_center = static_cast<int>(x_dir * static_cast<double>(ellypse_a) + x_dir * static_cast<double>(pupil_radius)) / 2 + width / 2;
  int y_center = static_cast<int>(y_dir * static_cast<double>(top_ellypse_b) + y_dir * static_cast<double>(pupil_radius)) / 2 + height / 2;
  for (int x = -2 * pupil_radius; x <= 2 * pupil_radius; x++) {
    for (int y = -pupil_radius; y <= pupil_radius; y++) {
      if (x * x + 4 * y * y <= 4 * pupil_radius * pupil_radius 
              && window_pixel_type[x + x_center + (y + y_center) * width].pixel_type == PixelType::Iris) {
        window_pixel_type[x + x_center + (y + y_center) * width].pixel_type = PixelType::Pupil;
      }
    }
  }
}

void EyeGenerator::DrawSclera() {
  int x_offset = static_cast<int>(x_dir * static_cast<double>(ellypse_a)) / 2;
  int y_offset = static_cast<int>(y_dir * static_cast<double>(top_ellypse_b)) / 2;
  for (int x = -ellypse_a; x < ellypse_a; x++) {
    for (int y = -top_ellypse_b; y <= 0; y++) {
      if (x * x * (top_ellypse_b * top_ellypse_b) + y * y * (ellypse_a * ellypse_a) <= top_ellypse_b * top_ellypse_b * ellypse_a * ellypse_a) {
        window_pixel_type[(width / 2 + x) + (height / 2 + y) * width].pixel_type = PixelType::Sclera;
        int dx = (x - x_offset);
        int dy = (y - y_offset);
        double rho = std::sqrt(static_cast<double>(dx * dx) / (ellypse_a * ellypse_a) + static_cast<double>(dy * dy) / (top_ellypse_b * top_ellypse_b));
        double base = std::clamp(1.0 - rho, 0.0, 1.0);
        double intensity = std::pow(base, 0.8);
        window_pixel_type[(width / 2 + x) + (height / 2 + y) * width].intensity = intensity;
      }
    }
  }
  for (int x = -ellypse_a; x < ellypse_a; x++) {
    for (int y = 0; y <= bottom_ellypse_b; y++) {
      if (x * x * (bottom_ellypse_b * bottom_ellypse_b) + y * y * (ellypse_a * ellypse_a) < bottom_ellypse_b * bottom_ellypse_b * ellypse_a * ellypse_a) {
        window_pixel_type[(width / 2 + x) + (height / 2 + y) * width].pixel_type = PixelType::Sclera;
        int dx = (x - x_offset);
        int dy = (y - y_offset);
        double rho = std::sqrt(static_cast<double>(dx * dx) / (ellypse_a * ellypse_a) + static_cast<double>(dy * dy) / (top_ellypse_b * top_ellypse_b));
        double base = std::clamp(1.0 - rho, 0.0, 1.0);
        double intensity = std::pow(base, 0.8);
        window_pixel_type[(width / 2 + x) + (height / 2 + y) * width].intensity = intensity;
      }
    }
  }
}

void EyeGenerator::DrawEyelid() {
  int x_offset = static_cast<int>(x_dir * static_cast<double>(ellypse_a)) / 2;
  int y_offset = static_cast<int>(y_dir * static_cast<double>(top_ellypse_b)) / 2;
  for (int x = -ellypse_a; x < ellypse_a; x++) {
    for (int y = -top_ellypse_b; y <= 0; y++) {
      if (x * x * (top_ellypse_b * top_ellypse_b) + y * y * (ellypse_a * ellypse_a) <= top_ellypse_b * top_ellypse_b * ellypse_a * ellypse_a
          && x * x * static_cast<int>(static_cast<double>(top_ellypse_b * top_ellypse_b) * openess * openess) + y * y * (ellypse_a * ellypse_a) >= 
          static_cast<int>(static_cast<double>(top_ellypse_b * top_ellypse_b * ellypse_a * ellypse_a) * openess  * openess)) {
        window_pixel_type[(width / 2 + x) + (height / 2 + y) * width].pixel_type = PixelType::Eyelid;
        int dx = (x - x_offset);
        int dy = (y - y_offset);
        double rho = std::sqrt(static_cast<double>(dx * dx) / (ellypse_a * ellypse_a) + static_cast<double>(dy * dy) / (top_ellypse_b * top_ellypse_b));
        double base = std::clamp(1.0 - rho, 0.0, 1.0);
        double intensity = std::pow(base, 0.5);
        window_pixel_type[(width / 2 + x) + (height / 2 + y) * width].intensity = intensity;
      }
    }
  }
  for (int x = -ellypse_a; x < ellypse_a; x++) {
    for (int y = 0; y <= bottom_ellypse_b; y++) {
      if (x * x * (bottom_ellypse_b * bottom_ellypse_b) + y * y * (ellypse_a * ellypse_a) <= bottom_ellypse_b * bottom_ellypse_b * ellypse_a * ellypse_a
          && x * x * static_cast<int>(static_cast<double>(bottom_ellypse_b * bottom_ellypse_b) * openess * openess) + y * y * (ellypse_a * ellypse_a) >= 
          static_cast<int>(static_cast<double>(bottom_ellypse_b * bottom_ellypse_b * ellypse_a * ellypse_a) * openess * openess)) {
        window_pixel_type[(width / 2 + x) + (height / 2 + y) * width].pixel_type = PixelType::Eyelid;
        int dx = (x - x_offset);
        int dy = (y - y_offset);
        double rho = std::sqrt(static_cast<double>(dx * dx) / (ellypse_a * ellypse_a) + static_cast<double>(dy * dy) / (top_ellypse_b * top_ellypse_b));
        double base = std::clamp(1.0 - rho, 0.0, 1.0);
        double intensity = std::pow(base, 0.5);
        window_pixel_type[(width / 2 + x) + (height / 2 + y) * width].intensity = intensity;
      }
    }
  }
}