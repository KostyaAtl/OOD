#ifndef LAB3_SHAPEADAPTER_H
#define LAB3_SHAPEADAPTER_H

#include <memory>

#include "IShape.h"

namespace sf
{
class Shape;
}

class ShapeAdapter : public IShape
{
public:
  explicit ShapeAdapter(std::unique_ptr<sf::Shape> shape);
  virtual ~ShapeAdapter();

  void Draw(sf::RenderWindow& window) const override;

protected:
  sf::Shape& GetAdaptedShape();
  const sf::Shape& GetAdaptedShape() const;

private:
  std::unique_ptr<sf::Shape> shape_;
};

#endif
