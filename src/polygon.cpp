#include "polygon.h"
#include <cmath>
#include <stdexcept>
#include <numbers>

template <Number T>
Polygon<T>::Polygon() : n(3), point_center((T)0, (T)0), radius((T)1), points()
{
    create();
}

template <Number T>
Polygon<T>::Polygon(int sides, T center_x, T center_y, T r) : n(sides), point_center(center_x, center_y), radius(r), points()
{
    if (n < 3)
    {
        throw std::invalid_argument("sides < 3");
    }
    if (r <= (T)0)
    {
        throw std::invalid_argument("radius <= 0");
    }
    create();
}

template <Number T>
Polygon<T>::Polygon(const Polygon &object) : n(object.n), point_center(object.point_center), radius(object.radius), points()
{
    for (const auto &p : object.points)
    {
        points.push_back(std::make_unique<Point<T>>(p->x, p->y));
    }
}

template <Number T>
Polygon<T>::Polygon(Polygon &&object) noexcept : n(object.n), point_center(object.point_center), radius(object.radius), points(std::move(object.points))
{
    object.n = 0;
}

template <Number T>
Polygon<T>::~Polygon() = default;

template <Number T>
void Polygon<T>::create()
{
    points.clear();
    if (n < 3)
    {
        n = 3;
    }
    long double first = 0.0L;
    for (int i = 0; i < n; i++)
    {
        long double radians = first + 2.0L * std::numbers::pi_v<long double> * (long double)i / (long double)n;
        long double x = (long double)point_center.x + (long double)radius * std::cos(radians);
        long double y = (long double)point_center.y + (long double)radius * std::sin(radians);
        points.push_back(std::make_unique<Point<T>>((T)x, (T)y));
    }
}

template <Number T>
std::shared_ptr<Figure<T>> Polygon<T>::clone() const
{
    return std::make_shared<Polygon<T>>(*this);
}

template <Number T>
Point<T> Polygon<T>::center() const
{
    return point_center;
}

template <Number T>
std::ostream &Polygon<T>::print(std::ostream &os) const
{
    os << "вершины:";
    for (const auto &p : points)
    {
        os << " (" << p->x << ", " << p->y << ")";
    }
    os << "\n";
    os << "Многоугольник n = " << n << ": центр = (" << point_center.x << ", " << point_center.y << "), радиус = " << radius << "\n";
    os << "\n";
    return os;
}

template <Number T>
std::istream &Polygon<T>::read(std::istream &is)
{
    T center_x;
    T center_y;
    T r;
    is >> center_x >> center_y >> r;
    if (!is)
    {
        throw std::runtime_error("Неверный ввод");
    }
    point_center.x = center_x;
    point_center.y = center_y;
    radius = r;
    create();
    return is;
}

template <Number T>
double Polygon<T>::area() const
{
    return polygon_area<T>(points);
}

template <Number T>
Polygon<T> &Polygon<T>::operator=(const Polygon &object)
{
    if (this != &object)
    {
        n = object.n;
        point_center = object.point_center;
        radius = object.radius;
        points.clear();
        for (const auto &p : object.points)
        {
            points.push_back(std::make_unique<Point<T>>(p->x, p->y));
        }
    }
    return *this;
}

template <Number T>
Polygon<T> &Polygon<T>::operator=(Polygon &&object) noexcept
{
    if (this != &object)
    {
        n = object.n;
        point_center = object.point_center;
        radius = object.radius;
        points = std::move(object.points);
        object.n = 0;
    }
    return *this;
}

template <Number T>
Figure<T> &Polygon<T>::operator=(const Figure<T> &other)
{
    const Polygon<T> *p = dynamic_cast<const Polygon<T> *>(&other);
    if (!p)
    {
        throw std::invalid_argument("Нельзя присвоить объект другого типа");
    }
    *this = *p;
    return *this;
}

template <Number T>
Figure<T> &Polygon<T>::operator=(Figure<T> &&other)
{
    Polygon<T> *p = dynamic_cast<Polygon<T> *>(&other);
    if (!p)
    {
        throw std::invalid_argument("Нельзя переместить объект другого типа");
    }
    *this = std::move(*p);
    return *this;
}

template <Number T>
bool Polygon<T>::equals(const Figure<T> &other) const
{
    const Polygon<T> *p = dynamic_cast<const Polygon<T> *>(&other);
    if (!p)
    {
        return false;
    }
    if (n != p->n)
    {
        return false;
    }
    if (!is_equal(radius, p->radius))
    {
        return false;
    }
    if (!is_equal(point_center.x, p->point_center.x) || !is_equal(point_center.y, p->point_center.y))
    {
        return false;
    }
    if (points.size() != p->points.size())
    {
        return false;
    }
    for (std::size_t i = 0; i < points.size(); i++)
    {
        if (!is_equal(points[i]->x, p->points[i]->x) || !is_equal(points[i]->y, p->points[i]->y))
        {
            return false;
        }
    }
    return true;
}

template <Number T>
const std::vector<typename Polygon<T>::point_ptr> &Polygon<T>::vertices() const noexcept
{
    return points;
}

template <Number T>
int Polygon<T>::sides() const noexcept
{
    return n;
}

template <Number T>
std::ostream &Polygon<T>::print_vertices(std::ostream &os) const
{
    for (const auto &p : points)
    {
        os << "(" << p->x << ", " << p->y << ") ";
    }
    return os;
}

template <Number T>
Pentagon<T>::Pentagon() : Polygon<T>(5, (T)0, (T)0, (T)1)
{
}

template <Number T>
Pentagon<T>::Pentagon(T center_x, T center_y, T r) : Polygon<T>(5, center_x, center_y, r)
{
}

template <Number T>
Hexagon<T>::Hexagon() : Polygon<T>(6, (T)0, (T)0, (T)1)
{
}

template <Number T>
Hexagon<T>::Hexagon(T center_x, T center_y, T r) : Polygon<T>(6, center_x, center_y, r)
{
}

template class Polygon<double>;
template class Pentagon<double>;
template class Hexagon<double>;
