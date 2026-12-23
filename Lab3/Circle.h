#ifndef LAB3_CIRCLE_H
#define LAB3_CIRCLE_H

#include <string>

#include "Point.h"
#include "ShapeAdapter.h"

class Circle : public ShapeAdapter
{
public:
  Circle(float centerX, float centerY, float radius);

  double GetPerimeter() const override;
  double GetArea() const override;
  std::string GetName() const override;
  void Accept(IShapeVisitor& visitor) const override;

  float GetRadius() const;
  Point GetCenter() const;

private:
  float radius_;
  Point center_;
};

#endif
