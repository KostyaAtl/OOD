#include <iostream>
#include <string>

#include <SFML/Graphics.hpp>

#include "ShapeController.h"

namespace
{
const unsigned int WINDOW_WIDTH = 1000;
const unsigned int WINDOW_HEIGHT = 700;
const unsigned int FRAME_RATE_LIMIT = 60;
const float VIEW_ORIGIN = 0.0f;
const char* WINDOW_TITLE = "Shape Editor - Lab 2";
const char* DEFAULT_INPUT_FILE = "input.txt";
const char* DEFAULT_OUTPUT_FILE = "output.txt";
const char* HEADLESS_FLAG = "--headless";

const sf::Color BACKGROUND_COLOR = sf::Color(30, 30, 30);

const char* MSG_ERROR_OPEN_INPUT = "Failed to open input file: ";
const char* MSG_ERROR_WRITE_OUTPUT = "Failed to write output file: ";
const char* MSG_SUCCESS_PROCESSED =
  "Successfully processed shapes. Output written to: ";
const char* MSG_CONTROLS =
  "Controls: Left Click - select/drag, Shift+Click - multi-select, "
  "Ctrl+G - group, Ctrl+U - ungroup, Ctrl+A - select all, Esc - clear";

const int ARG_INPUT_INDEX = 1;
const int ARG_OUTPUT_INDEX = 2;
const int ARG_HEADLESS_INDEX = 3;
const int EXIT_SUCCESS_CODE = 0;
const int EXIT_ERROR_CODE = 1;

bool isShiftDown()
{
  bool isLeftShift = sf::Keyboard::isKeyPressed(sf::Keyboard::LShift);
  bool isRightShift = sf::Keyboard::isKeyPressed(sf::Keyboard::RShift);
  return isLeftShift || isRightShift;
}

bool isControlDown()
{
  bool isLeftCtrl = sf::Keyboard::isKeyPressed(sf::Keyboard::LControl);
  bool isRightCtrl = sf::Keyboard::isKeyPressed(sf::Keyboard::RControl);
  return isLeftCtrl || isRightCtrl;
}
}

int main(int argumentCount, char* argumentValues[])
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
  if (!controller.readShapesFromFile(inputFilePath))
  {
    std::cerr << MSG_ERROR_OPEN_INPUT << inputFilePath << std::endl;
    return EXIT_ERROR_CODE;
  }

  if (!controller.writeShapesInfoToFile(outputFilePath))
  {
    std::cerr << MSG_ERROR_WRITE_OUTPUT << outputFilePath << std::endl;
    return EXIT_ERROR_CODE;
  }

  std::cout << MSG_SUCCESS_PROCESSED << outputFilePath << std::endl;

  if (isHeadless)
  {
    return EXIT_SUCCESS_CODE;
  }

  std::cout << MSG_CONTROLS << std::endl;

  sf::RenderWindow window(
    sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT),
    WINDOW_TITLE);
  window.setFramerateLimit(FRAME_RATE_LIMIT);

  while (window.isOpen())
  {
    sf::Event event;
    while (window.pollEvent(event))
    {
      if (event.type == sf::Event::Closed)
      {
        window.close();
      }
      else if (event.type == sf::Event::Resized)
      {
        sf::FloatRect visibleArea(
          VIEW_ORIGIN,
          VIEW_ORIGIN,
          static_cast<float>(event.size.width),
          static_cast<float>(event.size.height));
        window.setView(sf::View(visibleArea));
      }
      else if (event.type == sf::Event::MouseButtonPressed)
      {
        if (event.mouseButton.button == sf::Mouse::Left)
        {
          sf::Vector2f mousePosition = window.mapPixelToCoords(
            sf::Vector2i(event.mouseButton.x, event.mouseButton.y));
          controller.handleMousePress(mousePosition, isShiftDown());
        }
      }
      else if (event.type == sf::Event::MouseMoved)
      {
        sf::Vector2f mousePosition = window.mapPixelToCoords(
          sf::Vector2i(event.mouseMove.x, event.mouseMove.y));
        controller.handleMouseMove(mousePosition);
      }
      else if (event.type == sf::Event::MouseButtonReleased)
      {
        if (event.mouseButton.button == sf::Mouse::Left)
        {
          sf::Vector2f mousePosition = window.mapPixelToCoords(
            sf::Vector2i(event.mouseButton.x, event.mouseButton.y));
          controller.handleMouseRelease(mousePosition);
        }
      }
      else if (event.type == sf::Event::KeyPressed)
      {
        if (isControlDown() && event.key.code == sf::Keyboard::G)
        {
          controller.groupSelected();
        }
        else if (isControlDown() && event.key.code == sf::Keyboard::U)
        {
          controller.ungroupSelected();
        }
        else if (isControlDown() && event.key.code == sf::Keyboard::A)
        {
          controller.selectAll();
        }
        else if (event.key.code == sf::Keyboard::Escape)
        {
          controller.clearSelection();
        }
      }
    }

    window.clear(BACKGROUND_COLOR);
    controller.renderAll(window);
    window.display();
  }

  return EXIT_SUCCESS_CODE;
}
