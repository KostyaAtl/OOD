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
const std::size_t MINIMUM_GROUP_SIZE = 2;
const std::size_t SINGLE_SELECTION_COUNT = 1;
const float ZERO_COORD = 0.0f;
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

ShapeController::ShapeController()
  : isDragging_(false)
  , hasDragged_(false)
  , lastMousePosition_(ZERO_COORD, ZERO_COORD)
  , pendingSingleSelectShape_(nullptr)
{
}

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
      canvas_.add(shape);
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
  const auto& shapes = canvas_.getChildren();
  std::for_each(
    shapes.begin(),
    shapes.end(),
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

void ShapeController::addShape(const std::shared_ptr<IShape>& shape)
{
  canvas_.add(shape);
}

const ShapeComposite& ShapeController::getCanvas() const
{
  return canvas_;
}

const std::vector<std::shared_ptr<IShape>>& ShapeController::getShapes() const
{
  return canvas_.getChildren();
}

const std::vector<std::shared_ptr<IShape>>&
ShapeController::getSelectedShapes() const
{
  return selectedShapes_;
}

bool ShapeController::isShapeSelected(
  const std::shared_ptr<IShape>& shape) const
{
  return std::find(
    selectedShapes_.begin(),
    selectedShapes_.end(),
    shape) != selectedShapes_.end();
}

void ShapeController::renderAll(sf::RenderWindow& window) const
{
  canvas_.draw(window);
  for (const auto& selectedShape : selectedShapes_)
  {
    if (selectedShape != nullptr)
    {
      selectionFrame_.draw(window, selectedShape->getBounds());
    }
  }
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

void ShapeController::handleMousePress(
  const sf::Vector2f& position,
  bool isShiftPressed)
{
  std::shared_ptr<IShape> hitShape = canvas_.findChildAt(position);
  isDragging_ = false;
  hasDragged_ = false;
  pendingSingleSelectShape_ = nullptr;

  if (isShiftPressed)
  {
    if (hitShape != nullptr)
    {
      if (isShapeSelected(hitShape))
      {
        auto newEnd = std::remove(
          selectedShapes_.begin(),
          selectedShapes_.end(),
          hitShape);
        selectedShapes_.erase(newEnd, selectedShapes_.end());
      }
      else
      {
        selectedShapes_.push_back(hitShape);
      }
    }
    return;
  }

  if (hitShape == nullptr)
  {
    selectedShapes_.clear();
    return;
  }

  if (isShapeSelected(hitShape))
  {
    if (selectedShapes_.size() > SINGLE_SELECTION_COUNT)
    {
      pendingSingleSelectShape_ = hitShape;
    }
  }
  else
  {
    selectedShapes_.clear();
    selectedShapes_.push_back(hitShape);
  }

  isDragging_ = true;
  lastMousePosition_ = position;
}

void ShapeController::handleMouseMove(const sf::Vector2f& position)
{
  bool canMove = isDragging_ && !selectedShapes_.empty();
  if (!canMove)
  {
    return;
  }

  sf::Vector2f offset = position - lastMousePosition_;
  bool hasOffset = (offset.x != ZERO_COORD) || (offset.y != ZERO_COORD);
  if (hasOffset)
  {
    for (const auto& shape : selectedShapes_)
    {
      if (shape != nullptr)
      {
        shape->move(offset);
      }
    }
    lastMousePosition_ = position;
    hasDragged_ = true;
  }
}

void ShapeController::handleMouseRelease(const sf::Vector2f&)
{
  bool shouldCollapse = isDragging_ && !hasDragged_ &&
                        (pendingSingleSelectShape_ != nullptr);
  if (shouldCollapse)
  {
    selectedShapes_.clear();
    selectedShapes_.push_back(pendingSingleSelectShape_);
  }

  isDragging_ = false;
  hasDragged_ = false;
  pendingSingleSelectShape_ = nullptr;
}

bool ShapeController::groupSelected()
{
  if (selectedShapes_.size() < MINIMUM_GROUP_SIZE)
  {
    return false;
  }

  auto group = std::make_shared<ShapeComposite>();
  std::vector<std::shared_ptr<IShape>> orderedChildren = canvas_.getChildren();
  for (const auto& child : orderedChildren)
  {
    if (isShapeSelected(child))
    {
      group->add(child);
    }
  }

  for (const auto& groupedChild : group->getChildren())
  {
    canvas_.remove(groupedChild);
  }

  canvas_.add(group);
  selectedShapes_.clear();
  selectedShapes_.push_back(group);
  return true;
}

bool ShapeController::ungroupSelected()
{
  bool hasCompositeSelection = std::any_of(
    selectedShapes_.begin(),
    selectedShapes_.end(),
    [](const std::shared_ptr<IShape>& shape)
    {
      return shape != nullptr && shape->isComposite();
    });

  if (!hasCompositeSelection)
  {
    return false;
  }

  std::vector<std::shared_ptr<IShape>> updatedCanvasChildren;
  std::vector<std::shared_ptr<IShape>> updatedSelectedShapes;

  for (const auto& child : canvas_.getChildren())
  {
    bool isSelectedComposite = (child != nullptr) &&
                               isShapeSelected(child) &&
                               child->isComposite();
    if (isSelectedComposite)
    {
      auto composite = std::dynamic_pointer_cast<ShapeComposite>(child);
      if (composite != nullptr)
      {
        for (const auto& nestedChild : composite->getChildren())
        {
          if (nestedChild != nullptr)
          {
            updatedCanvasChildren.push_back(nestedChild);
            updatedSelectedShapes.push_back(nestedChild);
          }
        }
      }
    }
    else
    {
      updatedCanvasChildren.push_back(child);
      if (isShapeSelected(child))
      {
        updatedSelectedShapes.push_back(child);
      }
    }
  }

  canvas_.clear();
  for (const auto& child : updatedCanvasChildren)
  {
    canvas_.add(child);
  }

  selectedShapes_ = std::move(updatedSelectedShapes);
  return true;
}

void ShapeController::selectAll()
{
  selectedShapes_ = canvas_.getChildren();
}

void ShapeController::clearSelection()
{
  selectedShapes_.clear();
  isDragging_ = false;
  hasDragged_ = false;
  pendingSingleSelectShape_ = nullptr;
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
