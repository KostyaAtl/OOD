#include <algorithm>
#include <cmath>
#include <memory>
#include <sstream>

#include <SFML/Graphics.hpp>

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
  : ShapeAdapter(std::make_unique<sf::RectangleShape>())
  , leftTop_{std::min(firstX, secondX), std::min(firstY, secondY)}
  , width_(std::abs(secondX - firstX))
  , height_(std::abs(secondY - firstY))
{
  auto& shape = static_cast<sf::RectangleShape&>(GetAdaptedShape());
  shape.setSize(sf::Vector2f(width_, height_));
  shape.setPosition(sf::Vector2f(leftTop_.x, leftTop_.y));
  shape.setFillColor(DEFAULT_FILL_COLOR);
  shape.setOutlineColor(DEFAULT_OUTLINE_COLOR);
  shape.setOutlineThickness(DEFAULT_OUTLINE_THICKNESS);
}

double Rectangle::GetPerimeter() const
{
  double widthValue = static_cast<double>(width_);
  double heightValue = static_cast<double>(height_);
  return PERIMETER_MULTIPLIER * (widthValue + heightValue);
}

double Rectangle::GetArea() const
{
  return static_cast<double>(width_) * static_cast<double>(height_);
}

std::string Rectangle::GetName() const
{
  return SHAPE_NAME;
}

std::string Rectangle::ToString() const
{
  std::ostringstream outputStream;
  outputStream << GetName() << LABEL_PERIMETER
               << static_cast<long long>(std::round(GetPerimeter()))
               << LABEL_AREA
               << static_cast<long long>(std::round(GetArea()));
  return outputStream.str();
}

float Rectangle::GetWidth() const
{
  return width_;
}

float Rectangle::GetHeight() const
{
  return height_;
}

Point Rectangle::GetLeftTop() const
{
  return leftTop_;
}
