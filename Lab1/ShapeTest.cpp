#define WIN32_LEAN_AND_MEAN
#define NOGDI
#define CATCH_CONFIG_MAIN

#include <cmath>
#include <cstdio>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>

#include "Circle.h"
#include "Rectangle.h"
#include "ShapeController.h"
#include "Triangle.h"
#include "catch.hpp"

namespace
{
const double EPSILON = 0.001;
}

TEST_CASE("Circle calculates geometry, perimeter, area and string format")
{
  Circle circle(100.0f, 100.0f, 50.0f);

  CHECK(circle.getName() == "CIRCLE");
  CHECK(circle.getRadius() == Approx(50.0f));
  CHECK(circle.getCenter().x == Approx(100.0f));
  CHECK(circle.getCenter().y == Approx(100.0f));
  CHECK(circle.getPerimeter() == Approx(314.159265).epsilon(EPSILON));
  CHECK(circle.getArea() == Approx(7853.98163).epsilon(EPSILON));
  CHECK(circle.toString() == "CIRCLE: P=314; S=7854");
}

TEST_CASE("Circle handles zero radius and negative center coordinates")
{
  Circle zeroCircle(-25.0f, -40.0f, 0.0f);
  CHECK(zeroCircle.getPerimeter() == Approx(0.0));
  CHECK(zeroCircle.getArea() == Approx(0.0));
  CHECK(zeroCircle.toString() == "CIRCLE: P=0; S=0");

  Circle floatCircle(-10.5f, 20.5f, 10.0f);
  CHECK(floatCircle.getCenter().x == Approx(-10.5f));
  CHECK(floatCircle.getCenter().y == Approx(20.5f));
  CHECK(floatCircle.getPerimeter() == Approx(62.83185).epsilon(EPSILON));
  CHECK(floatCircle.getArea() == Approx(314.15926).epsilon(EPSILON));
}

TEST_CASE("Circle throws invalid_argument when radius is negative")
{
  CHECK_THROWS_AS(Circle(0.0f, 0.0f, -5.0f), std::invalid_argument);
}

TEST_CASE("Rectangle calculates geometry, perimeter and area")
{
  Rectangle rectangle(200.0f, 200.0f, 300.0f, 300.0f);

  CHECK(rectangle.getName() == "RECTANGLE");
  CHECK(rectangle.getWidth() == Approx(100.0f));
  CHECK(rectangle.getHeight() == Approx(100.0f));
  CHECK(rectangle.getLeftTop().x == Approx(200.0f));
  CHECK(rectangle.getLeftTop().y == Approx(200.0f));
  CHECK(rectangle.getPerimeter() == Approx(400.0));
  CHECK(rectangle.getArea() == Approx(10000.0));
  CHECK(rectangle.toString() == "RECTANGLE: P=400; S=10000");
}

TEST_CASE("Rectangle normalizes reversed diagonal coordinates")
{
  Rectangle reversed(300.0f, 400.0f, 100.0f, 150.0f);
  CHECK(reversed.getLeftTop().x == Approx(100.0f));
  CHECK(reversed.getLeftTop().y == Approx(150.0f));
  CHECK(reversed.getWidth() == Approx(200.0f));
  CHECK(reversed.getHeight() == Approx(250.0f));
  CHECK(reversed.getPerimeter() == Approx(900.0));
  CHECK(reversed.getArea() == Approx(50000.0));

  Rectangle mixedDiagonal(-50.0f, 100.0f, 50.0f, -20.0f);
  CHECK(mixedDiagonal.getLeftTop().x == Approx(-50.0f));
  CHECK(mixedDiagonal.getLeftTop().y == Approx(-20.0f));
  CHECK(mixedDiagonal.getWidth() == Approx(100.0f));
  CHECK(mixedDiagonal.getHeight() == Approx(120.0f));
  CHECK(mixedDiagonal.getPerimeter() == Approx(440.0));
  CHECK(mixedDiagonal.getArea() == Approx(12000.0));
}

TEST_CASE("Rectangle handles degenerate zero width, height and point cases")
{
  Rectangle zeroWidth(10.0f, 20.0f, 10.0f, 70.0f);
  CHECK(zeroWidth.getPerimeter() == Approx(100.0));
  CHECK(zeroWidth.getArea() == Approx(0.0));
  CHECK(zeroWidth.toString() == "RECTANGLE: P=100; S=0");

  Rectangle zeroHeight(10.0f, 20.0f, 60.0f, 20.0f);
  CHECK(zeroHeight.getPerimeter() == Approx(100.0));
  CHECK(zeroHeight.getArea() == Approx(0.0));

  Rectangle singlePoint(15.0f, 25.0f, 15.0f, 25.0f);
  CHECK(singlePoint.getPerimeter() == Approx(0.0));
  CHECK(singlePoint.getArea() == Approx(0.0));
  CHECK(singlePoint.toString() == "RECTANGLE: P=0; S=0");
}

TEST_CASE("Triangle calculates perimeter, area and vertex order invariance")
{
  sf::Vector2f vertex1(0.0f, 0.0f);
  sf::Vector2f vertex2(30.0f, 0.0f);
  sf::Vector2f vertex3(0.0f, 40.0f);

  Triangle triangleCcw(vertex1, vertex2, vertex3);
  Triangle triangleCw(vertex1, vertex3, vertex2);

  CHECK(triangleCcw.getName() == "TRIANGLE");
  CHECK(triangleCcw.getPerimeter() == Approx(120.0));
  CHECK(triangleCcw.getArea() == Approx(600.0));
  CHECK(triangleCcw.toString() == "TRIANGLE: P=120; S=600");

  CHECK(triangleCw.getPerimeter() == Approx(120.0));
  CHECK(triangleCw.getArea() == Approx(600.0));

  Triangle negativeCoords(
    sf::Vector2f(-10.0f, -10.0f),
    sf::Vector2f(20.0f, -10.0f),
    sf::Vector2f(5.0f, 10.0f));
  CHECK(negativeCoords.getArea() == Approx(300.0));
  CHECK(negativeCoords.getPerimeter() == Approx(80.0));
}

TEST_CASE("Triangle handles collinear and coincident degenerate cases")
{
  Triangle collinear(
    sf::Vector2f(100.0f, 100.0f),
    sf::Vector2f(200.0f, 200.0f),
    sf::Vector2f(150.0f, 150.0f));
  CHECK(collinear.getArea() == Approx(0.0));
  CHECK(collinear.getPerimeter() == Approx(282.8427).epsilon(EPSILON));
  CHECK(collinear.toString() == "TRIANGLE: P=283; S=0");

  Triangle coincident(
    sf::Vector2f(50.0f, 50.0f),
    sf::Vector2f(50.0f, 50.0f),
    sf::Vector2f(50.0f, 50.0f));
  CHECK(coincident.getPerimeter() == Approx(0.0));
  CHECK(coincident.getArea() == Approx(0.0));
  CHECK(coincident.toString() == "TRIANGLE: P=0; S=0");
}

TEST_CASE("ShapeController parses all shapes and handles edge cases")
{
  std::string inputData =
    "TRIANGLE: P1=0,0; P2=30,0; P3:0, 40\n"
    "RECTANGLE: P1=10,10; P2=20,30;\n"
    "CIRCLE: C=0,0; R=10\n"
    "\n"
    "INVALID LINE\n"
    "TRIANGLE: P1=100,100; P2=200,200; P3:150, 150\n"
    "CIRCLE: C=10,10; R=-5\n"
    "RECTANGLE: P1=10,10\n";

  std::istringstream inputStream(inputData);
  ShapeController controller;
  REQUIRE(controller.readShapes(inputStream));

  const auto& shapes = controller.getShapes();
  REQUIRE(shapes.size() == 4);

  std::ostringstream outputStream;
  REQUIRE(controller.writeShapesInfo(outputStream));

  std::string expectedOutput =
    "TRIANGLE: P=120; S=600\n"
    "RECTANGLE: P=60; S=200\n"
    "CIRCLE: P=63; S=314\n"
    "TRIANGLE: P=283; S=0\n";

  CHECK(outputStream.str() == expectedOutput);
}

TEST_CASE("ShapeController handles empty streams and missing files")
{
  std::istringstream emptyStream("");
  ShapeController emptyController;
  REQUIRE(emptyController.readShapes(emptyStream));
  CHECK(emptyController.getShapes().empty());

  std::ostringstream emptyOutput;
  REQUIRE(emptyController.writeShapesInfo(emptyOutput));
  CHECK(emptyOutput.str().empty());

  CHECK_FALSE(emptyController.readShapesFromFile("non_existent_input_123.txt"));
}

TEST_CASE("ShapeController reads and writes files round-trip")
{
  const std::string testInputPath = "temp_lab1_test_in.txt";
  const std::string testOutputPath = "temp_lab1_test_out.txt";

  {
    std::ofstream inputFile(testInputPath);
    inputFile << "CIRCLE: C=100,100; R=50\n";
    inputFile << "RECTANGLE: P1=0,0; P2=10,20\n";
  }

  ShapeController controller;
  REQUIRE(controller.readShapesFromFile(testInputPath));
  REQUIRE(controller.getShapes().size() == 2);
  REQUIRE(controller.writeShapesInfoToFile(testOutputPath));

  std::ifstream resultFile(testOutputPath);
  std::string line1;
  std::string line2;
  std::getline(resultFile, line1);
  std::getline(resultFile, line2);
  CHECK(line1 == "CIRCLE: P=314; S=7854");
  CHECK(line2 == "RECTANGLE: P=60; S=200");

  resultFile.close();
  std::remove(testInputPath.c_str());
  std::remove(testOutputPath.c_str());
}
