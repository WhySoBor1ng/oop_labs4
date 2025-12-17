#ifndef FIGURE_H
#define FIGURE_H

#include "Point.h"


template <Scalar T>
class Figure
{
protected:
    Figure() = default;
public:
    virtual ~Figure() noexcept = default;

    virtual Point<T> get_center() const = 0;

    virtual explicit operator double() const = 0;
};

#endif