#ifndef RECTANGLE_H
#define RECTANGLE_H

#include "Polygon.h"

// SFINAE
template <Scalar T>
class Rectangle : public Polygon<T>
{
public:
    Rectangle();
    Rectangle(std::initializer_list<Point<T>> points);
    Rectangle(const Rectangle &other) = default;
    Rectangle(Rectangle &&other) noexcept = default;
    ~Rectangle() noexcept override = default;

    Rectangle& operator=(const Rectangle& other) = default;
    Rectangle& operator=(Rectangle&& other) noexcept = default;
};

template <Scalar T>
Rectangle<T>::Rectangle() : Polygon<T>(4) {}

template <Scalar T>
Rectangle<T>::Rectangle(std::initializer_list<Point<T>> points) : Polygon<T>(points)
{
    if (points.size() != 4) {
        throw std::invalid_argument("Rectangle must have 4 points");
    }
}


#endif