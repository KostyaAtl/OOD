#ifndef LAB2_SHAPECONTROLLER_H
#define LAB2_SHAPECONTROLLER_H

#include <iosfwd>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "IShape.h"
#include "IShapeCreator.h"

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
  std::map<std::string, IShapeCreator*> creators_;
  std::vector<std::shared_ptr<IShape>> shapes_;
};

#endif
