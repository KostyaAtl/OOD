#ifndef LAB2_SHAPEADAPTER_H
#define LAB2_SHAPEADAPTER_H

#include <memory>

#include "IShape.h"

class ShapeAdapter : public IShape
{
public:
  explicit ShapeAdapter(std::unique_ptr<sf::Shape> shape);
  virtual ~ShapeAdapter();

  void draw(sf::RenderWindow& window) const override;

protected:
  sf::Shape& getAdaptedShape();
  const sf::Shape& getAdaptedShape() const;

private:
  std::unique_ptr<sf::Shape> shape_;
};

#endif
