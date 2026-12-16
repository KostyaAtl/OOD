#ifndef LAB3_RECTANGLE_H
#define LAB3_RECTANGLE_H

#include <string>

#include <SFML/Graphics.hpp>

#include "ShapeAdapter.h"

class Rectangle : public ShapeAdapter
{
public:
  Rectangle(float firstX, float firstY, float secondX, float secondY);

  double getPerimeter() const override;
  double getArea() const override;
  std::string getName() const override;
  void accept(IShapeVisitor& visitor) const override;

  float getWidth() const;
  float getHeight() const;
  sf::Vector2f getLeftTop() const;

private:
  sf::Vector2f leftTop_;
  float width_;
  float height_;
};

#endif
