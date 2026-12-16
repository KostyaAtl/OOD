#define WIN32_LEAN_AND_MEAN
#define NOGDI
#define CATCH_CONFIG_MAIN

#include <cmath>
#include <cstdio>
#include <fstream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>

#include "Circle.h"
#include "Rectangle.h"
#include "SelectionFrame.h"
#include "ShapeComposite.h"
#include "ShapeController.h"
#include "Triangle.h"
#include "catch.hpp"

namespace
{
const double EPSILON = 0.001;
}

TEST_CASE("Circle calculates perimeter, area, bounds and hit testing")
{
  Circle circle(100.0f, 100.0f, 50.0f);

  CHECK(circle.getName() == "CIRCLE");
  CHECK_FALSE(circle.isComposite());
  CHECK(circle.getPerimeter() == Approx(314.159265).epsilon(EPSILON));
  CHECK(circle.getArea() == Approx(7853.98163).epsilon(EPSILON));
  CHECK(circle.toString() == "CIRCLE: P=314; S=7854");

  sf::FloatRect bounds = circle.getBounds();
  CHECK(bounds.left == Approx(50.0f));
  CHECK(bounds.top == Approx(50.0f));
  CHECK(bounds.width == Approx(100.0f));
  CHECK(bounds.height == Approx(100.0f));

  CHECK(circle.isPointInside(sf::Vector2f(100.0f, 100.0f)));
  CHECK(circle.isPointInside(sf::Vector2f(150.0f, 100.0f)));
  CHECK(circle.isPointInside(sf::Vector2f(130.0f, 130.0f)));
  CHECK_FALSE(circle.isPointInside(sf::Vector2f(55.0f, 55.0f)));
  CHECK_FALSE(circle.isPointInside(sf::Vector2f(151.0f, 100.0f)));
}

TEST_CASE("Circle move preserves geometry and updates bounds and hit area")
{
  Circle circle(100.0f, 100.0f, 50.0f);
  circle.move(sf::Vector2f(40.0f, -20.0f));

  CHECK(circle.getCenter().x == Approx(140.0f));
  CHECK(circle.getCenter().y == Approx(80.0f));
  CHECK(circle.getArea() == Approx(7853.98163).epsilon(EPSILON));
  CHECK(circle.getBounds().left == Approx(90.0f));
  CHECK(circle.getBounds().top == Approx(30.0f));
  CHECK(circle.isPointInside(sf::Vector2f(140.0f, 80.0f)));
  CHECK_FALSE(circle.isPointInside(sf::Vector2f(60.0f, 100.0f)));
}

TEST_CASE("Circle handles zero radius and throws on negative radius")
{
  Circle zeroCircle(10.0f, 20.0f, 0.0f);
  CHECK(zeroCircle.getPerimeter() == Approx(0.0));
  CHECK(zeroCircle.getArea() == Approx(0.0));
  CHECK(zeroCircle.isPointInside(sf::Vector2f(10.0f, 20.0f)));
  CHECK_FALSE(zeroCircle.isPointInside(sf::Vector2f(11.0f, 20.0f)));

  CHECK_THROWS_AS(Circle(0.0f, 0.0f, -1.0f), std::invalid_argument);
}

TEST_CASE("Rectangle calculates bounds, hit testing and move")
{
  Rectangle rectangle(300.0f, 250.0f, 200.0f, 150.0f);

  CHECK(rectangle.getName() == "RECTANGLE");
  CHECK_FALSE(rectangle.isComposite());
  CHECK(rectangle.getPerimeter() == Approx(400.0));
  CHECK(rectangle.getArea() == Approx(10000.0));

  sf::FloatRect bounds = rectangle.getBounds();
  CHECK(bounds.left == Approx(200.0f));
  CHECK(bounds.top == Approx(150.0f));
  CHECK(bounds.width == Approx(100.0f));
  CHECK(bounds.height == Approx(100.0f));

  CHECK(rectangle.isPointInside(sf::Vector2f(250.0f, 200.0f)));
  CHECK(rectangle.isPointInside(sf::Vector2f(200.0f, 150.0f)));
  CHECK(rectangle.isPointInside(sf::Vector2f(300.0f, 250.0f)));
  CHECK_FALSE(rectangle.isPointInside(sf::Vector2f(199.0f, 200.0f)));
  CHECK_FALSE(rectangle.isPointInside(sf::Vector2f(301.0f, 200.0f)));

  rectangle.move(sf::Vector2f(-50.0f, 25.0f));
  CHECK(rectangle.getBounds().left == Approx(150.0f));
  CHECK(rectangle.getBounds().top == Approx(175.0f));
  CHECK(rectangle.isPointInside(sf::Vector2f(160.0f, 185.0f)));
  CHECK_FALSE(rectangle.isPointInside(sf::Vector2f(260.0f, 200.0f)));
}

TEST_CASE("Triangle calculates bounds and exact interior hit testing")
{
  Triangle triangleCcw(
    sf::Vector2f(0.0f, 0.0f),
    sf::Vector2f(100.0f, 0.0f),
    sf::Vector2f(0.0f, 100.0f));

  Triangle triangleCw(
    sf::Vector2f(0.0f, 0.0f),
    sf::Vector2f(0.0f, 100.0f),
    sf::Vector2f(100.0f, 0.0f));

  CHECK(triangleCcw.getArea() == Approx(5000.0));
  CHECK(triangleCw.getArea() == Approx(5000.0));
  CHECK_FALSE(triangleCcw.isComposite());

  sf::FloatRect bounds = triangleCcw.getBounds();
  CHECK(bounds.left == Approx(0.0f));
  CHECK(bounds.top == Approx(0.0f));
  CHECK(bounds.width == Approx(100.0f));
  CHECK(bounds.height == Approx(100.0f));

  CHECK(triangleCcw.isPointInside(sf::Vector2f(20.0f, 20.0f)));
  CHECK(triangleCcw.isPointInside(sf::Vector2f(50.0f, 0.0f)));
  CHECK(triangleCcw.isPointInside(sf::Vector2f(50.0f, 50.0f)));
  CHECK_FALSE(triangleCcw.isPointInside(sf::Vector2f(80.0f, 80.0f)));
  CHECK_FALSE(triangleCcw.isPointInside(sf::Vector2f(-1.0f, 10.0f)));

  CHECK(triangleCw.isPointInside(sf::Vector2f(20.0f, 20.0f)));
  CHECK_FALSE(triangleCw.isPointInside(sf::Vector2f(80.0f, 80.0f)));

  triangleCcw.move(sf::Vector2f(20.0f, 30.0f));
  CHECK(triangleCcw.getArea() == Approx(5000.0));
  CHECK(triangleCcw.isPointInside(sf::Vector2f(40.0f, 50.0f)));
  CHECK_FALSE(triangleCcw.isPointInside(sf::Vector2f(10.0f, 10.0f)));
}

TEST_CASE("Triangle hit testing handles collinear and coincident edges")
{
  Triangle collinear(
    sf::Vector2f(100.0f, 100.0f),
    sf::Vector2f(200.0f, 200.0f),
    sf::Vector2f(150.0f, 150.0f));

  CHECK(collinear.getArea() == Approx(0.0));
  CHECK(collinear.isPointInside(sf::Vector2f(125.0f, 125.0f)));
  CHECK(collinear.isPointInside(sf::Vector2f(100.0f, 100.0f)));
  CHECK_FALSE(collinear.isPointInside(sf::Vector2f(50.0f, 50.0f)));
  CHECK_FALSE(collinear.isPointInside(sf::Vector2f(250.0f, 250.0f)));
  CHECK_FALSE(collinear.isPointInside(sf::Vector2f(150.0f, 140.0f)));

  Triangle coincident(
    sf::Vector2f(40.0f, 40.0f),
    sf::Vector2f(40.0f, 40.0f),
    sf::Vector2f(40.0f, 40.0f));
  CHECK(coincident.isPointInside(sf::Vector2f(40.0f, 40.0f)));
  CHECK_FALSE(coincident.isPointInside(sf::Vector2f(41.0f, 40.0f)));
}

TEST_CASE("ShapeComposite manages children, bounds, area, move and z-order")
{
  ShapeComposite group;
  CHECK(group.isComposite());
  CHECK(group.getName() == "GROUP");
  CHECK(group.getChildCount() == 0);
  CHECK(group.getArea() == Approx(0.0));
  CHECK(group.getPerimeter() == Approx(0.0));
  CHECK(group.getBounds().width == Approx(0.0f));
  CHECK_FALSE(group.isPointInside(sf::Vector2f(0.0f, 0.0f)));

  auto rectangle = std::make_shared<Rectangle>(10.0f, 10.0f, 50.0f, 50.0f);
  auto circle = std::make_shared<Circle>(100.0f, 100.0f, 20.0f);

  group.add(nullptr);
  group.add(rectangle);
  group.add(rectangle);
  group.add(circle);
  REQUIRE(group.getChildCount() == 2);

  double expectedArea = rectangle->getArea() + circle->getArea();
  double expectedPerimeter =
    rectangle->getPerimeter() + circle->getPerimeter();
  CHECK(group.getArea() == Approx(expectedArea));
  CHECK(group.getPerimeter() == Approx(expectedPerimeter));

  sf::FloatRect bounds = group.getBounds();
  CHECK(bounds.left == Approx(10.0f));
  CHECK(bounds.top == Approx(10.0f));
  CHECK(bounds.width == Approx(110.0f));
  CHECK(bounds.height == Approx(110.0f));

  CHECK(group.isPointInside(sf::Vector2f(30.0f, 30.0f)));
  CHECK(group.isPointInside(sf::Vector2f(100.0f, 100.0f)));
  CHECK_FALSE(group.isPointInside(sf::Vector2f(65.0f, 65.0f)));

  group.move(sf::Vector2f(20.0f, -5.0f));
  CHECK(group.isPointInside(sf::Vector2f(50.0f, 25.0f)));
  CHECK(group.isPointInside(sf::Vector2f(120.0f, 95.0f)));
  CHECK_FALSE(group.isPointInside(sf::Vector2f(15.0f, 15.0f)));

  group.remove(rectangle);
  CHECK(group.getChildCount() == 1);
}

TEST_CASE("ShapeComposite skips empty nested composite when computing bounds")
{
  auto emptyNested = std::make_shared<ShapeComposite>();
  auto rectangle = std::make_shared<Rectangle>(200.0f, 300.0f, 250.0f, 340.0f);

  ShapeComposite parent;
  parent.add(emptyNested);
  parent.add(rectangle);

  sf::FloatRect bounds = parent.getBounds();
  CHECK(bounds.left == Approx(200.0f));
  CHECK(bounds.top == Approx(300.0f));
  CHECK(bounds.width == Approx(50.0f));
  CHECK(bounds.height == Approx(40.0f));
}

TEST_CASE("SelectionFrame computes eight corner and midpoint markers")
{
  SelectionFrame frame;
  sf::FloatRect bounds(100.0f, 200.0f, 80.0f, 40.0f);

  std::vector<sf::Vector2f> markers = frame.computeMarkerPositions(bounds);
  REQUIRE(markers.size() == 8);

  CHECK(markers[0].x == Approx(96.0f));
  CHECK(markers[0].y == Approx(196.0f));
  CHECK(markers[1].x == Approx(140.0f));
  CHECK(markers[1].y == Approx(196.0f));
  CHECK(markers[2].x == Approx(184.0f));
  CHECK(markers[2].y == Approx(196.0f));
  CHECK(markers[3].x == Approx(184.0f));
  CHECK(markers[3].y == Approx(220.0f));
  CHECK(markers[4].x == Approx(184.0f));
  CHECK(markers[4].y == Approx(244.0f));
  CHECK(markers[5].x == Approx(140.0f));
  CHECK(markers[5].y == Approx(244.0f));
  CHECK(markers[6].x == Approx(96.0f));
  CHECK(markers[6].y == Approx(244.0f));
  CHECK(markers[7].x == Approx(96.0f));
  CHECK(markers[7].y == Approx(220.0f));
}

TEST_CASE("ShapeController handles single selection and z-order overlap")
{
  ShapeController controller;
  auto bottomRect = std::make_shared<Rectangle>(50.0f, 50.0f, 150.0f, 150.0f);
  auto topCircle = std::make_shared<Circle>(120.0f, 120.0f, 40.0f);
  controller.addShape(bottomRect);
  controller.addShape(topCircle);

  controller.handleMousePress(sf::Vector2f(120.0f, 120.0f), false);
  controller.handleMouseRelease(sf::Vector2f(120.0f, 120.0f));
  REQUIRE(controller.getSelectedShapes().size() == 1);
  CHECK(controller.isShapeSelected(topCircle));
  CHECK_FALSE(controller.isShapeSelected(bottomRect));

  controller.handleMousePress(sf::Vector2f(60.0f, 60.0f), false);
  controller.handleMouseRelease(sf::Vector2f(60.0f, 60.0f));
  REQUIRE(controller.getSelectedShapes().size() == 1);
  CHECK(controller.isShapeSelected(bottomRect));

  controller.handleMousePress(sf::Vector2f(500.0f, 500.0f), false);
  controller.handleMouseRelease(sf::Vector2f(500.0f, 500.0f));
  CHECK(controller.getSelectedShapes().empty());
}

TEST_CASE("ShapeController supports Shift+LeftClick multi-selection")
{
  ShapeController controller;
  auto rect1 = std::make_shared<Rectangle>(10.0f, 10.0f, 60.0f, 60.0f);
  auto rect2 = std::make_shared<Rectangle>(100.0f, 10.0f, 150.0f, 60.0f);
  controller.addShape(rect1);
  controller.addShape(rect2);

  controller.handleMousePress(sf::Vector2f(30.0f, 30.0f), false);
  controller.handleMouseRelease(sf::Vector2f(30.0f, 30.0f));
  REQUIRE(controller.getSelectedShapes().size() == 1);

  controller.handleMousePress(sf::Vector2f(120.0f, 30.0f), true);
  controller.handleMouseRelease(sf::Vector2f(120.0f, 30.0f));
  REQUIRE(controller.getSelectedShapes().size() == 2);
  CHECK(controller.isShapeSelected(rect1));
  CHECK(controller.isShapeSelected(rect2));

  controller.handleMousePress(sf::Vector2f(400.0f, 400.0f), true);
  controller.handleMouseRelease(sf::Vector2f(400.0f, 400.0f));
  CHECK(controller.getSelectedShapes().size() == 2);

  controller.handleMousePress(sf::Vector2f(30.0f, 30.0f), true);
  controller.handleMouseRelease(sf::Vector2f(30.0f, 30.0f));
  REQUIRE(controller.getSelectedShapes().size() == 1);
  CHECK(controller.isShapeSelected(rect2));
}

TEST_CASE("ShapeController handles grouping, ungrouping and nested groups")
{
  ShapeController controller;
  auto rect = std::make_shared<Rectangle>(10.0f, 10.0f, 50.0f, 50.0f);
  auto circle = std::make_shared<Circle>(120.0f, 30.0f, 20.0f);
  auto triangle = std::make_shared<Triangle>(
    sf::Vector2f(200.0f, 10.0f),
    sf::Vector2f(250.0f, 10.0f),
    sf::Vector2f(225.0f, 60.0f));

  controller.addShape(rect);
  controller.addShape(circle);
  controller.addShape(triangle);

  CHECK_FALSE(controller.groupSelected());

  controller.handleMousePress(sf::Vector2f(20.0f, 20.0f), false);
  controller.handleMouseRelease(sf::Vector2f(20.0f, 20.0f));
  CHECK_FALSE(controller.groupSelected());
  CHECK_FALSE(controller.ungroupSelected());

  controller.handleMousePress(sf::Vector2f(120.0f, 30.0f), true);
  controller.handleMouseRelease(sf::Vector2f(120.0f, 30.0f));
  REQUIRE(controller.groupSelected());

  CHECK(controller.getShapes().size() == 2);
  REQUIRE(controller.getSelectedShapes().size() == 1);
  auto firstGroup = controller.getSelectedShapes()[0];
  CHECK(firstGroup->isComposite());

  controller.clearSelection();
  controller.handleMousePress(sf::Vector2f(120.0f, 30.0f), false);
  controller.handleMouseRelease(sf::Vector2f(120.0f, 30.0f));
  REQUIRE(controller.getSelectedShapes().size() == 1);
  CHECK(controller.getSelectedShapes()[0] == firstGroup);

  controller.handleMousePress(sf::Vector2f(225.0f, 30.0f), true);
  controller.handleMouseRelease(sf::Vector2f(225.0f, 30.0f));
  REQUIRE(controller.groupSelected());
  CHECK(controller.getShapes().size() == 1);
  REQUIRE(controller.getSelectedShapes().size() == 1);
  CHECK(controller.getSelectedShapes()[0]->isComposite());

  REQUIRE(controller.ungroupSelected());
  CHECK(controller.getShapes().size() == 2);
  REQUIRE(controller.getSelectedShapes().size() == 2);

  REQUIRE(controller.ungroupSelected());
  CHECK(controller.getShapes().size() == 3);
  REQUIRE(controller.getSelectedShapes().size() == 3);
}

TEST_CASE("ShapeController drags single and grouped shapes")
{
  ShapeController controller;
  auto rect = std::make_shared<Rectangle>(20.0f, 20.0f, 70.0f, 70.0f);
  auto circle = std::make_shared<Circle>(150.0f, 50.0f, 25.0f);
  controller.addShape(rect);
  controller.addShape(circle);

  controller.handleMouseMove(sf::Vector2f(100.0f, 100.0f));
  CHECK(rect->getLeftTop().x == Approx(20.0f));

  controller.handleMousePress(sf::Vector2f(40.0f, 40.0f), false);
  controller.handleMouseMove(sf::Vector2f(70.0f, 90.0f));
  controller.handleMouseRelease(sf::Vector2f(70.0f, 90.0f));

  CHECK(rect->getLeftTop().x == Approx(50.0f));
  CHECK(rect->getLeftTop().y == Approx(70.0f));
  CHECK(circle->getCenter().x == Approx(150.0f));

  controller.selectAll();
  REQUIRE(controller.groupSelected());

  controller.handleMousePress(sf::Vector2f(60.0f, 80.0f), false);
  controller.handleMouseMove(sf::Vector2f(80.0f, 90.0f));
  controller.handleMouseRelease(sf::Vector2f(80.0f, 90.0f));

  CHECK(rect->getLeftTop().x == Approx(70.0f));
  CHECK(rect->getLeftTop().y == Approx(80.0f));
  CHECK(circle->getCenter().x == Approx(170.0f));
  CHECK(circle->getCenter().y == Approx(60.0f));
}

TEST_CASE("ShapeController drags multi-selection and collapses click")
{
  ShapeController controller;
  auto rect1 = std::make_shared<Rectangle>(10.0f, 10.0f, 50.0f, 50.0f);
  auto rect2 = std::make_shared<Rectangle>(100.0f, 10.0f, 140.0f, 50.0f);
  controller.addShape(rect1);
  controller.addShape(rect2);

  controller.selectAll();
  REQUIRE(controller.getSelectedShapes().size() == 2);

  controller.handleMousePress(sf::Vector2f(20.0f, 20.0f), false);
  controller.handleMouseMove(sf::Vector2f(35.0f, 45.0f));
  controller.handleMouseRelease(sf::Vector2f(35.0f, 45.0f));

  CHECK(controller.getSelectedShapes().size() == 2);
  CHECK(rect1->getLeftTop().x == Approx(25.0f));
  CHECK(rect1->getLeftTop().y == Approx(35.0f));
  CHECK(rect2->getLeftTop().x == Approx(115.0f));
  CHECK(rect2->getLeftTop().y == Approx(35.0f));

  controller.handleMousePress(sf::Vector2f(125.0f, 45.0f), false);
  controller.handleMouseRelease(sf::Vector2f(125.0f, 45.0f));

  REQUIRE(controller.getSelectedShapes().size() == 1);
  CHECK(controller.isShapeSelected(rect2));
}

TEST_CASE("ShapeController reads and writes shape files")
{
  std::string inputData =
    "TRIANGLE: P1=0,0; P2=30,0; P3:0, 40\n"
    "RECTANGLE: P1=10,10; P2=20,30;\n"
    "CIRCLE: C=0,0; R=10\n"
    "CIRCLE: C=0,0; R=-10\n";

  std::istringstream inputStream(inputData);
  ShapeController controller;
  REQUIRE(controller.readShapes(inputStream));
  REQUIRE(controller.getShapes().size() == 3);

  std::ostringstream outputStream;
  REQUIRE(controller.writeShapesInfo(outputStream));
  CHECK(outputStream.str() ==
    "TRIANGLE: P=120; S=600\n"
    "RECTANGLE: P=60; S=200\n"
    "CIRCLE: P=63; S=314\n");

  CHECK_FALSE(controller.readShapesFromFile("missing_lab2_file_123.txt"));
}
