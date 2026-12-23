#include <cmath>
#include <cstddef>
#include <memory>
#include <sstream>

#include <SFML/Graphics.hpp>

#include "Triangle.h"

namespace
{
const std::size_t TRIANGLE_VERTEX_COUNT = 3;
const std::size_t VERTEX_INDEX_0 = 0;
const std::size_t VERTEX_INDEX_1 = 1;
const std::size_t VERTEX_INDEX_2 = 2;
const double AREA_HALF_MULTIPLIER = 0.5;
const std::string SHAPE_NAME = "TRIANGLE";
const std::string LABEL_PERIMETER = ": P=";
const std::string LABEL_AREA = "; S=";
const sf::Color DEFAULT_OUTLINE_COLOR = sf::Color::White;
const sf::Color DEFAULT_FILL_COLOR = sf::Color(255, 127, 80, 180);
const float DEFAULT_OUTLINE_THICKNESS = 2.0f;

double GetDistance(const Point& first, const Point& second)
{
  double deltaX = static_cast<double>(first.x) - static_cast<double>(second.x);
  double deltaY = static_cast<double>(first.y) - static_cast<double>(second.y);
  return std::sqrt(deltaX * deltaX + deltaY * deltaY);
}
}

Triangle::Triangle(
  const Point& vertex1,
  const Point& vertex2,
  const Point& vertex3)
  : ShapeAdapter(std::make_unique<sf::ConvexShape>(TRIANGLE_VERTEX_COUNT))
  , vertex1_(vertex1)
  , vertex2_(vertex2)
  , vertex3_(vertex3)
{
  auto& shape = static_cast<sf::ConvexShape&>(GetAdaptedShape());
  shape.setPoint(VERTEX_INDEX_0, sf::Vector2f(vertex1_.x, vertex1_.y));
  shape.setPoint(VERTEX_INDEX_1, sf::Vector2f(vertex2_.x, vertex2_.y));
  shape.setPoint(VERTEX_INDEX_2, sf::Vector2f(vertex3_.x, vertex3_.y));
  shape.setFillColor(DEFAULT_FILL_COLOR);
  shape.setOutlineColor(DEFAULT_OUTLINE_COLOR);
  shape.setOutlineThickness(DEFAULT_OUTLINE_THICKNESS);
}

double Triangle::GetPerimeter() const
{
  double sideA = GetDistance(vertex1_, vertex2_);
  double sideB = GetDistance(vertex2_, vertex3_);
  double sideC = GetDistance(vertex3_, vertex1_);
  return sideA + sideB + sideC;
}

double Triangle::GetArea() const
{
  double firstTerm = static_cast<double>(vertex1_.x) *
    (static_cast<double>(vertex2_.y) - static_cast<double>(vertex3_.y));
  double secondTerm = static_cast<double>(vertex2_.x) *
    (static_cast<double>(vertex3_.y) - static_cast<double>(vertex1_.y));
  double thirdTerm = static_cast<double>(vertex3_.x) *
    (static_cast<double>(vertex1_.y) - static_cast<double>(vertex2_.y));
  return AREA_HALF_MULTIPLIER * std::abs(firstTerm + secondTerm + thirdTerm);
}

std::string Triangle::GetName() const
{
  return SHAPE_NAME;
}

std::string Triangle::ToString() const
{
  std::ostringstream outputStream;
  outputStream << GetName() << LABEL_PERIMETER
               << static_cast<long long>(std::round(GetPerimeter()))
               << LABEL_AREA
               << static_cast<long long>(std::round(GetArea()));
  return outputStream.str();
}

Point Triangle::GetVertex1() const
{
  return vertex1_;
}

Point Triangle::GetVertex2() const
{
  return vertex2_;
}

Point Triangle::GetVertex3() const
{
  return vertex3_;
}
