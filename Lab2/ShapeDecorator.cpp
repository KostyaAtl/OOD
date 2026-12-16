#include <utility>

#include "ShapeDecorator.h"

ShapeDecorator::ShapeDecorator(std::unique_ptr<sf::Shape> shape)
  : shape_(std::move(shape))
{
}

ShapeDecorator::~ShapeDecorator() = default;

void ShapeDecorator::draw(sf::RenderWindow& window) const
{
  if (shape_ != nullptr)
  {
    window.draw(*shape_);
  }
}

bool ShapeDecorator::isComposite() const
{
  return false;
}

sf::Shape& ShapeDecorator::getDecoratedShape()
{
  return *shape_;
}

const sf::Shape& ShapeDecorator::getDecoratedShape() const
{
  return *shape_;
}
