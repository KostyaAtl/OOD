#ifndef LAB3_TRIANGLECREATOR_H
#define LAB3_TRIANGLECREATOR_H

#include <memory>
#include <string>

#include "IShapeCreator.h"

class TriangleCreator : public IShapeCreator
{
public:
  static TriangleCreator& getInstance();

  TriangleCreator(const TriangleCreator&) = delete;
  TriangleCreator& operator=(const TriangleCreator&) = delete;
  TriangleCreator(TriangleCreator&&) = delete;
  TriangleCreator& operator=(TriangleCreator&&) = delete;

  std::shared_ptr<IShape> createShape(
    const std::string& arguments) const override;

private:
  TriangleCreator();
  ~TriangleCreator() override;
};

#endif
