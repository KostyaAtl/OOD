#include <algorithm>
#include <cmath>
#include <memory>
#include <sstream>

#include "Rectangle.h"

namespace
{
const double PERIMETER_MULTIPLIER = 2.0;
const std::string SHAPE_NAME = "RECTANGLE";
const std::string LABEL_PERIMETER = ": P=";
const std::string LABEL_AREA = "; S=";
const sf::Color DEFAULT_OUTLINE_COLOR = sf::Color::White;
const sf::Color DEFAULT_FILL_COLOR = sf::Color(60, 179, 113, 180);
const float DEFAULT_OUTLINE_THICKNESS = 2.0f;
}

Rectangle::Rectangle(
  float firstX,
  float firstY,
  float secondX,
  float secondY)
  : ShapeDecorator(std::make_unique<sf::RectangleShape>())
  , leftTop_(std::min(firstX, secondX), std::min(firstY, secondY))
  , width_(std::abs(secondX - firstX))
  , height_(std::abs(secondY - firstY))
{
  auto& shape = static_cast<sf::RectangleShape&>(getDecoratedShape());
  shape.setSize(sf::Vector2f(width_, height_));
  shape.setPosition(leftTop_);
  shape.setFillColor(DEFAULT_FILL_COLOR);
  shape.setOutlineColor(DEFAULT_OUTLINE_COLOR);
  shape.setOutlineThickness(DEFAULT_OUTLINE_THICKNESS);
}

double Rectangle::getPerimeter() const
{
  double widthValue = static_cast<double>(width_);
  double heightValue = static_cast<double>(height_);
  return PERIMETER_MULTIPLIER * (widthValue + heightValue);
}

double Rectangle::getArea() const
{
  return static_cast<double>(width_) * static_cast<double>(height_);
}

std::string Rectangle::getName() const
{
  return SHAPE_NAME;
}

std::string Rectangle::toString() const
{
  std::ostringstream outputStream;
  outputStream << getName() << LABEL_PERIMETER
               << static_cast<long long>(std::round(getPerimeter()))
               << LABEL_AREA
               << static_cast<long long>(std::round(getArea()));
  return outputStream.str();
}

sf::FloatRect Rectangle::getBounds() const
{
  return sf::FloatRect(leftTop_.x, leftTop_.y, width_, height_);
}

bool Rectangle::isPointInside(const sf::Vector2f& point) const
{
  bool isInsideHorizontal =
    (point.x >= leftTop_.x) && (point.x <= leftTop_.x + width_);
  bool isInsideVertical =
    (point.y >= leftTop_.y) && (point.y <= leftTop_.y + height_);
  return isInsideHorizontal && isInsideVertical;
}

void Rectangle::move(const sf::Vector2f& offset)
{
  leftTop_ += offset;
  auto& shape = static_cast<sf::RectangleShape&>(getDecoratedShape());
  shape.setPosition(leftTop_);
}

float Rectangle::getWidth() const
{
  return width_;
}

float Rectangle::getHeight() const
{
  return height_;
}

sf::Vector2f Rectangle::getLeftTop() const
{
  return leftTop_;
}
