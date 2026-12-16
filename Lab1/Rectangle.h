#ifndef LAB1_RECTANGLE_H
#define LAB1_RECTANGLE_H

#include <string>

#include <SFML/Graphics.hpp>

#include "ShapeDecorator.h"

class Rectangle : public ShapeDecorator
{
public:
  Rectangle(float firstX, float firstY, float secondX, float secondY);

  double getPerimeter() const override;
  double getArea() const override;
  std::string getName() const override;
  std::string toString() const override;

  float getWidth() const;
  float getHeight() const;
  sf::Vector2f getLeftTop() const;

private:
  sf::Vector2f leftTop_;
  float width_;
  float height_;
};

#endif
