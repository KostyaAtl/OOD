#include <cstddef>
#include <regex>

#include "Circle.h"
#include "CircleCreator.h"

namespace
{
const std::string CIRCLE_CENTER_REGEX =
  R"(C\s*[=:]\s*([-+]?\d+(?:\.\d+)?)\s*,\s*([-+]?\d+(?:\.\d+)?))";
const std::string CIRCLE_RADIUS_REGEX =
  R"(R\s*[=:]\s*([-+]?\d+(?:\.\d+)?))";

const std::size_t REGEX_GROUP_X = 1;
const std::size_t REGEX_GROUP_Y = 2;
const std::size_t REGEX_GROUP_RADIUS = 1;
const float ZERO_RADIUS = 0.0f;
}

CircleCreator::CircleCreator() = default;

CircleCreator::~CircleCreator() = default;

CircleCreator& CircleCreator::GetInstance()
{
  static CircleCreator instance;
  return instance;
}

std::shared_ptr<IShape> CircleCreator::CreateShape(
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
