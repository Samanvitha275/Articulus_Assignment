#ifndef CircleFitter_h
#define CircleFitter_h

#include <vector>
#include "Geometry.h"

struct CircleFitResult
{
    FitStatus status;
    Circle    circle;   //!< valid only when status == FIT_OK
    CircleFitResult() : status(FIT_UNSTABLE) {}
};

//! Algebraic least-squares circle fit (Problem 2). Pure math: no drawing, no OpenGL.
//!
//! Circle:  x^2 + y^2 + A x + B y + C = 0   (center = (-A/2, -B/2), r^2 = (A^2+B^2)/4 - C).
//! Minimizing sum (x^2 + y^2 + A x + B y + C)^2 gives a 3x3 linear normal-equation system,
//! solved with Gaussian elimination and partial pivoting. Input is first translated to its
//! centroid and scaled to unit size so that the system is well conditioned.
class CircleFitter
{
public:
    static const std::size_t kMinPoints = 3;
    static CircleFitResult fit(const std::vector<Point2D>& points);
};

#endif // CircleFitter_h
