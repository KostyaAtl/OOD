#ifndef LAB2_TRIANGLECREATOR_H
#define LAB2_TRIANGLECREATOR_H

#include <memory>
#include <string>

#include "IShapeCreator.h"

class TriangleCreator : public IShapeCreator
{
public:
  static TriangleCreator& GetInstance();

  TriangleCreator(const TriangleCreator&) = delete;
  TriangleCreator& operator=(const TriangleCreator&) = delete;
  TriangleCreator(TriangleCreator&&) = delete;
  TriangleCreator& operator=(TriangleCreator&&) = delete;

  std::shared_ptr<IShape> CreateShape(
    const std::string& arguments) const override;

private:
  TriangleCreator();
  ~TriangleCreator() override;
};

#endif
