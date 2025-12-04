#include "rhombus.h"
#include <cmath>
#include <stdexcept>

template <Number T>
Rhombus<T>::Rhombus() : points(), point_center((T)0, (T)0), d1((T)1), d2((T)1)
{
    create();
}

template <Number T>
Rhombus<T>::Rhombus(T diag1, T diag2, Point<T> c) : points(), point_center(c), d1(diag1), d2(diag2)
{
    if (d1 <= (T)0 || d2 <= (T)0)
    {
        throw std::invalid_argument("diagonals <= 0");
    }
    create();
}

template <Number T>
Rhombus<T>::Rhombus(const Rhombus &object) : points(), point_center(object.point_center), d1(object.d1), d2(object.d2)
{
    for (const auto &p : object.points)
    {
        points.push_back(std::make_unique<Point<T>>(p->x, p->y));
    }
}

template <Number T>
Rhombus<T>::Rhombus(Rhombus &&object) noexcept : points(std::move(object.points)), point_center(object.point_center), d1(object.d1), d2(object.d2)
{
    object.d1 = 0;
    object.d2 = 0;
}

template <Number T>
Rhombus<T>::~Rhombus() = default;

template <Number T>
void Rhombus<T>::create()
{
    points.clear();
    auto right = std::make_unique<Point<T>>(point_center.x + d1 / (T)2, point_center.y);
    points.push_back(std::move(right));
    auto up = std::make_unique<Point<T>>(point_center.x, point_center.y + d2 / (T)2);
    points.push_back(std::move(up));
    auto left   = std::make_unique<Point<T>>(point_center.x - d1 / (T)2, point_center.y);
    points.push_back(std::move(left));
    auto down = std::make_unique<Point<T>>(point_center.x, point_center.y - d2 / (T)2);
    points.push_back(std::move(down));
}

template <Number T>
std::shared_ptr<Figure<T>> Rhombus<T>::clone() const
{
    return std::make_shared<Rhombus<T>>(*this);
}

template <Number T>
Point<T> Rhombus<T>::center() const
{
    return point_center;
}

template <Number T>
std::ostream &Rhombus<T>::print(std::ostream &os) const
{
    os << "вершины:";
    for (const auto &p : points)
    {
        os << " (" << p->x << ", " << p->y << ")";
    }
    os << "\n";
    os << "Ромб: центр = (" << point_center.x << ", " << point_center.y << "), d1 = " << d1 << ", d2 = " << d2 << "\n";
    return os;
}

template <Number T>
std::istream &Rhombus<T>::read(std::istream &is)
{
    T diag1;
    T diag2;
    T center_x;
    T center_y;
    is >> diag1 >> diag2 >> center_x >> center_y;
    if (!is)
    {
        throw std::runtime_error("Неверный ввод");
    }
    d1 = diag1;
    d2 = diag2;
    point_center.x = center_x;
    point_center.y = center_y;
    create();
    return is;
}

template <Number T>
double Rhombus<T>::area() const
{
    return (double)(((long double)d1 * (long double)d2) * 0.5L);
}

template <Number T>
Rhombus<T> &Rhombus<T>::operator=(const Rhombus &object)
{
    if (this != &object)
    {
        point_center = object.point_center;
        d1 = object.d1;
        d2 = object.d2;
        points.clear();
        for (const auto &p : object.points)
        {
            points.push_back(std::make_unique<Point<T>>(p->x, p->y));
        }
    }
    return *this;
}

template <Number T>
Rhombus<T> &Rhombus<T>::operator=(Rhombus &&object) noexcept
{
    if (this != &object)
    {
        points = std::move(object.points);
        point_center = object.point_center;
        d1 = object.d1;
        d2 = object.d2;
        object.d1 = 0;
        object.d2 = 0;
    }
    return *this;
}

template <Number T>
Figure<T> &Rhombus<T>::operator=(const Figure<T> &other)
{
    const Rhombus<T> *r = dynamic_cast<const Rhombus<T> *>(&other);
    if (!r)
    {
        throw std::invalid_argument("Нельзя присвоить объект другого типа");
    }
    *this = *r;
    return *this;
}

template <Number T>
Figure<T> &Rhombus<T>::operator=(Figure<T> &&other)
{
    Rhombus<T> *r = dynamic_cast<Rhombus<T> *>(&other);
    if (!r)
    {
        throw std::invalid_argument("Нельзя переместить объект другого типа");
    }
    *this = std::move(*r);
    return *this;
}

template <Number T>
bool Rhombus<T>::equals(const Figure<T> &other) const
{
    const Rhombus<T> *r = dynamic_cast<const Rhombus<T> *>(&other);
    if (!r)
    {
        return false;
    }
    if (!is_equal(d1, r->d1))
    {
        return false;
    }
    if (!is_equal(d2, r->d2))
    {
        return false;
    }
    if (!is_equal(point_center.x, r->point_center.x) || !is_equal(point_center.y, r->point_center.y))
    {
        return false;
    }
    if (points.size() != r->points.size())
    {
        return false;
    }
    for (std::size_t i = 0; i < points.size(); i++)
    {
        if (!is_equal(points[i]->x, r->points[i]->x) || !is_equal(points[i]->y, r->points[i]->y))
        {
            return false;
        }
    }
    return true;
}

template <Number T>
const std::vector<typename Rhombus<T>::point_ptr> &Rhombus<T>::vertices() const noexcept
{
    return points;
}

template <Number T>
std::ostream &Rhombus<T>::print_vertices(std::ostream &os) const
{
    for (const auto &p : points)
    {
        os << "(" << p->x << ", " << p->y << ") ";
    }
    return os;
}

template class Rhombus<double>;
