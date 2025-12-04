#pragma once

#include "figure.h"
#include <memory>
#include <vector>

template <Number T>
class Polygon : public Figure<T>
{
public:
    using point_ptr = typename Figure<T>::point_ptr;
    Polygon();
    Polygon(int sides_n, T center_x, T center_y, T r);
    Polygon(const Polygon &object);
    Polygon(Polygon &&object) noexcept;
    ~Polygon() override;
    std::shared_ptr<Figure<T>> clone() const override;
    Point<T> center() const override;
    std::ostream &print(std::ostream &os) const override;
    std::istream &read(std::istream &is) override;
    double area() const override;
    Polygon &operator=(const Polygon &object);
    Polygon &operator=(Polygon &&object) noexcept;
    Figure<T> &operator=(const Figure<T> &other) override;
    Figure<T> &operator=(Figure<T> &&other) override;
    bool equals(const Figure<T> &other) const override;
    const std::vector<point_ptr> &vertices() const noexcept;
    int sides() const noexcept;
    std::ostream &print_vertices(std::ostream &os) const override;
protected:
    void create();
private:
    int n;
    Point<T> point_center;
    T radius;
    std::vector<point_ptr> points;
};

template <Number T>
class Pentagon : public Polygon<T>
{
public:
    Pentagon();
    Pentagon(T center_x, T center_y, T r);
};

template <Number T>
class Hexagon : public Polygon<T>
{
public:
    Hexagon();
    Hexagon(T center_x, T center_y, T r);
};
