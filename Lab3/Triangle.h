#ifndef LAB3_TRIANGLE_H
#define LAB3_TRIANGLE_H

#include <string>

#include <SFML/Graphics.hpp>

#include "ShapeAdapter.h"

class Triangle : public ShapeAdapter
{
public:
  Triangle(
    const sf::Vector2f& vertex1,
    const sf::Vector2f& vertex2,
    const sf::Vector2f& vertex3);

  double GetPerimeter() const override;
  double GetArea() const override;
  std::string GetName() const override;
  void Accept(IShapeVisitor& visitor) const override;

  sf::Vector2f GetVertex1() const;
  sf::Vector2f GetVertex2() const;
  sf::Vector2f GetVertex3() const;

private:
  sf::Vector2f vertex1_;
  sf::Vector2f vertex2_;
  sf::Vector2f vertex3_;
};

#endif
