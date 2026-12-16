#ifndef LAB2_SHAPEDECORATOR_H
#define LAB2_SHAPEDECORATOR_H

#include <memory>

#include "IShape.h"

class ShapeDecorator : public IShape
{
public:
  explicit ShapeDecorator(std::unique_ptr<sf::Shape> shape);
  virtual ~ShapeDecorator();

  void draw(sf::RenderWindow& window) const override;
  bool isComposite() const override;

protected:
  sf::Shape& getDecoratedShape();
  const sf::Shape& getDecoratedShape() const;

private:
  std::unique_ptr<sf::Shape> shape_;
};

#endif
