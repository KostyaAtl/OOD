#include <utility>

#include <SFML/Graphics.hpp>

#include "ShapeAdapter.h"

ShapeAdapter::ShapeAdapter(std::unique_ptr<sf::Shape> shape)
  : shape_(std::move(shape))
{
}

ShapeAdapter::~ShapeAdapter() = default;

void ShapeAdapter::Draw(sf::RenderWindow& window) const
{
  if (shape_ != nullptr)
  {
    window.draw(*shape_);
  }
}

sf::Shape& ShapeAdapter::GetAdaptedShape()
{
  return *shape_;
}

const sf::Shape& ShapeAdapter::GetAdaptedShape() const
{
  return *shape_;
}
