#ifndef POLYGON_H
#define POLYGON_H

#include "Figure.h"
#include <vector>
#include <memory>
#include <algorithm>


template <Scalar T>
class Polygon : public Figure<T>
{
protected:
    Polygon() = default;
    Polygon(const Polygon& other) = default;
    Polygon(Polygon&& other) noexcept = default;
    explicit Polygon(size_t vertex_count);
    Polygon(std::initializer_list<Point<T>> points);

    Polygon& operator=(const Polygon& other) = default;
    Polygon& operator=(Polygon&& other) noexcept = default;

    std::vector<std::unique_ptr<Point<T>>> _points;

public:
    ~Polygon() noexcept override = default;

    explicit operator double() const override;
    bool operator==(const Polygon& other) const = default;

    Point<T> get_center() const override;

    template <Scalar U>
    friend std::istream &operator>>(std::istream &istream, Polygon<U> &object);

    template <Scalar U>
    friend std::ostream &operator<<(std::ostream &ostream, const Polygon<U> &object);
};

template <Scalar T>
Polygon<T>::Polygon(std::initializer_list<Point<T>> points) : _points(points.size())
{
    if (points.size() < 3)
    {
        throw std::invalid_argument("Polygon must have at least 3 points");
    }

    size_t i = 0;
    for (const auto& point : points)
    {
        _points[i++] = std::make_unique<Point<T>>(point.x, point.y);
    }
}

template <Scalar T>
Polygon<T>::Polygon(size_t vertex_count): _points(vertex_count)
{
    for (auto& point : _points)
    {
        point = std::make_unique<Point<T>>();
    }
}

template <Scalar T>
Polygon<T>::operator double() const
{
    double area = 0.0;
    for (size_t i = 0; i < _points.size(); ++i)
    {
        size_t j = (i + 1) % _points.size();
        area += _points[i]->x * _points[j]->y;
        area -= _points[j]->x * _points[i]->y;
    }
    area = std::abs(area) / 2.0;
    return area;
}

template <Scalar T>
std::istream &operator>>(std::istream &istream, Polygon<T> &object)
{
    Point<T> point;
    for (int i = 0; i < object._points.size(); i++)
    {
        istream >> point;
        object._points[i] = std::make_unique<Point<T>>(point);
    }

    return istream;
}

template <Scalar T>
std::ostream &operator<<(std::ostream &ostream, const Polygon<T> &object)
{
    for (int i = 0; i < object._points.size(); i++)
    {
        ostream << *object._points[i];
    }

    return ostream;
}

template <Scalar T>
Point<T> Polygon<T>::get_center() const
{
    T average_x = 0;
    T average_y = 0;

    for (size_t i = 0; i < _points.size(); i++)
    {
        average_x += _points[i]->x;
        average_y += _points[i]->y;
    }

    average_x /= _points.size();
    average_y /= _points.size();

    return {average_x, average_y};
}


#endif