#ifndef LAB3_SHAPECONTROLLER_H
#define LAB3_SHAPECONTROLLER_H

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

  bool ReadShapes(std::istream& inputStream);
  bool ReadShapesFromFile(const std::string& inputFilePath);

  bool WriteShapesInfo(std::ostream& outputStream) const;
  bool WriteShapesInfoToFile(const std::string& outputFilePath) const;

  const std::vector<std::shared_ptr<IShape>>& GetShapes() const;

  void RenderAll(sf::RenderWindow& window) const;

  std::shared_ptr<IShape> ParseShape(const std::string& line) const;

private:
  std::map<std::string, IShapeCreator*> creators_;
  std::vector<std::shared_ptr<IShape>> shapes_;
};

#endif
