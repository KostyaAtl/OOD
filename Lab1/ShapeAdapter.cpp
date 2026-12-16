#include <utility>

#include "ShapeAdapter.h"

ShapeAdapter::ShapeAdapter(std::unique_ptr<sf::Shape> shape)
  : shape_(std::move(shape))
{
}

ShapeAdapter::~ShapeAdapter() = default;

void ShapeAdapter::draw(sf::RenderWindow& window) const
{
  if (shape_ != nullptr)
  {
    window.draw(*shape_);
  }
}

sf::Shape& ShapeAdapter::getAdaptedShape()
{
  return *shape_;
}

const sf::Shape& ShapeAdapter::getAdaptedShape() const
{
  return *shape_;
}
