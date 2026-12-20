#ifndef LAB2_APPLICATION_H
#define LAB2_APPLICATION_H

class Application
{
public:
  Application() = default;
  ~Application() = default;

  int Run(int argumentCount, char* argumentValues[]) const;
};

#endif
