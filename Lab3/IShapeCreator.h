#ifndef LAB3_ISHAPECREATOR_H
#define LAB3_ISHAPECREATOR_H

#include <memory>
#include <string>

#include "IShape.h"

class IShapeCreator
{
public:
  virtual ~IShapeCreator() = default;

  virtual std::shared_ptr<IShape> createShape(
    const std::string& arguments) const = 0;
};

#endif
