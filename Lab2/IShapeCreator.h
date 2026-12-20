#ifndef LAB2_ISHAPECREATOR_H
#define LAB2_ISHAPECREATOR_H

#include <memory>
#include <string>

#include "IShape.h"

class IShapeCreator
{
public:
  virtual ~IShapeCreator() = default;

  virtual std::shared_ptr<IShape> CreateShape(
    const std::string& arguments) const = 0;
};

#endif
