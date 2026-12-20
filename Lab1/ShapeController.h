#ifndef LAB1_SHAPECONTROLLER_H
#define LAB1_SHAPECONTROLLER_H

#include <iosfwd>
#include <memory>
#include <string>
#include <vector>

#include "IShape.h"

class ShapeController
{
public:
  ShapeController();
  ~ShapeController();

  bool ReadShapes(std::istream& inputStream);
  bool ReadShapesFromFile(const std::string& inputFilePath);

  bool WriteShapesInfo(std::ostream& outputStream) const;
  bool WriteShapesInfoToFile(const std::string& outputFilePath) const;

  const std::vector<std::shared_ptr<IShape>>& GetShapes() const;

  void RenderAll(sf::RenderWindow& window) const;

  std::shared_ptr<IShape> ParseShape(const std::string& line) const;

private:
  std::shared_ptr<IShape> ParseTriangle(const std::string& arguments) const;
  std::shared_ptr<IShape> ParseRectangle(const std::string& arguments) const;
  std::shared_ptr<IShape> ParseCircle(const std::string& arguments) const;

  std::vector<std::shared_ptr<IShape>> shapes_;
};

#endif
