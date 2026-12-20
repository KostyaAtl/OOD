#ifndef LAB3_SHAPEPRINTVISITOR_H
#define LAB3_SHAPEPRINTVISITOR_H

#include <iosfwd>

#include "IShapeVisitor.h"

class ShapePrintVisitor : public IShapeVisitor
{
public:
  explicit ShapePrintVisitor(std::ostream& outputStream);
  ~ShapePrintVisitor() override;

  void Visit(const Circle& circle) override;
  void Visit(const Rectangle& rectangle) override;
  void Visit(const Triangle& triangle) override;

private:
  std::ostream& outputStream_;
};

#endif
