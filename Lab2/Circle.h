#ifndef LAB2_CIRCLE_H
#define LAB2_CIRCLE_H

#include <string>

#include <SFML/Graphics.hpp>

#include "ShapeAdapter.h"

class Circle : public ShapeAdapter
{
public:
  Circle(float centerX, float centerY, float radius);

  double GetPerimeter() const override;
  double GetArea() const override;
  std::string GetName() const override;
  std::string ToString() const override;

  float GetRadius() const;
  sf::Vector2f GetCenter() const;

private:
  float radius_;
  sf::Vector2f center_;
};

#endif
