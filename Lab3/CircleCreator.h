#ifndef LAB3_CIRCLECREATOR_H
#define LAB3_CIRCLECREATOR_H

#include <memory>
#include <string>

#include "IShapeCreator.h"

class CircleCreator : public IShapeCreator
{
public:
  static CircleCreator& getInstance();

  CircleCreator(const CircleCreator&) = delete;
  CircleCreator& operator=(const CircleCreator&) = delete;
  CircleCreator(CircleCreator&&) = delete;
  CircleCreator& operator=(CircleCreator&&) = delete;

  std::shared_ptr<IShape> createShape(
    const std::string& arguments) const override;

private:
  CircleCreator();
  ~CircleCreator() override;
};

#endif
