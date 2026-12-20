#include <cmath>
#include <ostream>
#include <string>

#include "Circle.h"
#include "Rectangle.h"
#include "ShapePrintVisitor.h"
#include "Triangle.h"

namespace
{
const std::string LABEL_PERIMETER = ": P=";
const std::string LABEL_AREA = "; S=";
const std::string NEWLINE_STRING = "\n";

void WriteFormattedInfo(
  std::ostream& outputStream,
  const std::string& shapeName,
  double perimeter,
  double area)
{
  outputStream << shapeName << LABEL_PERIMETER
               << static_cast<long long>(std::round(perimeter))
               << LABEL_AREA
               << static_cast<long long>(std::round(area))
               << NEWLINE_STRING;
}
}

ShapePrintVisitor::ShapePrintVisitor(std::ostream& outputStream)
  : outputStream_(outputStream)
{
}

ShapePrintVisitor::~ShapePrintVisitor() = default;

void ShapePrintVisitor::Visit(const Circle& circle)
{
  WriteFormattedInfo(
    outputStream_,
    circle.GetName(),
    circle.GetPerimeter(),
    circle.GetArea());
}

void ShapePrintVisitor::Visit(const Rectangle& rectangle)
{
  WriteFormattedInfo(
    outputStream_,
    rectangle.GetName(),
    rectangle.GetPerimeter(),
    rectangle.GetArea());
}

void ShapePrintVisitor::Visit(const Triangle& triangle)
{
  WriteFormattedInfo(
    outputStream_,
    triangle.GetName(),
    triangle.GetPerimeter(),
    triangle.GetArea());
}
