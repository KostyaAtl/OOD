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
#include <type_traits>
#include <vector>

#include "Application.h"
#include "Circle.h"
#include "CircleCreator.h"
#include "IShape.h"
#include "IShapeCreator.h"
#include "IShapeVisitor.h"
#include "Rectangle.h"
#include "RectangleCreator.h"
#include "ShapeController.h"
#include "ShapePrintVisitor.h"
#include "Triangle.h"
#include "TriangleCreator.h"
#include "catch.hpp"

namespace
{
const double EPSILON = 0.001;

class RecordingVisitor : public IShapeVisitor
{
public:
  void Visit(const Circle& circle) override
  {
    visitedOrder_.push_back("CIRCLE");
    ++circleCount_;
    lastRadius_ = circle.GetRadius();
  }

  void Visit(const Rectangle& rectangle) override
  {
    visitedOrder_.push_back("RECTANGLE");
    ++rectangleCount_;
    lastWidth_ = rectangle.GetWidth();
  }

  void Visit(const Triangle& triangle) override
  {
    visitedOrder_.push_back("TRIANGLE");
    ++triangleCount_;
    lastVertex2_ = triangle.GetVertex2();
  }

  const std::vector<std::string>& GetVisitedOrder() const
  {
    return visitedOrder_;
  }

  int GetCircleCount() const
  {
    return circleCount_;
  }

  int GetRectangleCount() const
  {
    return rectangleCount_;
  }

  int GetTriangleCount() const
  {
    return triangleCount_;
  }

  float GetLastRadius() const
  {
    return lastRadius_;
  }

  float GetLastWidth() const
  {
    return lastWidth_;
  }

  sf::Vector2f GetLastVertex2() const
  {
    return lastVertex2_;
  }

private:
  std::vector<std::string> visitedOrder_;
  int circleCount_ = 0;
  int rectangleCount_ = 0;
  int triangleCount_ = 0;
  float lastRadius_ = 0.0f;
  float lastWidth_ = 0.0f;
  sf::Vector2f lastVertex2_;
};
}

TEST_CASE("Double dispatch via Accept invokes concrete visitor overloads")
{
  std::vector<std::shared_ptr<IShape>> shapes;
  shapes.push_back(std::make_shared<Circle>(10.0f, 20.0f, 15.0f));
  shapes.push_back(std::make_shared<Rectangle>(0.0f, 0.0f, 40.0f, 25.0f));
  shapes.push_back(std::make_shared<Triangle>(
    sf::Vector2f(0.0f, 0.0f),
    sf::Vector2f(12.0f, 34.0f),
    sf::Vector2f(5.0f, 0.0f)));

  RecordingVisitor visitor;
  for (const auto& shape : shapes)
  {
    shape->Accept(visitor);
  }

  std::vector<std::string> expectedOrder = {"CIRCLE", "RECTANGLE", "TRIANGLE"};
  CHECK(visitor.GetVisitedOrder() == expectedOrder);
  CHECK(visitor.GetCircleCount() == 1);
  CHECK(visitor.GetRectangleCount() == 1);
  CHECK(visitor.GetTriangleCount() == 1);
  CHECK(visitor.GetLastRadius() == Approx(15.0f));
  CHECK(visitor.GetLastWidth() == Approx(40.0f));
  CHECK(visitor.GetLastVertex2().x == Approx(12.0f));
  CHECK(visitor.GetLastVertex2().y == Approx(34.0f));
}

TEST_CASE("ShapePrintVisitor formats normal and degenerate shapes")
{
  std::ostringstream circleStream;
  ShapePrintVisitor circlePrinter(circleStream);
  Circle normalCircle(100.0f, 100.0f, 50.0f);
  Circle zeroCircle(-25.0f, 40.0f, 0.0f);
  static_cast<const IShape&>(normalCircle).Accept(circlePrinter);
  static_cast<const IShape&>(zeroCircle).Accept(circlePrinter);
  CHECK(circleStream.str() == "CIRCLE: P=314; S=7854\nCIRCLE: P=0; S=0\n");

  std::ostringstream rectangleStream;
  ShapePrintVisitor rectanglePrinter(rectangleStream);
  Rectangle normalRect(200.0f, 200.0f, 300.0f, 300.0f);
  Rectangle reversedRect(300.0f, 400.0f, 100.0f, 150.0f);
  Rectangle zeroWidthRect(10.0f, 20.0f, 10.0f, 70.0f);
  static_cast<const IShape&>(normalRect).Accept(rectanglePrinter);
  static_cast<const IShape&>(reversedRect).Accept(rectanglePrinter);
  static_cast<const IShape&>(zeroWidthRect).Accept(rectanglePrinter);
  std::string expectedRectangles =
    "RECTANGLE: P=400; S=10000\n"
    "RECTANGLE: P=900; S=50000\n"
    "RECTANGLE: P=100; S=0\n";
  CHECK(rectangleStream.str() == expectedRectangles);

  std::ostringstream triangleStream;
  ShapePrintVisitor trianglePrinter(triangleStream);
  Triangle normalTriangle(
    sf::Vector2f(0.0f, 0.0f),
    sf::Vector2f(30.0f, 0.0f),
    sf::Vector2f(0.0f, 40.0f));
  Triangle collinearTriangle(
    sf::Vector2f(100.0f, 100.0f),
    sf::Vector2f(200.0f, 200.0f),
    sf::Vector2f(150.0f, 150.0f));
  static_cast<const IShape&>(normalTriangle).Accept(trianglePrinter);
  static_cast<const IShape&>(collinearTriangle).Accept(trianglePrinter);
  std::string expectedTriangles =
    "TRIANGLE: P=120; S=600\n"
    "TRIANGLE: P=283; S=0\n";
  CHECK(triangleStream.str() == expectedTriangles);
}

TEST_CASE("Creators implement Meyers Singleton and forbid copying or moving")
{
  CircleCreator& circleFirst = CircleCreator::GetInstance();
  CircleCreator& circleSecond = CircleCreator::GetInstance();
  CHECK(&circleFirst == &circleSecond);

  RectangleCreator& rectangleFirst = RectangleCreator::GetInstance();
  RectangleCreator& rectangleSecond = RectangleCreator::GetInstance();
  CHECK(&rectangleFirst == &rectangleSecond);

  TriangleCreator& triangleFirst = TriangleCreator::GetInstance();
  TriangleCreator& triangleSecond = TriangleCreator::GetInstance();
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
  IShapeCreator& creator = CircleCreator::GetInstance();

  auto circle = creator.CreateShape("C=100,100; R=50");
  REQUIRE(circle != nullptr);
  CHECK(circle->GetName() == "CIRCLE");
  CHECK(circle->GetPerimeter() == Approx(314.159265).epsilon(EPSILON));
  CHECK(circle->GetArea() == Approx(7853.98163).epsilon(EPSILON));

  std::ostringstream outputStream;
  ShapePrintVisitor printer(outputStream);
  circle->Accept(printer);
  CHECK(outputStream.str() == "CIRCLE: P=314; S=7854\n");

  auto zeroCircle = creator.CreateShape("C=-25,40; R=0");
  REQUIRE(zeroCircle != nullptr);
  std::ostringstream zeroStream;
  ShapePrintVisitor zeroPrinter(zeroStream);
  zeroCircle->Accept(zeroPrinter);
  CHECK(zeroStream.str() == "CIRCLE: P=0; S=0\n");

  CHECK(creator.CreateShape("C=10,10; R=-5") == nullptr);
  CHECK(creator.CreateShape("C=10,10") == nullptr);
  CHECK(creator.CreateShape("R=20") == nullptr);
  CHECK(creator.CreateShape("") == nullptr);
}

TEST_CASE("RectangleCreator creates Rectangle polymorphically")
{
  IShapeCreator& creator = RectangleCreator::GetInstance();

  auto rectangle = creator.CreateShape("P1=200,200; P2=300,300;");
  REQUIRE(rectangle != nullptr);
  CHECK(rectangle->GetName() == "RECTANGLE");
  CHECK(rectangle->GetPerimeter() == Approx(400.0));
  CHECK(rectangle->GetArea() == Approx(10000.0));

  std::ostringstream outputStream;
  ShapePrintVisitor printer(outputStream);
  rectangle->Accept(printer);
  CHECK(outputStream.str() == "RECTANGLE: P=400; S=10000\n");

  auto reversed = creator.CreateShape("P1=300,400; P2=100,150");
  REQUIRE(reversed != nullptr);
  CHECK(reversed->GetPerimeter() == Approx(900.0));
  CHECK(reversed->GetArea() == Approx(50000.0));

  CHECK(creator.CreateShape("P1=10,10") == nullptr);
  CHECK(creator.CreateShape("invalid") == nullptr);
}

TEST_CASE("TriangleCreator creates Triangle polymorphically")
{
  IShapeCreator& creator = TriangleCreator::GetInstance();

  auto triangle = creator.CreateShape("P1=0,0; P2=30,0; P3:0, 40");
  REQUIRE(triangle != nullptr);
  CHECK(triangle->GetName() == "TRIANGLE");
  CHECK(triangle->GetPerimeter() == Approx(120.0));
  CHECK(triangle->GetArea() == Approx(600.0));

  std::ostringstream outputStream;
  ShapePrintVisitor printer(outputStream);
  triangle->Accept(printer);
  CHECK(outputStream.str() == "TRIANGLE: P=120; S=600\n");

  auto collinear = creator.CreateShape("P1=100,100; P2=200,200; P3:150, 150");
  REQUIRE(collinear != nullptr);
  CHECK(collinear->GetArea() == Approx(0.0));

  std::ostringstream collinearStream;
  ShapePrintVisitor collinearPrinter(collinearStream);
  collinear->Accept(collinearPrinter);
  CHECK(collinearStream.str() == "TRIANGLE: P=283; S=0\n");

  CHECK(creator.CreateShape("P1=0,0; P2=10,10") == nullptr);
  CHECK(creator.CreateShape("") == nullptr);
}

TEST_CASE("Circle calculates geometry and rejects negative radius")
{
  Circle circle(100.0f, 100.0f, 50.0f);
  CHECK(circle.GetRadius() == Approx(50.0f));
  CHECK(circle.GetCenter().x == Approx(100.0f));
  CHECK(circle.GetCenter().y == Approx(100.0f));
  CHECK(circle.GetPerimeter() == Approx(314.159265).epsilon(EPSILON));
  CHECK(circle.GetArea() == Approx(7853.98163).epsilon(EPSILON));

  Circle zeroCircle(-10.0f, -20.0f, 0.0f);
  CHECK(zeroCircle.GetPerimeter() == Approx(0.0));
  CHECK(zeroCircle.GetArea() == Approx(0.0));

  CHECK_THROWS_AS(Circle(0.0f, 0.0f, -2.0f), std::invalid_argument);
}

TEST_CASE("Rectangle normalizes coordinates and handles degenerate cases")
{
  Rectangle reversed(300.0f, 400.0f, 100.0f, 150.0f);
  CHECK(reversed.GetLeftTop().x == Approx(100.0f));
  CHECK(reversed.GetLeftTop().y == Approx(150.0f));
  CHECK(reversed.GetWidth() == Approx(200.0f));
  CHECK(reversed.GetHeight() == Approx(250.0f));
  CHECK(reversed.GetPerimeter() == Approx(900.0));
  CHECK(reversed.GetArea() == Approx(50000.0));

  Rectangle zeroWidth(10.0f, 20.0f, 10.0f, 70.0f);
  CHECK(zeroWidth.GetPerimeter() == Approx(100.0));
  CHECK(zeroWidth.GetArea() == Approx(0.0));

  Rectangle singlePoint(15.0f, 25.0f, 15.0f, 25.0f);
  CHECK(singlePoint.GetPerimeter() == Approx(0.0));
  CHECK(singlePoint.GetArea() == Approx(0.0));
}

TEST_CASE("Triangle calculates area regardless of vertex winding order")
{
  sf::Vector2f vertex1(0.0f, 0.0f);
  sf::Vector2f vertex2(30.0f, 0.0f);
  sf::Vector2f vertex3(0.0f, 40.0f);

  Triangle triangleCcw(vertex1, vertex2, vertex3);
  Triangle triangleCw(vertex1, vertex3, vertex2);

  CHECK(triangleCcw.GetPerimeter() == Approx(120.0));
  CHECK(triangleCcw.GetArea() == Approx(600.0));
  CHECK(triangleCw.GetPerimeter() == Approx(120.0));
  CHECK(triangleCw.GetArea() == Approx(600.0));

  Triangle coincident(
    sf::Vector2f(50.0f, 50.0f),
    sf::Vector2f(50.0f, 50.0f),
    sf::Vector2f(50.0f, 50.0f));
  CHECK(coincident.GetPerimeter() == Approx(0.0));
  CHECK(coincident.GetArea() == Approx(0.0));
}

TEST_CASE("ShapeController delegates parsing and printing via Visitor")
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
  REQUIRE(controller.ReadShapes(inputStream));

  const auto& shapes = controller.GetShapes();
  REQUIRE(shapes.size() == 4);

  std::ostringstream outputStream;
  REQUIRE(controller.WriteShapesInfo(outputStream));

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
  REQUIRE(controller.ReadShapes(emptyStream));
  CHECK(controller.GetShapes().empty());

  CHECK_FALSE(controller.ReadShapesFromFile("missing_lab3_file_999.txt"));

  const std::string testInputPath = "temp_lab3_test_in.txt";
  const std::string testOutputPath = "temp_lab3_test_out.txt";

  {
    std::ofstream inputFile(testInputPath);
    inputFile << "CIRCLE: C=100,100; R=50\n";
    inputFile << "RECTANGLE: P1=0,0; P2=10,20\n";
  }

  REQUIRE(controller.ReadShapesFromFile(testInputPath));
  REQUIRE(controller.GetShapes().size() == 2);
  REQUIRE(controller.WriteShapesInfoToFile(testOutputPath));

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

TEST_CASE("Application runs headless flow and reports missing files")
{
  std::string programName = "Lab3.exe";
  std::string testInputPath = "temp_lab3_app_in.txt";
  std::string testOutputPath = "temp_lab3_app_out.txt";
  std::string missingInputPath = "missing_lab3_app_999.txt";
  std::string headlessFlag = "--headless";

  {
    std::ofstream inputFile(testInputPath);
    inputFile << "CIRCLE: C=0,0; R=10\n";
    inputFile << "RECTANGLE: P1=0,0; P2=10,20\n";
  }

  char* validArgs[] = {
    programName.data(),
    testInputPath.data(),
    testOutputPath.data(),
    headlessFlag.data()
  };
  Application application;
  CHECK(application.Run(4, validArgs) == 0);

  std::ifstream resultFile(testOutputPath);
  std::string line1;
  std::string line2;
  std::getline(resultFile, line1);
  std::getline(resultFile, line2);
  CHECK(line1 == "CIRCLE: P=63; S=314");
  CHECK(line2 == "RECTANGLE: P=60; S=200");
  resultFile.close();

  char* missingArgs[] = {
    programName.data(),
    missingInputPath.data(),
    testOutputPath.data(),
    headlessFlag.data()
  };
  CHECK(application.Run(4, missingArgs) == 1);

  std::remove(testInputPath.c_str());
  std::remove(testOutputPath.c_str());
}
