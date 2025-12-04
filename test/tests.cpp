#include <gtest/gtest.h>
#include <sstream>
#include <memory>
#include "polygon.h"
#include "rhombus.h"
#include "figure.h"

TEST(test_01, basic_test_set) {
    Pentagon<double> p(0.0, 0.0, 1.0);
    Point<double> c = p.center();
    EXPECT_NEAR(c.x, 0.0, 1e-9);
    EXPECT_NEAR(c.y, 0.0, 1e-9);
    EXPECT_EQ(p.vertices().size(), 5);
}

TEST(test_02, basic_test_set) {
    Hexagon<double> h(1.5, -2.5, 2.0);
    Point<double> c = h.center();
    EXPECT_NEAR(c.x, 1.5, 1e-9);
    EXPECT_NEAR(c.y, -2.5, 1e-9);
    EXPECT_EQ(h.vertices().size(), 6);
}

TEST(test_03, basic_test_set) {
    Rhombus<double> r(4.0, 2.0, Point<double>(1.0, 1.0));
    Point<double> c = r.center();
    EXPECT_NEAR(c.x, 1.0, 1e-9);
    EXPECT_NEAR(c.y, 1.0, 1e-9);
    EXPECT_EQ(r.vertices().size(), 4);
}

TEST(test_04, basic_test_set) {
    Rhombus<double> r(4.0, 2.0, Point<double>(0.0, 0.0));
    EXPECT_NEAR(r.area(), 4.0, 1e-9);
}

TEST(test_05, basic_test_set) {
    Rhombus<double> r1(4.0, 2.0, Point<double>(1.0, 1.0));
    auto r_clone = r1.clone();
    EXPECT_TRUE(r1.equals(*r_clone));
}

TEST(test_06, basic_test_set) {
    Rhombus<double> r1(4.0, 2.0, Point<double>(0.0, 0.0));
    Rhombus<double> r2 = r1;
    EXPECT_TRUE(r1.equals(r2));
    Rhombus<double> r3(1.0, 1.0, Point<double>(0.0, 0.0));
    r3 = r1;
    EXPECT_TRUE(r1.equals(r3));
    Rhombus<double> r4 = std::move(r3);
    EXPECT_EQ(r4.vertices().size(), 4);
    Rhombus<double> r5(1.0, 1.0, Point<double>(0.0, 0.0));
    r5 = std::move(r4);
    EXPECT_EQ(r5.vertices().size(), 4);
}
