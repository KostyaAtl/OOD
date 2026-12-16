#ifndef LAB2_ISHAPE_H
#define LAB2_ISHAPE_H

#include <string>

#include <SFML/Graphics.hpp>

class IShape
{
public:
  virtual ~IShape() = default;

  virtual double getPerimeter() const = 0;
  virtual double getArea() const = 0;
  virtual std::string getName() const = 0;
  virtual std::string toString() const = 0;
  virtual void draw(sf::RenderWindow& window) const = 0;

  virtual sf::FloatRect getBounds() const = 0;
  virtual bool isPointInside(const sf::Vector2f& point) const = 0;
  virtual void move(const sf::Vector2f& offset) = 0;
  virtual bool isComposite() const = 0;
};

#endif
