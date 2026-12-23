#ifndef LAB3_ISHAPE_H
#define LAB3_ISHAPE_H

#include <string>

namespace sf
{
class RenderWindow;
}

class IShapeVisitor;

class IShape
{
public:
  virtual ~IShape() = default;

  virtual double GetPerimeter() const = 0;
  virtual double GetArea() const = 0;
  virtual std::string GetName() const = 0;
  virtual void Draw(sf::RenderWindow& window) const = 0;
  virtual void Accept(IShapeVisitor& visitor) const = 0;
};

#endif
