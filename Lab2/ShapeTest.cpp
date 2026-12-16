#define WIN32_LEAN_AND_MEAN
#define NOGDI
#define CATCH_CONFIG_MAIN

#include <cmath>
#include <cstdio>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <type_traits>

#include "Circle.h"
#include "CircleCreator.h"
#include "IShapeCreator.h"
#include "Rectangle.h"
#include "RectangleCreator.h"
#include "ShapeController.h"
#include "Triangle.h"
#include "TriangleCreator.h"
#include "catch.hpp"

namespace
{
const double EPSILON = 0.001;
}

TEST_CASE("Creators implement Meyers Singleton and forbid copying or moving")
{
  CircleCreator& circleFirst = CircleCreator::getInstance();
  CircleCreator& circleSecond = CircleCreator::getInstance();
  CHECK(&circleFirst == &circleSecond);

  RectangleCreator& rectangleFirst = RectangleCreator::getInstance();
  RectangleCreator& rectangleSecond = RectangleCreator::getInstance();
  CHECK(&rectangleFirst == &rectangleSecond);

  TriangleCreator& triangleFirst = TriangleCreator::getInstance();
  TriangleCreator& triangleSecond = TriangleCreator::getInstance();
  CHECK(&triangleFirst == &triangleSecond);

  CHECK_FALSE(std::is_default_constructible<CircleCreator>::value);
  CHECK_FALSE(std::is_copy_constructible<CircleCreator>::value);
  CHECK_FALSE(std::is_copy_assignable<CircleCreator>::value);
  CHECK_FALSE(std::is_move_constructible<CircleCreator>::value);
  CHECK_FALSE(std::is_move_assignable<CircleCreator>::value);

  CHECK_FALSE(std::is_default_constructible<RectangleCreator>::value);
  CHECK_FALSE(std::is_copy_constructible<RectangleCreator>::value);
  CHECK_FALSE(std::is_copy_assignable<RectangleCreator>::value);
  CHECK_FALSE(std::is_move_constructible<RectangleCreator>::value);
  CHECK_FALSE(std::is_move_assignable<RectangleCreator>::value);

  CHECK_FALSE(std::is_default_constructible<TriangleCreator>::value);
  CHECK_FALSE(std::is_copy_constructible<TriangleCreator>::value);
  CHECK_FALSE(std::is_copy_assignable<TriangleCreator>::value);
  CHECK_FALSE(std::is_move_constructible<TriangleCreator>::value);
  CHECK_FALSE(std::is_move_assignable<TriangleCreator>::value);
}

TEST_CASE("CircleCreator creates Circle polymorphically via IShapeCreator")
{
  IShapeCreator& creator = CircleCreator::getInstance();

  auto circle = creator.createShape("C=100,100; R=50");
  REQUIRE(circle != nullptr);
  CHECK(circle->getName() == "CIRCLE");
  CHECK(circle->getPerimeter() == Approx(314.159265).epsilon(EPSILON));
  CHECK(circle->getArea() == Approx(7853.98163).epsilon(EPSILON));
  CHECK(circle->toString() == "CIRCLE: P=314; S=7854");

  auto zeroCircle = creator.createShape("C=-25,40; R=0");
  REQUIRE(zeroCircle != nullptr);
  CHECK(zeroCircle->toString() == "CIRCLE: P=0; S=0");

  CHECK(creator.createShape("C=10,10; R=-5") == nullptr);
  CHECK(creator.createShape("C=10,10") == nullptr);
  CHECK(creator.createShape("R=20") == nullptr);
  CHECK(creator.createShape("") == nullptr);
}

TEST_CASE("RectangleCreator creates Rectangle polymorphically")
{
  IShapeCreator& creator = RectangleCreator::getInstance();

  auto rectangle = creator.createShape("P1=200,200; P2=300,300;");
  REQUIRE(rectangle != nullptr);
  CHECK(rectangle->getName() == "RECTANGLE");
  CHECK(rectangle->getPerimeter() == Approx(400.0));
  CHECK(rectangle->getArea() == Approx(10000.0));
  CHECK(rectangle->toString() == "RECTANGLE: P=400; S=10000");

  auto reversed = creator.createShape("P1=300,400; P2=100,150");
  REQUIRE(reversed != nullptr);
  CHECK(reversed->getPerimeter() == Approx(900.0));
  CHECK(reversed->getArea() == Approx(50000.0));

  CHECK(creator.createShape("P1=10,10") == nullptr);
  CHECK(creator.createShape("invalid") == nullptr);
}

TEST_CASE("TriangleCreator creates Triangle polymorphically")
{
  IShapeCreator& creator = TriangleCreator::getInstance();

  auto triangle = creator.createShape("P1=0,0; P2=30,0; P3:0, 40");
  REQUIRE(triangle != nullptr);
  CHECK(triangle->getName() == "TRIANGLE");
  CHECK(triangle->getPerimeter() == Approx(120.0));
  CHECK(triangle->getArea() == Approx(600.0));
  CHECK(triangle->toString() == "TRIANGLE: P=120; S=600");

  auto collinear = creator.createShape("P1=100,100; P2=200,200; P3:150, 150");
  REQUIRE(collinear != nullptr);
  CHECK(collinear->getArea() == Approx(0.0));
  CHECK(collinear->toString() == "TRIANGLE: P=283; S=0");

  CHECK(creator.createShape("P1=0,0; P2=10,10") == nullptr);
  CHECK(creator.createShape("") == nullptr);
}

TEST_CASE("Circle calculates geometry and rejects negative radius")
{
  Circle circle(100.0f, 100.0f, 50.0f);
  CHECK(circle.getRadius() == Approx(50.0f));
  CHECK(circle.getCenter().x == Approx(100.0f));
  CHECK(circle.getCenter().y == Approx(100.0f));
  CHECK(circle.getPerimeter() == Approx(314.159265).epsilon(EPSILON));
  CHECK(circle.getArea() == Approx(7853.98163).epsilon(EPSILON));

  Circle zeroCircle(-10.0f, -20.0f, 0.0f);
  CHECK(zeroCircle.getPerimeter() == Approx(0.0));
  CHECK(zeroCircle.getArea() == Approx(0.0));

  CHECK_THROWS_AS(Circle(0.0f, 0.0f, -2.0f), std::invalid_argument);
}

TEST_CASE("Rectangle normalizes coordinates and handles degenerate cases")
{
  Rectangle reversed(300.0f, 400.0f, 100.0f, 150.0f);
  CHECK(reversed.getLeftTop().x == Approx(100.0f));
  CHECK(reversed.getLeftTop().y == Approx(150.0f));
  CHECK(reversed.getWidth() == Approx(200.0f));
  CHECK(reversed.getHeight() == Approx(250.0f));
  CHECK(reversed.getPerimeter() == Approx(900.0));
  CHECK(reversed.getArea() == Approx(50000.0));

  Rectangle zeroWidth(10.0f, 20.0f, 10.0f, 70.0f);
  CHECK(zeroWidth.getPerimeter() == Approx(100.0));
  CHECK(zeroWidth.getArea() == Approx(0.0));

  Rectangle singlePoint(15.0f, 25.0f, 15.0f, 25.0f);
  CHECK(singlePoint.getPerimeter() == Approx(0.0));
  CHECK(singlePoint.getArea() == Approx(0.0));
}

TEST_CASE("Triangle calculates area regardless of vertex winding order")
{
  sf::Vector2f vertex1(0.0f, 0.0f);
  sf::Vector2f vertex2(30.0f, 0.0f);
  sf::Vector2f vertex3(0.0f, 40.0f);

  Triangle triangleCcw(vertex1, vertex2, vertex3);
  Triangle triangleCw(vertex1, vertex3, vertex2);

  CHECK(triangleCcw.getPerimeter() == Approx(120.0));
  CHECK(triangleCcw.getArea() == Approx(600.0));
  CHECK(triangleCw.getPerimeter() == Approx(120.0));
  CHECK(triangleCw.getArea() == Approx(600.0));

  Triangle coincident(
    sf::Vector2f(50.0f, 50.0f),
    sf::Vector2f(50.0f, 50.0f),
    sf::Vector2f(50.0f, 50.0f));
  CHECK(coincident.getPerimeter() == Approx(0.0));
  CHECK(coincident.getArea() == Approx(0.0));
}

TEST_CASE("ShapeController delegates parsing to singleton creators")
{
  std::string inputData =
    "CIRCLE: C=0,0; R=10\n"
    "RECTANGLE: P1=10,10; P2=20,30;\n"
    "TRIANGLE: P1=0,0; P2=30,0; P3:0, 40\n"
    "\n"
    "UNKNOWN: A=1,2\n"
    "CIRCLE: C=5,5; R=-3\n"
    "TRIANGLE: P1=100,100; P2=200,200; P3:150, 150\n";

  std::istringstream inputStream(inputData);
  ShapeController controller;
  REQUIRE(controller.readShapes(inputStream));

  const auto& shapes = controller.getShapes();
  REQUIRE(shapes.size() == 4);

  std::ostringstream outputStream;
  REQUIRE(controller.writeShapesInfo(outputStream));

  std::string expectedOutput =
    "CIRCLE: P=63; S=314\n"
    "RECTANGLE: P=60; S=200\n"
    "TRIANGLE: P=120; S=600\n"
    "TRIANGLE: P=283; S=0\n";

  CHECK(outputStream.str() == expectedOutput);
}

TEST_CASE("ShapeController handles empty streams, missing files and round-trip")
{
  ShapeController controller;
  std::istringstream emptyStream("");
  REQUIRE(controller.readShapes(emptyStream));
  CHECK(controller.getShapes().empty());

  CHECK_FALSE(controller.readShapesFromFile("missing_lab2_file_999.txt"));

  const std::string testInputPath = "temp_lab2_test_in.txt";
  const std::string testOutputPath = "temp_lab2_test_out.txt";

  {
    std::ofstream inputFile(testInputPath);
    inputFile << "CIRCLE: C=100,100; R=50\n";
    inputFile << "RECTANGLE: P1=0,0; P2=10,20\n";
  }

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
