#ifndef LAB3_CIRCLE_H
#define LAB3_CIRCLE_H

#include <string>

#include <SFML/Graphics.hpp>

#include "ShapeAdapter.h"

class Circle : public ShapeAdapter
{
public:
  Circle(float centerX, float centerY, float radius);

  double getPerimeter() const override;
  double getArea() const override;
  std::string getName() const override;
  void accept(IShapeVisitor& visitor) const override;

  float getRadius() const;
  sf::Vector2f getCenter() const;

private:
  float radius_;
  sf::Vector2f center_;
};

#endif
