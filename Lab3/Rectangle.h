#ifndef LAB3_RECTANGLE_H
#define LAB3_RECTANGLE_H

#include <string>

#include "Point.h"
#include "ShapeAdapter.h"

class Rectangle : public ShapeAdapter
{
public:
  Rectangle(float firstX, float firstY, float secondX, float secondY);

  double GetPerimeter() const override;
  double GetArea() const override;
  std::string GetName() const override;
  void Accept(IShapeVisitor& visitor) const override;

  float GetWidth() const;
  float GetHeight() const;
  Point GetLeftTop() const;

private:
  Point leftTop_;
  float width_;
  float height_;
};

#endif
