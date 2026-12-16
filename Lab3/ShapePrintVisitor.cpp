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

void writeFormattedInfo(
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

void ShapePrintVisitor::visit(const Circle& circle)
{
  writeFormattedInfo(
    outputStream_,
    circle.getName(),
    circle.getPerimeter(),
    circle.getArea());
}

void ShapePrintVisitor::visit(const Rectangle& rectangle)
{
  writeFormattedInfo(
    outputStream_,
    rectangle.getName(),
    rectangle.getPerimeter(),
    rectangle.getArea());
}

void ShapePrintVisitor::visit(const Triangle& triangle)
{
  writeFormattedInfo(
    outputStream_,
    triangle.getName(),
    triangle.getPerimeter(),
    triangle.getArea());
}
