#ifndef LAB1_ISHAPE_H
#define LAB1_ISHAPE_H

#include <string>

namespace sf
{
class RenderWindow;
}

class IShape
{
public:
  virtual ~IShape() = default;

  virtual double GetPerimeter() const = 0;
  virtual double GetArea() const = 0;
  virtual std::string GetName() const = 0;
  virtual std::string ToString() const = 0;
  virtual void Draw(sf::RenderWindow& window) const = 0;
};

#endif
