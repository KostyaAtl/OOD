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

  double getPerimeter() const override;
  double getArea() const override;
  std::string getName() const override;
  void accept(IShapeVisitor& visitor) const override;

  sf::Vector2f getVertex1() const;
  sf::Vector2f getVertex2() const;
  sf::Vector2f getVertex3() const;

private:
  sf::Vector2f vertex1_;
  sf::Vector2f vertex2_;
  sf::Vector2f vertex3_;
};

#endif
