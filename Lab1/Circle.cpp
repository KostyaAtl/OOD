#include <cmath>
#include <cstddef>
#include <memory>
#include <sstream>
#include <stdexcept>

#include <SFML/Graphics.hpp>

#include "Circle.h"

namespace
{
const double PI = 3.14159265358979323846;
const double PERIMETER_MULTIPLIER = 2.0;
const std::size_t CIRCLE_POINT_COUNT = 60;
const std::string SHAPE_NAME = "CIRCLE";
const std::string LABEL_PERIMETER = ": P=";
const std::string LABEL_AREA = "; S=";
const sf::Color DEFAULT_OUTLINE_COLOR = sf::Color::White;
const sf::Color DEFAULT_FILL_COLOR = sf::Color(100, 149, 237, 180);
const float DEFAULT_OUTLINE_THICKNESS = 2.0f;
const float ZERO_RADIUS = 0.0f;
}

Circle::Circle(float centerX, float centerY, float radius)
  : ShapeAdapter(std::make_unique<sf::CircleShape>())
  , radius_(radius)
  , center_{centerX, centerY}
{
  if (radius < ZERO_RADIUS)
  {
    throw std::invalid_argument("Circle radius cannot be negative");
  }

  auto& shape = static_cast<sf::CircleShape&>(GetAdaptedShape());
  shape.setPointCount(CIRCLE_POINT_COUNT);
  shape.setRadius(radius_);
  shape.setPosition(centerX - radius_, centerY - radius_);
  shape.setFillColor(DEFAULT_FILL_COLOR);
  shape.setOutlineColor(DEFAULT_OUTLINE_COLOR);
  shape.setOutlineThickness(DEFAULT_OUTLINE_THICKNESS);
}

double Circle::GetPerimeter() const
{
  return PERIMETER_MULTIPLIER * PI * static_cast<double>(radius_);
}

double Circle::GetArea() const
{
  double radiusValue = static_cast<double>(radius_);
  return PI * radiusValue * radiusValue;
}

std::string Circle::GetName() const
{
  return SHAPE_NAME;
}

std::string Circle::ToString() const
{
  std::ostringstream outputStream;
  outputStream << GetName() << LABEL_PERIMETER
               << static_cast<long long>(std::round(GetPerimeter()))
               << LABEL_AREA
               << static_cast<long long>(std::round(GetArea()));
  return outputStream.str();
}

float Circle::GetRadius() const
{
  return radius_;
}

Point Circle::GetCenter() const
{
  return center_;
}
