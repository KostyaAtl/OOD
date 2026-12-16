#include "SelectionFrame.h"

namespace
{
const float FRAME_PADDING = 4.0f;
const float FRAME_THICKNESS = 1.5f;
const float MARKER_SIZE = 8.0f;
const float MARKER_HALF_DIVISOR = 2.0f;
const float MARKER_OUTLINE_THICKNESS = 1.5f;
const sf::Color FRAME_COLOR = sf::Color(0, 191, 255);
const sf::Color MARKER_FILL_COLOR = sf::Color::White;
const sf::Color MARKER_OUTLINE_COLOR = sf::Color(0, 140, 210);
}

SelectionFrame::SelectionFrame() = default;

SelectionFrame::~SelectionFrame() = default;

std::vector<sf::Vector2f> SelectionFrame::computeMarkerPositions(
  const sf::FloatRect& bounds) const
{
  float left = bounds.left - FRAME_PADDING;
  float top = bounds.top - FRAME_PADDING;
  float right = bounds.left + bounds.width + FRAME_PADDING;
  float bottom = bounds.top + bounds.height + FRAME_PADDING;
  float centerX = (left + right) / MARKER_HALF_DIVISOR;
  float centerY = (top + bottom) / MARKER_HALF_DIVISOR;

  std::vector<sf::Vector2f> markers;
  markers.emplace_back(left, top);
  markers.emplace_back(centerX, top);
  markers.emplace_back(right, top);
  markers.emplace_back(right, centerY);
  markers.emplace_back(right, bottom);
  markers.emplace_back(centerX, bottom);
  markers.emplace_back(left, bottom);
  markers.emplace_back(left, centerY);
  return markers;
}

void SelectionFrame::draw(
  sf::RenderWindow& window,
  const sf::FloatRect& bounds) const
{
  float left = bounds.left - FRAME_PADDING;
  float top = bounds.top - FRAME_PADDING;
  float width = bounds.width + MARKER_HALF_DIVISOR * FRAME_PADDING;
  float height = bounds.height + MARKER_HALF_DIVISOR * FRAME_PADDING;

  sf::RectangleShape frameRect(sf::Vector2f(width, height));
  frameRect.setPosition(left, top);
  frameRect.setFillColor(sf::Color::Transparent);
  frameRect.setOutlineColor(FRAME_COLOR);
  frameRect.setOutlineThickness(FRAME_THICKNESS);
  window.draw(frameRect);

  float halfMarker = MARKER_SIZE / MARKER_HALF_DIVISOR;
  std::vector<sf::Vector2f> markerPositions = computeMarkerPositions(bounds);

  for (const auto& markerCenter : markerPositions)
  {
    sf::RectangleShape markerRect(sf::Vector2f(MARKER_SIZE, MARKER_SIZE));
    markerRect.setPosition(
      markerCenter.x - halfMarker,
      markerCenter.y - halfMarker);
    markerRect.setFillColor(MARKER_FILL_COLOR);
    markerRect.setOutlineColor(MARKER_OUTLINE_COLOR);
    markerRect.setOutlineThickness(MARKER_OUTLINE_THICKNESS);
    window.draw(markerRect);
  }
}
