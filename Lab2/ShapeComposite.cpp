#include <algorithm>
#include <cmath>
#include <sstream>

#include "ShapeComposite.h"

namespace
{
const double ZERO_SUM = 0.0;
const float ZERO_COORD = 0.0f;
const std::string SHAPE_NAME = "GROUP";
const std::string LABEL_PERIMETER = ": P=";
const std::string LABEL_AREA = "; S=";
}

ShapeComposite::ShapeComposite() = default;

ShapeComposite::~ShapeComposite() = default;

void ShapeComposite::add(const std::shared_ptr<IShape>& shape)
{
  bool isInvalid = (shape == nullptr) || (shape.get() == this);
  if (isInvalid)
  {
    return;
  }

  auto found = std::find(children_.begin(), children_.end(), shape);
  if (found == children_.end())
  {
    children_.push_back(shape);
  }
}

void ShapeComposite::remove(const std::shared_ptr<IShape>& shape)
{
  auto newEnd = std::remove(children_.begin(), children_.end(), shape);
  children_.erase(newEnd, children_.end());
}

void ShapeComposite::clear()
{
  children_.clear();
}

std::size_t ShapeComposite::getChildCount() const
{
  return children_.size();
}

std::shared_ptr<IShape> ShapeComposite::getChild(std::size_t index) const
{
  if (index >= children_.size())
  {
    return nullptr;
  }
  return children_[index];
}

const std::vector<std::shared_ptr<IShape>>& ShapeComposite::getChildren() const
{
  return children_;
}

std::shared_ptr<IShape> ShapeComposite::findChildAt(
  const sf::Vector2f& point) const
{
  for (auto iterator = children_.rbegin();
       iterator != children_.rend();
       ++iterator)
  {
    const auto& child = *iterator;
    if (child != nullptr && child->isPointInside(point))
    {
      return child;
    }
  }
  return nullptr;
}

double ShapeComposite::getPerimeter() const
{
  double totalPerimeter = ZERO_SUM;
  for (const auto& child : children_)
  {
    if (child != nullptr)
    {
      totalPerimeter += child->getPerimeter();
    }
  }
  return totalPerimeter;
}

double ShapeComposite::getArea() const
{
  double totalArea = ZERO_SUM;
  for (const auto& child : children_)
  {
    if (child != nullptr)
    {
      totalArea += child->getArea();
    }
  }
  return totalArea;
}

std::string ShapeComposite::getName() const
{
  return SHAPE_NAME;
}

std::string ShapeComposite::toString() const
{
  std::ostringstream outputStream;
  outputStream << getName() << LABEL_PERIMETER
               << static_cast<long long>(std::round(getPerimeter()))
               << LABEL_AREA
               << static_cast<long long>(std::round(getArea()));
  return outputStream.str();
}

void ShapeComposite::draw(sf::RenderWindow& window) const
{
  for (const auto& child : children_)
  {
    if (child != nullptr)
    {
      child->draw(window);
    }
  }
}

bool ShapeComposite::hasValidBounds() const
{
  for (const auto& child : children_)
  {
    if (child == nullptr)
    {
      continue;
    }
    if (!child->isComposite())
    {
      return true;
    }
    auto compositeChild =
      std::dynamic_pointer_cast<const ShapeComposite>(child);
    if (compositeChild != nullptr && compositeChild->hasValidBounds())
    {
      return true;
    }
  }
  return false;
}

sf::FloatRect ShapeComposite::getBounds() const
{
  bool hasInitializedBounds = false;
  float minX = ZERO_COORD;
  float minY = ZERO_COORD;
  float maxX = ZERO_COORD;
  float maxY = ZERO_COORD;

  for (const auto& child : children_)
  {
    if (child == nullptr)
    {
      continue;
    }

    if (child->isComposite())
    {
      auto compositeChild =
        std::dynamic_pointer_cast<const ShapeComposite>(child);
      if (compositeChild != nullptr && !compositeChild->hasValidBounds())
      {
        continue;
      }
    }

    sf::FloatRect childBounds = child->getBounds();
    float childRight = childBounds.left + childBounds.width;
    float childBottom = childBounds.top + childBounds.height;

    if (!hasInitializedBounds)
    {
      minX = childBounds.left;
      minY = childBounds.top;
      maxX = childRight;
      maxY = childBottom;
      hasInitializedBounds = true;
    }
    else
    {
      minX = std::min(minX, childBounds.left);
      minY = std::min(minY, childBounds.top);
      maxX = std::max(maxX, childRight);
      maxY = std::max(maxY, childBottom);
    }
  }

  if (!hasInitializedBounds)
  {
    return sf::FloatRect(ZERO_COORD, ZERO_COORD, ZERO_COORD, ZERO_COORD);
  }

  return sf::FloatRect(minX, minY, maxX - minX, maxY - minY);
}

bool ShapeComposite::isPointInside(const sf::Vector2f& point) const
{
  return std::any_of(
    children_.begin(),
    children_.end(),
    [&point](const std::shared_ptr<IShape>& child)
    {
      return child != nullptr && child->isPointInside(point);
    });
}

void ShapeComposite::move(const sf::Vector2f& offset)
{
  for (const auto& child : children_)
  {
    if (child != nullptr)
    {
      child->move(offset);
    }
  }
}

bool ShapeComposite::isComposite() const
{
  return true;
}
