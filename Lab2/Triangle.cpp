#include <algorithm>
#include <cmath>
#include <memory>
#include <sstream>

#include "Triangle.h"

namespace
{
const std::size_t TRIANGLE_VERTEX_COUNT = 3;
const std::size_t VERTEX_INDEX_0 = 0;
const std::size_t VERTEX_INDEX_1 = 1;
const std::size_t VERTEX_INDEX_2 = 2;
const double AREA_HALF_MULTIPLIER = 0.5;
const double GEOMETRY_EPSILON = 1e-6;
const std::string SHAPE_NAME = "TRIANGLE";
const std::string LABEL_PERIMETER = ": P=";
const std::string LABEL_AREA = "; S=";
const sf::Color DEFAULT_OUTLINE_COLOR = sf::Color::White;
const sf::Color DEFAULT_FILL_COLOR = sf::Color(255, 127, 80, 180);
const float DEFAULT_OUTLINE_THICKNESS = 2.0f;

double getDistance(const sf::Vector2f& first, const sf::Vector2f& second)
{
  double deltaX = static_cast<double>(first.x) - static_cast<double>(second.x);
  double deltaY = static_cast<double>(first.y) - static_cast<double>(second.y);
  return std::sqrt(deltaX * deltaX + deltaY * deltaY);
}

double computeCrossProduct(
  const sf::Vector2f& point,
  const sf::Vector2f& first,
  const sf::Vector2f& second)
{
  double px = static_cast<double>(point.x);
  double py = static_cast<double>(point.y);
  double ax = static_cast<double>(first.x);
  double ay = static_cast<double>(first.y);
  double bx = static_cast<double>(second.x);
  double by = static_cast<double>(second.y);
  return (px - bx) * (ay - by) - (ax - bx) * (py - by);
}

bool isPointOnSegment(
  const sf::Vector2f& point,
  const sf::Vector2f& first,
  const sf::Vector2f& second)
{
  double ax = static_cast<double>(first.x);
  double ay = static_cast<double>(first.y);
  double bx = static_cast<double>(second.x);
  double by = static_cast<double>(second.y);
  double px = static_cast<double>(point.x);
  double py = static_cast<double>(point.y);

  double segmentDeltaX = bx - ax;
  double segmentDeltaY = by - ay;
  double segmentLengthSquared =
    segmentDeltaX * segmentDeltaX + segmentDeltaY * segmentDeltaY;
  double segmentLength = std::sqrt(segmentLengthSquared);

  if (segmentLength <= GEOMETRY_EPSILON)
  {
    return getDistance(point, first) <= GEOMETRY_EPSILON;
  }

  double cross = (px - ax) * segmentDeltaY - (py - ay) * segmentDeltaX;
  double perpendicularDistance = std::abs(cross) / segmentLength;
  if (perpendicularDistance > GEOMETRY_EPSILON)
  {
    return false;
  }

  double dotProduct = (px - ax) * segmentDeltaX + (py - ay) * segmentDeltaY;
  double tolerance = GEOMETRY_EPSILON * segmentLength;
  bool isAfterStart = dotProduct >= -tolerance;
  bool isBeforeEnd = dotProduct <= segmentLengthSquared + tolerance;
  return isAfterStart && isBeforeEnd;
}
}

Triangle::Triangle(
  const sf::Vector2f& vertex1,
  const sf::Vector2f& vertex2,
  const sf::Vector2f& vertex3)
  : ShapeDecorator(std::make_unique<sf::ConvexShape>(TRIANGLE_VERTEX_COUNT))
  , vertex1_(vertex1)
  , vertex2_(vertex2)
  , vertex3_(vertex3)
{
  auto& shape = static_cast<sf::ConvexShape&>(getDecoratedShape());
  shape.setPoint(VERTEX_INDEX_0, vertex1_);
  shape.setPoint(VERTEX_INDEX_1, vertex2_);
  shape.setPoint(VERTEX_INDEX_2, vertex3_);
  shape.setFillColor(DEFAULT_FILL_COLOR);
  shape.setOutlineColor(DEFAULT_OUTLINE_COLOR);
  shape.setOutlineThickness(DEFAULT_OUTLINE_THICKNESS);
}

double Triangle::getPerimeter() const
{
  double sideA = getDistance(vertex1_, vertex2_);
  double sideB = getDistance(vertex2_, vertex3_);
  double sideC = getDistance(vertex3_, vertex1_);
  return sideA + sideB + sideC;
}

double Triangle::getArea() const
{
  double firstTerm = static_cast<double>(vertex1_.x) *
    (static_cast<double>(vertex2_.y) - static_cast<double>(vertex3_.y));
  double secondTerm = static_cast<double>(vertex2_.x) *
    (static_cast<double>(vertex3_.y) - static_cast<double>(vertex1_.y));
  double thirdTerm = static_cast<double>(vertex3_.x) *
    (static_cast<double>(vertex1_.y) - static_cast<double>(vertex2_.y));
  return AREA_HALF_MULTIPLIER * std::abs(firstTerm + secondTerm + thirdTerm);
}

std::string Triangle::getName() const
{
  return SHAPE_NAME;
}

std::string Triangle::toString() const
{
  std::ostringstream outputStream;
  outputStream << getName() << LABEL_PERIMETER
               << static_cast<long long>(std::round(getPerimeter()))
               << LABEL_AREA
               << static_cast<long long>(std::round(getArea()));
  return outputStream.str();
}

sf::FloatRect Triangle::getBounds() const
{
  float minX = std::min({vertex1_.x, vertex2_.x, vertex3_.x});
  float maxX = std::max({vertex1_.x, vertex2_.x, vertex3_.x});
  float minY = std::min({vertex1_.y, vertex2_.y, vertex3_.y});
  float maxY = std::max({vertex1_.y, vertex2_.y, vertex3_.y});
  return sf::FloatRect(minX, minY, maxX - minX, maxY - minY);
}

bool Triangle::isPointInside(const sf::Vector2f& point) const
{
  if (getArea() <= GEOMETRY_EPSILON)
  {
    bool isOnEdge1 = isPointOnSegment(point, vertex1_, vertex2_);
    bool isOnEdge2 = isPointOnSegment(point, vertex2_, vertex3_);
    bool isOnEdge3 = isPointOnSegment(point, vertex3_, vertex1_);
    return isOnEdge1 || isOnEdge2 || isOnEdge3;
  }

  double sign1 = computeCrossProduct(point, vertex1_, vertex2_);
  double sign2 = computeCrossProduct(point, vertex2_, vertex3_);
  double sign3 = computeCrossProduct(point, vertex3_, vertex1_);

  bool hasNegative = (sign1 < -GEOMETRY_EPSILON) ||
                     (sign2 < -GEOMETRY_EPSILON) ||
                     (sign3 < -GEOMETRY_EPSILON);
  bool hasPositive = (sign1 > GEOMETRY_EPSILON) ||
                     (sign2 > GEOMETRY_EPSILON) ||
                     (sign3 > GEOMETRY_EPSILON);
  return !(hasNegative && hasPositive);
}

void Triangle::move(const sf::Vector2f& offset)
{
  vertex1_ += offset;
  vertex2_ += offset;
  vertex3_ += offset;

  auto& shape = static_cast<sf::ConvexShape&>(getDecoratedShape());
  shape.setPoint(VERTEX_INDEX_0, vertex1_);
  shape.setPoint(VERTEX_INDEX_1, vertex2_);
  shape.setPoint(VERTEX_INDEX_2, vertex3_);
}

sf::Vector2f Triangle::getVertex1() const
{
  return vertex1_;
}

sf::Vector2f Triangle::getVertex2() const
{
  return vertex2_;
}

sf::Vector2f Triangle::getVertex3() const
{
  return vertex3_;
}
