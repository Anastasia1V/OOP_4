#pragma once

#include "figure.h"
#include <memory>
#include <vector>

template <Number T>
class Rhombus : public Figure<T>
{
public:
    using point_ptr = typename Figure<T>::point_ptr;
    Rhombus();
    Rhombus(T _d1, T _d2, Point<T> center);
    Rhombus(const Rhombus &object);
    Rhombus(Rhombus &&object) noexcept;
    ~Rhombus() override;
    std::shared_ptr<Figure<T>> clone() const override;
    Point<T> center() const override;
    std::ostream &print(std::ostream &os) const override;
    std::istream &read(std::istream &is) override;
    double area() const override;
    Rhombus &operator=(const Rhombus &object);
    Rhombus &operator=(Rhombus &&object) noexcept;
    Figure<T> &operator=(const Figure<T> &other) override;
    Figure<T> &operator=(Figure<T> &&other) override;
    bool equals(const Figure<T> &other) const override;
    const std::vector<point_ptr> &vertices() const noexcept;
    std::ostream &print_vertices(std::ostream &os) const override;
private:
    void create();
    std::vector<point_ptr> points;
    Point<T> point_center;
    T d1;
    T d2;
};
