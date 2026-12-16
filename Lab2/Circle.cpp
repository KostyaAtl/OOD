#include <cmath>
#include <memory>
#include <sstream>
#include <stdexcept>

#include "Circle.h"

namespace
{
const double PI = 3.14159265358979323846;
const double PERIMETER_MULTIPLIER = 2.0;
const float DIAMETER_MULTIPLIER = 2.0f;
const std::size_t CIRCLE_POINT_COUNT = 60;
const std::string SHAPE_NAME = "CIRCLE";
const std::string LABEL_PERIMETER = ": P=";
const std::string LABEL_AREA = "; S=";
const sf::Color DEFAULT_OUTLINE_COLOR = sf::Color::White;
const sf::Color DEFAULT_FILL_COLOR = sf::Color(100, 149, 237, 180);
const float DEFAULT_OUTLINE_THICKNESS = 2.0f;
const float ZERO_RADIUS = 0.0f;
const double HIT_EPSILON = 1e-6;
}

Circle::Circle(float centerX, float centerY, float radius)
  : ShapeDecorator(std::make_unique<sf::CircleShape>())
  , radius_(radius)
  , center_(centerX, centerY)
{
  if (radius < ZERO_RADIUS)
  {
    throw std::invalid_argument("Circle radius cannot be negative");
  }

  auto& shape = static_cast<sf::CircleShape&>(getDecoratedShape());
  shape.setPointCount(CIRCLE_POINT_COUNT);
  shape.setRadius(radius_);
  shape.setPosition(centerX - radius_, centerY - radius_);
  shape.setFillColor(DEFAULT_FILL_COLOR);
  shape.setOutlineColor(DEFAULT_OUTLINE_COLOR);
  shape.setOutlineThickness(DEFAULT_OUTLINE_THICKNESS);
}

double Circle::getPerimeter() const
{
  return PERIMETER_MULTIPLIER * PI * static_cast<double>(radius_);
}

double Circle::getArea() const
{
  double radiusValue = static_cast<double>(radius_);
  return PI * radiusValue * radiusValue;
}

std::string Circle::getName() const
{
  return SHAPE_NAME;
}

std::string Circle::toString() const
{
  std::ostringstream outputStream;
  outputStream << getName() << LABEL_PERIMETER
               << static_cast<long long>(std::round(getPerimeter()))
               << LABEL_AREA
               << static_cast<long long>(std::round(getArea()));
  return outputStream.str();
}

sf::FloatRect Circle::getBounds() const
{
  float diameter = DIAMETER_MULTIPLIER * radius_;
  return sf::FloatRect(
    center_.x - radius_,
    center_.y - radius_,
    diameter,
    diameter);
}

bool Circle::isPointInside(const sf::Vector2f& point) const
{
  double deltaX = static_cast<double>(point.x) - static_cast<double>(center_.x);
  double deltaY = static_cast<double>(point.y) - static_cast<double>(center_.y);
  double radiusValue = static_cast<double>(radius_);
  double distanceSquared = deltaX * deltaX + deltaY * deltaY;
  double radiusSquared = radiusValue * radiusValue;
  return distanceSquared <= radiusSquared + HIT_EPSILON;
}

void Circle::move(const sf::Vector2f& offset)
{
  center_ += offset;
  auto& shape = static_cast<sf::CircleShape&>(getDecoratedShape());
  shape.setPosition(center_.x - radius_, center_.y - radius_);
}

float Circle::getRadius() const
{
  return radius_;
}

sf::Vector2f Circle::getCenter() const
{
  return center_;
}
