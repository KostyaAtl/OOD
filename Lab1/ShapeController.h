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

  bool readShapes(std::istream& inputStream);
  bool readShapesFromFile(const std::string& inputFilePath);

  bool writeShapesInfo(std::ostream& outputStream) const;
  bool writeShapesInfoToFile(const std::string& outputFilePath) const;

  const std::vector<std::shared_ptr<IShape>>& getShapes() const;

  void renderAll(sf::RenderWindow& window) const;

  std::shared_ptr<IShape> parseShape(const std::string& line) const;

private:
  std::shared_ptr<IShape> parseTriangle(const std::string& arguments) const;
  std::shared_ptr<IShape> parseRectangle(const std::string& arguments) const;
  std::shared_ptr<IShape> parseCircle(const std::string& arguments) const;

  std::vector<std::shared_ptr<IShape>> shapes_;
};

#endif
