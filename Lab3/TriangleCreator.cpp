#include <cstddef>
#include <regex>
#include <vector>

#include <SFML/Graphics.hpp>

#include "Triangle.h"
#include "TriangleCreator.h"

namespace
{
const std::string TRIANGLE_POINT_REGEX =
  R"((?:P[123]\s*[=:]\s*)?([-+]?\d+(?:\.\d+)?)\s*,\s*([-+]?\d+(?:\.\d+)?))";

const std::size_t TRIANGLE_REQUIRED_POINTS = 3;
const std::size_t REGEX_GROUP_X = 1;
const std::size_t REGEX_GROUP_Y = 2;

std::vector<sf::Vector2f> extractPoints(
  const std::string& arguments,
  const std::string& pattern)
{
  std::regex regexPattern(pattern);
  auto wordsBegin = std::sregex_iterator(
    arguments.begin(),
    arguments.end(),
    regexPattern);
  auto wordsEnd = std::sregex_iterator();

  std::vector<sf::Vector2f> points;
  for (auto iterator = wordsBegin; iterator != wordsEnd; ++iterator)
  {
    float coordinateX = std::stof((*iterator)[REGEX_GROUP_X].str());
    float coordinateY = std::stof((*iterator)[REGEX_GROUP_Y].str());
    points.emplace_back(coordinateX, coordinateY);
  }
  return points;
}
}

TriangleCreator::TriangleCreator() = default;

TriangleCreator::~TriangleCreator() = default;

TriangleCreator& TriangleCreator::getInstance()
{
  static TriangleCreator instance;
  return instance;
}

std::shared_ptr<IShape> TriangleCreator::createShape(
  const std::string& arguments) const
{
  auto points = extractPoints(arguments, TRIANGLE_POINT_REGEX);
  if (points.size() >= TRIANGLE_REQUIRED_POINTS)
  {
    return std::make_shared<Triangle>(points[0], points[1], points[2]);
  }
  return nullptr;
}
