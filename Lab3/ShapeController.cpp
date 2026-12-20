#include <algorithm>
#include <fstream>

#include "CircleCreator.h"
#include "RectangleCreator.h"
#include "ShapeController.h"
#include "ShapePrintVisitor.h"
#include "TriangleCreator.h"

namespace
{
const char SHAPE_DELIMITER = ':';
const std::string WHITESPACE_CHARS = " \t\r\n";

const std::string SHAPE_TYPE_TRIANGLE = "TRIANGLE";
const std::string SHAPE_TYPE_RECTANGLE = "RECTANGLE";
const std::string SHAPE_TYPE_CIRCLE = "CIRCLE";
}

ShapeController::ShapeController()
{
  creators_[SHAPE_TYPE_TRIANGLE] = &TriangleCreator::GetInstance();
  creators_[SHAPE_TYPE_RECTANGLE] = &RectangleCreator::GetInstance();
  creators_[SHAPE_TYPE_CIRCLE] = &CircleCreator::GetInstance();
}

ShapeController::~ShapeController() = default;

bool ShapeController::ReadShapes(std::istream& inputStream)
{
  std::string line;
  while (std::getline(inputStream, line))
  {
    if (line.empty())
    {
      continue;
    }

    auto shape = ParseShape(line);
    if (shape != nullptr)
    {
      shapes_.push_back(shape);
    }
  }
  return true;
}

bool ShapeController::ReadShapesFromFile(const std::string& inputFilePath)
{
  std::ifstream inputFile(inputFilePath);
  if (!inputFile.is_open())
  {
    return false;
  }
  return ReadShapes(inputFile);
}

bool ShapeController::WriteShapesInfo(std::ostream& outputStream) const
{
  ShapePrintVisitor printVisitor(outputStream);
  std::for_each(
    shapes_.begin(),
    shapes_.end(),
    [&printVisitor](const std::shared_ptr<IShape>& shape)
    {
      if (shape != nullptr)
      {
        shape->Accept(printVisitor);
      }
    });
  return true;
}

bool ShapeController::WriteShapesInfoToFile(
  const std::string& outputFilePath) const
{
  std::ofstream outputFile(outputFilePath);
  if (!outputFile.is_open())
  {
    return false;
  }
  return WriteShapesInfo(outputFile);
}

const std::vector<std::shared_ptr<IShape>>& ShapeController::GetShapes() const
{
  return shapes_;
}

void ShapeController::RenderAll(sf::RenderWindow& window) const
{
  std::for_each(
    shapes_.begin(),
    shapes_.end(),
    [&window](const std::shared_ptr<IShape>& shape)
    {
      if (shape != nullptr)
      {
        shape->Draw(window);
      }
    });
}

std::shared_ptr<IShape> ShapeController::ParseShape(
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

  auto iterator = creators_.find(shapeType);
  if (iterator != creators_.end() && iterator->second != nullptr)
  {
    return iterator->second->CreateShape(arguments);
  }

  return nullptr;
}
