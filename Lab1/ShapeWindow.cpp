#include <SFML/Graphics.hpp>

#include "ShapeController.h"
#include "ShapeWindow.h"

namespace
{
const unsigned int FRAME_RATE_LIMIT = 60;
const float VIEW_ORIGIN = 0.0f;
const sf::Color BACKGROUND_COLOR = sf::Color(30, 30, 30);
}

ShapeWindow::ShapeWindow(
  unsigned int width,
  unsigned int height,
  const std::string& title)
  : width_(width)
  , height_(height)
  , title_(title)
{
}

void ShapeWindow::Run(const ShapeController& controller) const
{
  sf::RenderWindow window(sf::VideoMode(width_, height_), title_);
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
    }

    window.clear(BACKGROUND_COLOR);
    controller.RenderAll(window);
    window.display();
  }
}
