#ifndef LAB3_ISHAPEVISITOR_H
#define LAB3_ISHAPEVISITOR_H

class Circle;
class Rectangle;
class Triangle;

class IShapeVisitor
{
public:
  virtual ~IShapeVisitor() = default;

  virtual void Visit(const Circle& circle) = 0;
  virtual void Visit(const Rectangle& rectangle) = 0;
  virtual void Visit(const Triangle& triangle) = 0;
};

#endif
