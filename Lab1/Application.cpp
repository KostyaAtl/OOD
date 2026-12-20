#include <iostream>
#include <string>

#include "Application.h"
#include "ShapeController.h"
#include "ShapeWindow.h"

namespace
{
const unsigned int WINDOW_WIDTH = 800;
const unsigned int WINDOW_HEIGHT = 600;
const char* WINDOW_TITLE = "Shape Viewer - Lab 1";
const char* DEFAULT_INPUT_FILE = "input.txt";
const char* DEFAULT_OUTPUT_FILE = "output.txt";
const char* HEADLESS_FLAG = "--headless";

const char* MSG_ERROR_OPEN_INPUT = "Failed to open input file: ";
const char* MSG_ERROR_WRITE_OUTPUT = "Failed to write output file: ";
const char* MSG_SUCCESS_PROCESSED =
  "Successfully processed shapes. Output written to: ";

const int ARG_INPUT_INDEX = 1;
const int ARG_OUTPUT_INDEX = 2;
const int ARG_HEADLESS_INDEX = 3;
const int EXIT_SUCCESS_CODE = 0;
const int EXIT_ERROR_CODE = 1;
}

int Application::Run(int argumentCount, char* argumentValues[]) const
{
  std::string inputFilePath = DEFAULT_INPUT_FILE;
  if (argumentCount > ARG_INPUT_INDEX)
  {
    inputFilePath = argumentValues[ARG_INPUT_INDEX];
  }

  std::string outputFilePath = DEFAULT_OUTPUT_FILE;
  if (argumentCount > ARG_OUTPUT_INDEX)
  {
    outputFilePath = argumentValues[ARG_OUTPUT_INDEX];
  }

  bool isHeadless = false;
  if (argumentCount > ARG_HEADLESS_INDEX)
  {
    std::string thirdArgument(argumentValues[ARG_HEADLESS_INDEX]);
    isHeadless = (thirdArgument == HEADLESS_FLAG);
  }

  ShapeController controller;
  if (!controller.ReadShapesFromFile(inputFilePath))
  {
    std::cerr << MSG_ERROR_OPEN_INPUT << inputFilePath << std::endl;
    return EXIT_ERROR_CODE;
  }

  if (!controller.WriteShapesInfoToFile(outputFilePath))
  {
    std::cerr << MSG_ERROR_WRITE_OUTPUT << outputFilePath << std::endl;
    return EXIT_ERROR_CODE;
  }

  std::cout << MSG_SUCCESS_PROCESSED << outputFilePath << std::endl;

  if (isHeadless)
  {
    return EXIT_SUCCESS_CODE;
  }

  ShapeWindow window(WINDOW_WIDTH, WINDOW_HEIGHT, WINDOW_TITLE);
  window.Run(controller);

  return EXIT_SUCCESS_CODE;
}
