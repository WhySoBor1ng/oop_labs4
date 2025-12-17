#ifndef POINT_H
#define POINT_H

#include <iostream>
#include <cmath>


template <typename T>
concept Scalar = std::is_arithmetic_v<T>;

constexpr double eps = 1e-6;

template <Scalar T>
struct Point
{
    T x;
    T y;

    Point();
    Point(T x, T y);
    Point(const Point &other) = default;
    Point(Point &&other) noexcept = default;
    ~Point() noexcept = default;

    bool operator<(const Point &other) const;
    bool operator==(const Point &other) const;
    Point &operator=(const Point &other);

    template <Scalar U>
    friend std::istream &operator>>(std::istream &istream, Point<U> &point);

    template <Scalar U>
    friend std::ostream &operator<<(std::ostream &ostream, const Point<U> &point);
};

template <Scalar T>
Point<T>::Point() : x(0), y(0) {}

template <Scalar T>
Point<T>::Point(T x, T y) : x(x), y(y) {}

template <Scalar T>
std::istream &operator>>(std::istream &istream, Point<T> &point)
{
    if (!(istream >> point.x) || !(istream >> point.y))
    {
        throw std::invalid_argument("Invalid arguments for point");
    }

    return istream;
}

template <Scalar T>
std::ostream &operator<<(std::ostream &ostream, const Point<T> &point)
{
    return ostream << "(" << point.x << ", " << point.y << ")" << std::endl;
}

template <Scalar T>
bool Point<T>::operator<(const Point &other) const
{
    return (x - other.x < -eps) || (fabs(x - other.x) < eps && y - other.y < -eps);
}

template <Scalar T>
bool Point<T>::operator==(const Point &other) const
{
    return (fabs(x - other.x) < eps && fabs(y - other.y) < eps);
}

template <Scalar T>
Point<T> &Point<T>::operator=(const Point &other) = default;


#endif