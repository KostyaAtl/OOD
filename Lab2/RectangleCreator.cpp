#include <cstddef>
#include <regex>
#include <vector>

#include "Point.h"
#include "Rectangle.h"
#include "RectangleCreator.h"

namespace
{
const std::string RECTANGLE_POINT_REGEX =
  R"((?:P[12]\s*[=:]\s*)?([-+]?\d+(?:\.\d+)?)\s*,\s*([-+]?\d+(?:\.\d+)?))";

const std::size_t RECTANGLE_REQUIRED_POINTS = 2;
const std::size_t REGEX_GROUP_X = 1;
const std::size_t REGEX_GROUP_Y = 2;

std::vector<Point> ExtractPoints(
  const std::string& arguments,
  const std::string& pattern)
{
  std::regex regexPattern(pattern);
  auto wordsBegin = std::sregex_iterator(
    arguments.begin(),
    arguments.end(),
    regexPattern);
  auto wordsEnd = std::sregex_iterator();

  std::vector<Point> points;
  for (auto iterator = wordsBegin; iterator != wordsEnd; ++iterator)
  {
    float coordinateX = std::stof((*iterator)[REGEX_GROUP_X].str());
    float coordinateY = std::stof((*iterator)[REGEX_GROUP_Y].str());
    points.push_back(Point{coordinateX, coordinateY});
  }
  return points;
}
}

RectangleCreator::RectangleCreator() = default;

RectangleCreator::~RectangleCreator() = default;

RectangleCreator& RectangleCreator::GetInstance()
{
  static RectangleCreator instance;
  return instance;
}

std::shared_ptr<IShape> RectangleCreator::CreateShape(
  const std::string& arguments) const
{
  auto points = ExtractPoints(arguments, RECTANGLE_POINT_REGEX);
  if (points.size() >= RECTANGLE_REQUIRED_POINTS)
  {
    return std::make_shared<Rectangle>(
      points[0].x,
      points[0].y,
      points[1].x,
      points[1].y);
  }
  return nullptr;
}
