#ifndef LAB2_SELECTIONFRAME_H
#define LAB2_SELECTIONFRAME_H

#include <vector>

#include <SFML/Graphics.hpp>

class SelectionFrame
{
public:
  SelectionFrame();
  ~SelectionFrame();

  std::vector<sf::Vector2f> computeMarkerPositions(
    const sf::FloatRect& bounds) const;
  void draw(sf::RenderWindow& window, const sf::FloatRect& bounds) const;
};

#endif
