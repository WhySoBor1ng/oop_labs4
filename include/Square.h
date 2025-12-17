#ifndef SQUARE_H
#define SQUARE_H

#include "Rectangle.h"


template <Scalar T>
class Square final : public Rectangle<T>
{
public:
    Square();
    Square(std::initializer_list<Point<T>> points);
    Square(const Square &other) = default;
    Square(Square &&other) noexcept = default;
    ~Square() noexcept override = default;

    Square &operator=(const Square &other) = default;
    Square &operator=(Square &&other) noexcept = default;
};

template <Scalar T>
Square<T>::Square() : Rectangle<T>() {}

template <Scalar T>
Square<T>::Square(std::initializer_list<Point<T>> points) : Rectangle<T>(points)
{
    if (points.size() != 4) {
        throw std::invalid_argument("Square must have 4 points");
    }
}


#endif
