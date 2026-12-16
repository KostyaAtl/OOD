#ifndef LAB2_SHAPECOMPOSITE_H
#define LAB2_SHAPECOMPOSITE_H

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include "IShape.h"

class ShapeComposite : public IShape
{
public:
  ShapeComposite();
  ~ShapeComposite() override;

  void add(const std::shared_ptr<IShape>& shape);
  void remove(const std::shared_ptr<IShape>& shape);
  void clear();

  std::size_t getChildCount() const;
  std::shared_ptr<IShape> getChild(std::size_t index) const;
  const std::vector<std::shared_ptr<IShape>>& getChildren() const;
  std::shared_ptr<IShape> findChildAt(const sf::Vector2f& point) const;

  double getPerimeter() const override;
  double getArea() const override;
  std::string getName() const override;
  std::string toString() const override;
  void draw(sf::RenderWindow& window) const override;

  sf::FloatRect getBounds() const override;
  bool isPointInside(const sf::Vector2f& point) const override;
  void move(const sf::Vector2f& offset) override;
  bool isComposite() const override;

private:
  bool hasValidBounds() const;

  std::vector<std::shared_ptr<IShape>> children_;
};

#endif
