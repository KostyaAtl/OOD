#ifndef LAB2_RECTANGLECREATOR_H
#define LAB2_RECTANGLECREATOR_H

#include <memory>
#include <string>

#include "IShapeCreator.h"

class RectangleCreator : public IShapeCreator
{
public:
  static RectangleCreator& GetInstance();

  RectangleCreator(const RectangleCreator&) = delete;
  RectangleCreator& operator=(const RectangleCreator&) = delete;
  RectangleCreator(RectangleCreator&&) = delete;
  RectangleCreator& operator=(RectangleCreator&&) = delete;

  std::shared_ptr<IShape> CreateShape(
    const std::string& arguments) const override;

private:
  RectangleCreator();
  ~RectangleCreator() override;
};

#endif
