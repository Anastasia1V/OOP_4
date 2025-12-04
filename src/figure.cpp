#include "figure.h"
#include <cmath>
#include <stdexcept>
#include <type_traits>

template <Number T>
Point<T>::Point() : x((T)0), y((T)0)
{
}

template <Number T>
Point<T>::Point(T _x, T _y) : x(_x), y(_y)
{
}

template <Number T>
bool Figure<T>::operator==(const Figure<T> &other) const
{
    return equals(other);
}

template <Number T>
Figure<T>::operator double() const
{
    return area();
}

template <typename T>
bool is_equal(const T &a, const T &b, long double eps)
{
    if constexpr (std::is_floating_point_v<T>)
    {
        long double c = std::fabs((long double)a - (long double)b);
        return c <= eps;
    }
    else
    {
        return a == b;
    }
}

template <Number T>
double polygon_area(const std::vector<std::unique_ptr<Point<T>>> &points)
{
    std::size_t n = points.size();
    if (n < 3)
    {
        return 0.0;
    }
    long double sum = 0.0L;
    for (std::size_t i = 0; i < n; i++)
    {
        const auto &a = *points[i];
        const auto &b = *points[(i + 1) % n];
        sum += (long double)a.x * (long double)b.y - (long double)b.x * (long double)a.y;
    }
    return std::abs((double)(sum * 0.5L));
}

template <Number T>
Point<T> polygon_center(const std::vector<std::unique_ptr<Point<T>>> &points)
{
    std::size_t n = points.size();
    if (n == 0)
    {
        return Point<T>((T)0, (T)0);
    }
    long double center_x = 0.0L;
    long double center_y = 0.0L;
    long double total_mult = 0.0L;
    for (std::size_t i = 0; i < n; i++)
    {
        const auto &a = *points[i];
        const auto &b = *points[(i + 1) % n];
        long double vector_mult = (long double)a.x * (long double)b.y - (long double)b.x * (long double)a.y;
        center_x += (long double)(a.x + b.x) * vector_mult;
        center_y += (long double)(a.y + b.y) * vector_mult;
        total_mult += vector_mult;
    }
    if (total_mult == 0.0L)
    {
        return Point<T>(points[0]->x, points[0]->y);
    }
    long double rate = 1.0L / (3.0L * total_mult);
    return Point<T>((T)(center_x * rate), (T)(center_y * rate));
}

template <Number T>
std::ostream &operator<<(std::ostream &os, const Figure<T> &fig)
{
    return fig.print(os);
}

template <Number T>
std::istream &operator>>(std::istream &is, Figure<T> &fig)
{
    return fig.read(is);
}

template <typename T>
Array<T>::Array() : _size(0), _cap(0), _data(nullptr)
{
}

template <typename T>
Array<T>::Array(std::size_t cap) : _size(0), _cap(0), _data(nullptr)
{
    if (cap > 0)
    {
        _data = std::shared_ptr<T[]>(new T[cap]);
        _cap = cap;
    }
}

template <typename T>
Array<T>::Array(const Array &object) : _size(object._size), _cap(object._cap), _data(nullptr)
{
    if (_cap > 0)
    {
        _data = std::shared_ptr<T[]>(new T[_cap]);
        for (std::size_t i = 0; i < _size; i++)
        {
            _data[i] = object._data[i];
        }
    }
}

template <typename T>
Array<T>::Array(Array &&object) noexcept : _size(object._size), _cap(object._cap), _data(std::move(object._data))
{
    object._size = 0;
    object._cap = 0;
}

template <typename T>
Array<T> &Array<T>::operator=(const Array &object)
{
    if (this != &object)
    {
        _size = object._size;
        _cap = object._cap;
        if (_cap > 0)
        {
            _data = std::shared_ptr<T[]>(new T[_cap]);
            for (std::size_t i = 0; i < _size; i++)
            {
                _data[i] = object._data[i];
            }
        }
        else
        {
            _data = nullptr;
        }
    }
    return *this;
}

template <typename T>
Array<T> &Array<T>::operator=(Array &&object) noexcept
{
    if (this != &object)
    {
        _size = object._size;
        _cap = object._cap;
        _data = std::move(object._data);
        object._size = 0;
        object._cap = 0;
    }
    return *this;
}

template <typename T>
Array<T>::~Array()
{
}

template <typename T>
std::size_t Array<T>::size() const
{
    return _size;
}

template <typename T>
std::size_t Array<T>::capacity() const
{
    return _cap;
}

template <typename T>
T &Array<T>::operator[](std::size_t index)
{
    if (index >= _size)
    {
        throw std::out_of_range("index");
    }
    return _data[index];
}

template <typename T>
const T &Array<T>::operator[](std::size_t index) const
{
    if (index >= _size)
    {
        throw std::out_of_range("index");
    }
    return _data[index];
}

template <typename T>
void Array<T>::push_back(const T &object)
{
    if (_size + 1 > _cap)
    {
        std::size_t new_cap = 4;
        if (_cap != 0)
        {
            new_cap = _cap * 2;
        }
        std::shared_ptr<T[]> new_data(new T[new_cap]);
        for (std::size_t i = 0; i < _size; i++)
        {
            new_data[i] = std::move(_data[i]);
        }
        _data = new_data;
        _cap = new_cap;
    }
    _data[_size++] = object;
}

template <typename T>
void Array<T>::push_back(T &&object)
{
    if (_size + 1 > _cap)
    {
        std::size_t new_cap = 4;
        if (_cap != 0)
        {
            new_cap = _cap * 2;
        }
        std::shared_ptr<T[]> nd(new T[new_cap]);
        for (std::size_t i = 0; i < _size; i++)
        {
            nd[i] = std::move(_data[i]);
        }
        _data = nd;
        _cap = new_cap;
    }
    _data[_size++] = std::move(object);
}

template <typename T>
void Array<T>::remove_at(std::size_t index)
{
    if (index >= _size)
    {
        return;
    }
    for (std::size_t i = index + 1; i < _size; i++)
    {
        _data[i - 1] = std::move(_data[i]);
    }
    _size -= 1;
}

template <Number T>
FiguresList<T>::FiguresList() = default;

template <Number T>
FiguresList<T>::FiguresList(const FiguresList &object) : array(object.array)
{
}

template <Number T>
FiguresList<T>::FiguresList(FiguresList &&object) noexcept : array(std::move(object.array))
{
}

template <Number T>
FiguresList<T>::~FiguresList() noexcept = default;

template <Number T>
FiguresList<T> &FiguresList<T>::operator=(const FiguresList &object)
{
    if (this != &object)
    {
        array = object.array;
    }
    return *this;
}

template <Number T>
FiguresList<T> &FiguresList<T>::operator=(FiguresList &&object) noexcept
{
    if (this != &object)
    {
        array = std::move(object.array);
    }
    return *this;
}

template <Number T>
void FiguresList<T>::pushBack(const figure_ptr &fig)
{
    array.push_back(fig);
}

template <Number T>
void FiguresList<T>::pushBack(figure_ptr &&fig)
{
    array.push_back(std::move(fig));
}

template <Number T>
void FiguresList<T>::removeAt(std::size_t index)
{
    if (index >= array.size())
    {
        throw std::out_of_range("index");
    }
    array.remove_at(index);
}

template <Number T>
std::size_t FiguresList<T>::size() const
{
    return array.size();
}

template <Number T>
typename FiguresList<T>::figure_ptr FiguresList<T>::get(std::size_t index) const
{
    if (index >= array.size())
    {
        throw std::out_of_range("index");
    }
    return array[index];
}

template <Number T>
double FiguresList<T>::totalArea() const
{
    double total = 0.0;
    for (std::size_t i = 0; i < array.size(); i++)
    {
        total += array[i]->area();
    }
    return total;
}

template <Number T>
std::ostream &FiguresList<T>::printAll(std::ostream &os) const
{
    for (std::size_t i = 0; i < array.size(); i++)
    {
        os << "Фигура[" << i << "]\n";
        Point<T> p = array[i]->center();
        os << "центр = (" << p.x << ", " << p.y << ")\n";
        os << "площадь = " << array[i]->area() << "\n";
        array[i]->print(os);
        os << "\n";
    }
    return os;
}

template <Number T>
std::ostream &FiguresList<T>::printCenters(std::ostream &os) const
{
    for (std::size_t i = 0; i < array.size(); i++)
    {
        Point<T> p = array[i]->center();
        os << "Фигура[" << i << "] центр=(" << p.x << ", " << p.y << ")\n";
    }
    return os;
}

template <Number T>
std::ostream &FiguresList<T>::printVertices(std::ostream &os) const
{
    for (std::size_t i = 0; i < array.size(); i++)
    {
        os << "Фигура[" << i << "] вершины: ";
        array[i]->print_vertices(os);
        os << "\n";
    }
    return os;
}

template <Number T>
std::ostream &FiguresList<T>::printAreas(std::ostream &os) const
{
    for (std::size_t i = 0; i < array.size(); i++)
    {
        os << "Фигура[" << i << "] площадь = " << array[i]->area() << "\n";
    }
    return os;
}

template struct Point<double>;
template bool is_equal<double>(const double &, const double &, long double);
template double polygon_area<double>(const std::vector<std::unique_ptr<Point<double>>> &);
template Point<double> polygon_center<double>(const std::vector<std::unique_ptr<Point<double>>> &);
template std::ostream &operator<<<double>(std::ostream &os, const Figure<double> &fig);
template std::istream &operator>><double>(std::istream &is, Figure<double> &fig);
template class Array<std::shared_ptr<Figure<double>>>;
template class FiguresList<double>;
