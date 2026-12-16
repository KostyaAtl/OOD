#include <algorithm>
#include <fstream>
#include <regex>

#include "Circle.h"
#include "Rectangle.h"
#include "ShapeController.h"
#include "Triangle.h"

namespace
{
const char SHAPE_DELIMITER = ':';
const std::string WHITESPACE_CHARS = " \t\r\n";
const std::string NEWLINE_STRING = "\n";

const std::string SHAPE_TYPE_TRIANGLE = "TRIANGLE";
const std::string SHAPE_TYPE_RECTANGLE = "RECTANGLE";
const std::string SHAPE_TYPE_CIRCLE = "CIRCLE";

const std::string TRIANGLE_POINT_REGEX =
  R"((?:P[123]\s*[=:]\s*)?([-+]?\d+(?:\.\d+)?)\s*,\s*([-+]?\d+(?:\.\d+)?))";
const std::string RECTANGLE_POINT_REGEX =
  R"((?:P[12]\s*[=:]\s*)?([-+]?\d+(?:\.\d+)?)\s*,\s*([-+]?\d+(?:\.\d+)?))";
const std::string CIRCLE_CENTER_REGEX =
  R"(C\s*[=:]\s*([-+]?\d+(?:\.\d+)?)\s*,\s*([-+]?\d+(?:\.\d+)?))";
const std::string CIRCLE_RADIUS_REGEX =
  R"(R\s*[=:]\s*([-+]?\d+(?:\.\d+)?))";

const std::size_t TRIANGLE_REQUIRED_POINTS = 3;
const std::size_t RECTANGLE_REQUIRED_POINTS = 2;
const std::size_t REGEX_GROUP_X = 1;
const std::size_t REGEX_GROUP_Y = 2;
const std::size_t REGEX_GROUP_RADIUS = 1;
const float ZERO_RADIUS = 0.0f;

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

ShapeController::ShapeController() = default;

ShapeController::~ShapeController() = default;

bool ShapeController::readShapes(std::istream& inputStream)
{
  std::string line;
  while (std::getline(inputStream, line))
  {
    if (line.empty())
    {
      continue;
    }

    auto shape = parseShape(line);
    if (shape != nullptr)
    {
      shapes_.push_back(shape);
    }
  }
  return true;
}

bool ShapeController::readShapesFromFile(const std::string& inputFilePath)
{
  std::ifstream inputFile(inputFilePath);
  if (!inputFile.is_open())
  {
    return false;
  }
  return readShapes(inputFile);
}

bool ShapeController::writeShapesInfo(std::ostream& outputStream) const
{
  std::for_each(
    shapes_.begin(),
    shapes_.end(),
    [&outputStream](const std::shared_ptr<IShape>& shape)
    {
      if (shape != nullptr)
      {
        outputStream << shape->toString() << NEWLINE_STRING;
      }
    });
  return true;
}

bool ShapeController::writeShapesInfoToFile(
  const std::string& outputFilePath) const
{
  std::ofstream outputFile(outputFilePath);
  if (!outputFile.is_open())
  {
    return false;
  }
  return writeShapesInfo(outputFile);
}

const std::vector<std::shared_ptr<IShape>>& ShapeController::getShapes() const
{
  return shapes_;
}

void ShapeController::renderAll(sf::RenderWindow& window) const
{
  std::for_each(
    shapes_.begin(),
    shapes_.end(),
    [&window](const std::shared_ptr<IShape>& shape)
    {
      if (shape != nullptr)
      {
        shape->draw(window);
      }
    });
}

std::shared_ptr<IShape> ShapeController::parseShape(
  const std::string& line) const
{
  auto delimiterPosition = line.find(SHAPE_DELIMITER);
  if (delimiterPosition == std::string::npos)
  {
    return nullptr;
  }

  std::string shapeType = line.substr(0, delimiterPosition);
  std::string arguments = line.substr(delimiterPosition + 1);

  auto firstNonSpace = shapeType.find_first_not_of(WHITESPACE_CHARS);
  if (firstNonSpace == std::string::npos)
  {
    return nullptr;
  }
  shapeType.erase(0, firstNonSpace);
  shapeType.erase(shapeType.find_last_not_of(WHITESPACE_CHARS) + 1);

  if (shapeType == SHAPE_TYPE_TRIANGLE)
  {
    return parseTriangle(arguments);
  }
  else if (shapeType == SHAPE_TYPE_RECTANGLE)
  {
    return parseRectangle(arguments);
  }
  else if (shapeType == SHAPE_TYPE_CIRCLE)
  {
    return parseCircle(arguments);
  }

  return nullptr;
}

std::shared_ptr<IShape> ShapeController::parseTriangle(
  const std::string& arguments) const
{
  auto points = extractPoints(arguments, TRIANGLE_POINT_REGEX);
  if (points.size() >= TRIANGLE_REQUIRED_POINTS)
  {
    return std::make_shared<Triangle>(points[0], points[1], points[2]);
  }
  return nullptr;
}

std::shared_ptr<IShape> ShapeController::parseRectangle(
  const std::string& arguments) const
{
  auto points = extractPoints(arguments, RECTANGLE_POINT_REGEX);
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

std::shared_ptr<IShape> ShapeController::parseCircle(
  const std::string& arguments) const
{
  std::regex centerRegex(CIRCLE_CENTER_REGEX);
  std::regex radiusRegex(CIRCLE_RADIUS_REGEX);

  std::smatch centerMatch;
  std::smatch radiusMatch;

  bool hasCenter = std::regex_search(arguments, centerMatch, centerRegex);
  bool hasRadius = std::regex_search(arguments, radiusMatch, radiusRegex);
  if (hasCenter && hasRadius)
  {
    float centerX = std::stof(centerMatch[REGEX_GROUP_X].str());
    float centerY = std::stof(centerMatch[REGEX_GROUP_Y].str());
    float radius = std::stof(radiusMatch[REGEX_GROUP_RADIUS].str());
    if (radius < ZERO_RADIUS)
    {
      return nullptr;
    }
    return std::make_shared<Circle>(centerX, centerY, radius);
  }

  return nullptr;
}
