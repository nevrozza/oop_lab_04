#include "figures/curves.h"
#include "figures/figure_array.h"
#include <gtest/gtest.h>
#include <numbers>
#include <sstream>
#include <stdexcept>
#include <type_traits>
#include <utility>

using namespace std;

constexpr double pi = numbers::pi;

TEST(Figures, AbstractBase) {
    EXPECT_TRUE(is_abstract_v<Figure>);
    EXPECT_TRUE(has_virtual_destructor_v<Figure>);
}

TEST(Figures, CircleMetric) {
    Circle c(2);
    EXPECT_NEAR(c.metric(), 4 * pi, 1e-6);
}

TEST(Figures, EllipseMetric) {
    Ellipse e(2, 3);
    EXPECT_NEAR(e.metric(), 6 * pi, 1e-6);
}

TEST(Figures, SectorMetric) {
    Sector s(2, pi / 2);
    EXPECT_NEAR(s.metric(), pi, 1e-6);
}

TEST(Figures, SpecificMethodsAndCorrectCast) {
    FigureArray figures;
    figures.add(Circle(2));
    figures.add(Ellipse(3, 3));
    figures.add(Ellipse(3, 4));
    figures.add(Sector(2, pi));

    const auto *c = dynamic_cast<const Circle *>(&figures[0]);
    const auto *e = dynamic_cast<const Ellipse *>(&figures[1]);
    const auto *e2 = dynamic_cast<const Ellipse *>(&figures[2]);
    const auto *s = dynamic_cast<const Sector *>(&figures[3]);
    ASSERT_NE(c, nullptr);
    ASSERT_NE(e, nullptr);
    ASSERT_NE(e2, nullptr);
    ASSERT_NE(s, nullptr);
    EXPECT_DOUBLE_EQ(c->radius(), 2);
    EXPECT_TRUE(e->isCircle());
    EXPECT_FALSE(e2->isCircle());
    EXPECT_TRUE(s->isSemicircle());
}

TEST(Figures, WrongCast) {
    Circle c;
    const Figure &f = c;
    EXPECT_EQ(dynamic_cast<const Ellipse *>(&f), nullptr);
}

TEST(Figures, CircleContainsPoint) {
    Circle c(2);
    EXPECT_TRUE(c.containsPoint({0, 0}));
    EXPECT_TRUE(c.containsPoint({0, 2}));
    EXPECT_FALSE(c.containsPoint({2, 2}));
}

TEST(Figures, EllipseContainsPoint) {
    Ellipse e(2, 3);
    EXPECT_TRUE(e.containsPoint({-2, 0}));
    EXPECT_TRUE(e.containsPoint({0, -3}));
    EXPECT_FALSE(e.containsPoint({2, 3}));
    EXPECT_FALSE(e.containsPoint({0, 4}));
}

TEST(Figures, SectorContainsPoint) {
    Sector s(2, pi / 2);
    EXPECT_TRUE(s.containsPoint({0, 0}));
    EXPECT_TRUE(s.containsPoint({2, 0}));
    EXPECT_TRUE(s.containsPoint({0, 2}));
    EXPECT_TRUE(s.containsPoint({1, 1}));
    EXPECT_FALSE(s.containsPoint({-1, 1}));
    EXPECT_FALSE(s.containsPoint({1, -1}));
    EXPECT_FALSE(s.containsPoint({2, 2}));
}

TEST(Figures, SectorWideAndFullAngle) {
    Sector s(2, 3 * pi / 2);
    EXPECT_TRUE(s.containsPoint({-1, -1}));
    EXPECT_FALSE(s.containsPoint({1, -1}));
    Sector full(2, 2 * pi);
    EXPECT_TRUE(full.containsPoint({1, -1}));
    EXPECT_FALSE(full.containsPoint({3, 0}));
}

TEST(Figures, EqualityAndConversion) {
    Circle c(2);
    Ellipse e(1, 4);
    Ellipse nearby(1, 4 + 1e-8);
    Sector s(2, pi);
    EXPECT_TRUE(c == e);
    EXPECT_TRUE(c == nearby);
    EXPECT_FALSE(c == s);
    EXPECT_NEAR(static_cast<double>(c), 4 * pi, 1e-6);
}

TEST(Figures, Output) {
    ostringstream out;
    out << Circle(2) << '\n' << Ellipse(2, 3) << '\n' << Sector(2, pi);
    EXPECT_NE(out.str().find("Circle: r=2"), string::npos);
    EXPECT_NE(out.str().find("Ellipse: a=2 b=3"), string::npos);
    EXPECT_NE(out.str().find("Sector: r=2 angle="), string::npos);
    EXPECT_NE(out.str().find("area="), string::npos);
}

TEST(Figures, Input) {
    Circle c;
    Ellipse e;
    Sector s;
    istringstream in("2 2 3 2 1.5");
    ASSERT_TRUE(in >> c >> e >> s);
    EXPECT_NEAR(c.metric(), 4 * pi, 1e-6);
    EXPECT_NEAR(e.metric(), 6 * pi, 1e-6);
    EXPECT_NEAR(s.metric(), 3, 1e-6);
}

TEST(Figures, OutputCanBeRead) {
    stringstream stream;
    stream << Circle(1.23456789012345) << '\n' << Ellipse(2.2, 3.3) << '\n'
           << Sector(2, 2 * pi);
    Circle c;
    Ellipse e;
    Sector s;
    ASSERT_TRUE(stream >> c >> e >> s);
    EXPECT_NEAR(c.metric(), Circle(1.23456789012345).metric(), 1e-6);
    EXPECT_NEAR(e.metric(), Ellipse(2.2, 3.3).metric(), 1e-6);
    EXPECT_NEAR(s.metric(), 4 * pi, 1e-6);
}

TEST(Figures, InvalidSizes) {
    EXPECT_THROW(Circle(0), invalid_argument);
    EXPECT_THROW(Circle(-1), invalid_argument);
    EXPECT_THROW(Ellipse(2, -1), invalid_argument);
    EXPECT_THROW(Ellipse(0, 1), invalid_argument);
    EXPECT_THROW(Sector(0, pi), invalid_argument);
    EXPECT_THROW(Sector(1, 0), invalid_argument);
    EXPECT_THROW(Sector(1, 3 * pi), invalid_argument);
}

TEST(Figures, InvalidInputDoesNotChangeFigure) {
    Circle c(2);
    Ellipse e(1, 2);
    Sector s(2, pi);
    istringstream a("-3"), b("3 bad"), d("1 10");
    EXPECT_FALSE(a >> c);
    EXPECT_FALSE(b >> e);
    EXPECT_FALSE(d >> s);
    EXPECT_NEAR(c.metric(), 4 * pi, 1e-6);
    EXPECT_NEAR(e.metric(), 2 * pi, 1e-6);
    EXPECT_NEAR(s.metric(), 2 * pi, 1e-6);
}

TEST(FigureArray, Empty) {
    FigureArray figures;
    EXPECT_EQ(figures.size(), 0);
    EXPECT_DOUBLE_EQ(figures.totalMetric(), 0);
    EXPECT_FALSE(figures.remove(0));
    EXPECT_THROW(figures[0], out_of_range);
}

TEST(FigureArray, AddRemoveAndTotal) {
    FigureArray figures;
    figures.add(Circle(2));
    figures.add(Ellipse(2, 3));
    figures.add(Sector(2, pi));
    EXPECT_EQ(figures.size(), 3);
    EXPECT_NEAR(figures.totalMetric(), 12 * pi, 1e-6);
    ASSERT_TRUE(figures.remove(1));
    EXPECT_EQ(figures.size(), 2);
    EXPECT_NE(dynamic_cast<const Sector *>(&figures[1]), nullptr);
    EXPECT_NEAR(figures.totalMetric(), 6 * pi, 1e-6);
}

TEST(FigureArray, CopyAndMove) {
    FigureArray a;
    a.add(Circle(2));
    a.add(Ellipse(2, 3));
    FigureArray b(a);
    EXPECT_NE(&a[0], &b[0]);
    ASSERT_TRUE(a.remove(0));
    EXPECT_EQ(b.size(), 2);

    FigureArray c;
    c.add(Sector());
    c = b;
    EXPECT_EQ(c.size(), 2);
    EXPECT_NE(&c[0], &b[0]);
    FigureArray d(std::move(c));
    EXPECT_EQ(c.size(), 0);
    EXPECT_EQ(d.size(), 2);
    c = std::move(d);
    EXPECT_EQ(d.size(), 0);
    EXPECT_NEAR(c.totalMetric(), 10 * pi, 1e-6);
}

class CountedCircle : public Circle {
public:
    explicit CountedCircle(int &destroyed) : destroyed_(destroyed) {}
    ~CountedCircle() override { ++destroyed_; }
    Figure *clone() const override { return new CountedCircle(*this); }

private:
    int &destroyed_;
};

TEST(FigureArray, DeletesThroughBasePointer) {
    int destroyed = 0;
    CountedCircle c(destroyed);
    {
        FigureArray figures;
        figures.add(c);
        figures.add(c);
        ASSERT_TRUE(figures.remove(0));
        EXPECT_EQ(destroyed, 1);
    }
    EXPECT_EQ(destroyed, 2);
}
