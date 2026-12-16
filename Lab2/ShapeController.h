#ifndef LAB2_SHAPECONTROLLER_H
#define LAB2_SHAPECONTROLLER_H

#include <iosfwd>
#include <memory>
#include <string>
#include <vector>

#include "IShape.h"
#include "SelectionFrame.h"
#include "ShapeComposite.h"

class ShapeController
{
public:
  ShapeController();
  ~ShapeController();

  bool readShapes(std::istream& inputStream);
  bool readShapesFromFile(const std::string& inputFilePath);

  bool writeShapesInfo(std::ostream& outputStream) const;
  bool writeShapesInfoToFile(const std::string& outputFilePath) const;

  void addShape(const std::shared_ptr<IShape>& shape);
  const ShapeComposite& getCanvas() const;
  const std::vector<std::shared_ptr<IShape>>& getShapes() const;
  const std::vector<std::shared_ptr<IShape>>& getSelectedShapes() const;
  bool isShapeSelected(const std::shared_ptr<IShape>& shape) const;

  void renderAll(sf::RenderWindow& window) const;

  std::shared_ptr<IShape> parseShape(const std::string& line) const;

  void handleMousePress(
    const sf::Vector2f& position,
    bool isShiftPressed);
  void handleMouseMove(const sf::Vector2f& position);
  void handleMouseRelease(const sf::Vector2f& position);

  bool groupSelected();
  bool ungroupSelected();
  void selectAll();
  void clearSelection();

private:
  std::shared_ptr<IShape> parseTriangle(const std::string& arguments) const;
  std::shared_ptr<IShape> parseRectangle(const std::string& arguments) const;
  std::shared_ptr<IShape> parseCircle(const std::string& arguments) const;

  ShapeComposite canvas_;
  std::vector<std::shared_ptr<IShape>> selectedShapes_;
  SelectionFrame selectionFrame_;
  bool isDragging_;
  bool hasDragged_;
  sf::Vector2f lastMousePosition_;
  std::shared_ptr<IShape> pendingSingleSelectShape_;
};

#endif
