#ifndef TRAPEZOID_H
#define TRAPEZOID_H

#include "Polygon.h"

template <Scalar T>
class Trapezoid final : public Polygon<T>
{
public:
    Trapezoid();
    Trapezoid(std::initializer_list<Point<T>> points);
    Trapezoid(const Trapezoid &other) = default;
    Trapezoid(Trapezoid &&other) noexcept = default;
    ~Trapezoid() noexcept override = default;

    Trapezoid& operator=(const Trapezoid& other) = default;
    Trapezoid& operator=(Trapezoid&& other) noexcept = default;
};

template <Scalar T>
Trapezoid<T>::Trapezoid() : Polygon<T>(4) {}

template <Scalar T>
Trapezoid<T>::Trapezoid(std::initializer_list<Point<T>> points) : Polygon<T>(points)
{
    if (points.size() != 4) {
        throw std::invalid_argument("Trapezoid must have 4 points");
    }
}


#endif 
