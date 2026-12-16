#ifndef LAB3_SHAPEPRINTVISITOR_H
#define LAB3_SHAPEPRINTVISITOR_H

#include <iosfwd>

#include "IShapeVisitor.h"

class ShapePrintVisitor : public IShapeVisitor
{
public:
  explicit ShapePrintVisitor(std::ostream& outputStream);
  ~ShapePrintVisitor() override;

  void visit(const Circle& circle) override;
  void visit(const Rectangle& rectangle) override;
  void visit(const Triangle& triangle) override;

private:
  std::ostream& outputStream_;
};

#endif
