#ifndef LAB3_ISHAPE_H
#define LAB3_ISHAPE_H

#include <string>

#include <SFML/Graphics.hpp>

class IShapeVisitor;

class IShape
{
public:
  virtual ~IShape() = default;

  virtual double getPerimeter() const = 0;
  virtual double getArea() const = 0;
  virtual std::string getName() const = 0;
  virtual void draw(sf::RenderWindow& window) const = 0;
  virtual void accept(IShapeVisitor& visitor) const = 0;
};

#endif
