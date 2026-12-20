#ifndef LAB2_SHAPEWINDOW_H
#define LAB2_SHAPEWINDOW_H

#include <string>

class ShapeController;

class ShapeWindow
{
public:
  ShapeWindow(
    unsigned int width,
    unsigned int height,
    const std::string& title);

  void Run(const ShapeController& controller) const;

private:
  unsigned int width_;
  unsigned int height_;
  std::string title_;
};

#endif
