#pragma once

enum class PixelType {
  Iris,
  Eyelid,
  Highlight,
  Pupil,
  Sclera,
  Background
};

struct GeometryFrame {
  PixelType pixel_type = PixelType::Background;
  double intensity = 0.0;
  GeometryFrame() = default;
};