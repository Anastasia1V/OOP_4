#pragma once

#include <concepts>
#include <cstddef>
#include <memory>
#include <ostream>
#include <istream>
#include <vector>

template <typename T>
concept Number = std::integral<T> || std::floating_point<T>;

template <Number T>
struct Point
{
    T x;
    T y;
    Point();
    Point(T _x, T _y);
};

template <Number T>
class Figure
{
public:
    using point_ptr = std::unique_ptr<Point<T>>;
    Figure() = default;
    virtual ~Figure() = default;
    virtual std::shared_ptr<Figure<T>> clone() const = 0;
    virtual Point<T> center() const = 0;
    virtual std::ostream &print(std::ostream &os) const = 0;
    virtual std::istream &read(std::istream &is) = 0;
    virtual double area() const = 0;
    virtual Figure<T> &operator=(const Figure<T> &other) = 0;
    virtual Figure<T> &operator=(Figure<T> &&object) = 0;
    virtual bool equals(const Figure<T> &other) const = 0;
    virtual std::ostream &print_vertices(std::ostream &os) const = 0;
    bool operator==(const Figure<T> &other) const;
    explicit operator double() const;
};

template <typename T>
bool is_equal(const T &a, const T &b, long double eps = 1e-6L);

template <Number T>
double polygon_area(const std::vector<std::unique_ptr<Point<T>>> &points);

template <Number T>
Point<T> polygon_center(const std::vector<std::unique_ptr<Point<T>>> &points);

template <Number T>
std::ostream &operator<<(std::ostream &os, const Figure<T> &fig);

template <Number T>
std::istream &operator>>(std::istream &is, Figure<T> &fig);

template <typename T>
class Array
{
public:
    Array();
    Array(std::size_t cap);
    Array(const Array &object);
    Array(Array &&object) noexcept;
    Array &operator=(const Array &object);
    Array &operator=(Array &&object) noexcept;
    ~Array();
    std::size_t size() const;
    std::size_t capacity() const;
    T &operator[](std::size_t index);
    const T &operator[](std::size_t index) const;
    void push_back(const T &object);
    void push_back(T &&object);
    void remove_at(std::size_t index);
private:
    std::size_t _size;
    std::size_t _cap;
    std::shared_ptr<T[]> _data;
};

template <Number T>
class FiguresList
{
public:
    using figure_ptr = std::shared_ptr<Figure<T>>;
    FiguresList();
    FiguresList(const FiguresList &object);
    FiguresList(FiguresList &&object) noexcept;
    ~FiguresList() noexcept;
    FiguresList &operator=(const FiguresList &object);
    FiguresList &operator=(FiguresList &&object) noexcept;
    void pushBack(const figure_ptr &fig);
    void pushBack(figure_ptr &&fig);
    void removeAt(std::size_t index);
    std::size_t size() const;
    figure_ptr get(std::size_t index) const;
    double totalArea() const;
    std::ostream &printAll(std::ostream &os) const;
    std::ostream &printCenters(std::ostream &os) const;
    std::ostream &printVertices(std::ostream &os) const;
    std::ostream &printAreas(std::ostream &os) const;
private:
    Array<figure_ptr> array;
};
