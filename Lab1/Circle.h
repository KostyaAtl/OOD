#ifndef LAB1_CIRCLE_H
#define LAB1_CIRCLE_H

#include <string>

#include <SFML/Graphics.hpp>

#include "ShapeDecorator.h"

class Circle : public ShapeDecorator
{
public:
  Circle(float centerX, float centerY, float radius);

  double getPerimeter() const override;
  double getArea() const override;
  std::string getName() const override;
  std::string toString() const override;

  float getRadius() const;
  sf::Vector2f getCenter() const;

private:
  float radius_;
  sf::Vector2f center_;
};

#endif
