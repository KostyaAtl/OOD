#ifndef LAB1_TRIANGLE_H
#define LAB1_TRIANGLE_H

#include <string>

#include "Point.h"
#include "ShapeAdapter.h"

class Triangle : public ShapeAdapter
{
public:
  Triangle(
    const Point& vertex1,
    const Point& vertex2,
    const Point& vertex3);

  double GetPerimeter() const override;
  double GetArea() const override;
  std::string GetName() const override;
  std::string ToString() const override;

  Point GetVertex1() const;
  Point GetVertex2() const;
  Point GetVertex3() const;

private:
  Point vertex1_;
  Point vertex2_;
  Point vertex3_;
};

#endif
