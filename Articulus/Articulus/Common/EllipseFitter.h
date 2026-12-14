#ifndef EllipseFitter_h
#define EllipseFitter_h

#include <vector>
#include "Geometry.h"

struct EllipseFitResult
{
    FitStatus status;
    Ellipse   ellipse;  //!< valid only when status == FIT_OK
    EllipseFitResult() : status(FIT_UNSTABLE) {}
};

//! Direct least-squares ellipse fit (extra credit). Pure math: no drawing, no OpenGL.
//!
//! Conic: a x^2 + b xy + c y^2 + d x + e y + f = 0 with the ellipse constraint 4ac - b^2 = 1
//! (Fitzgibbon, Pilu, Fisher), solved with the numerically stable partitioned formulation of
//! Halir & Flusser:  reduce to the 3x3 matrix M = C1^-1 (S1 - S2 S3^-1 S2^T), whose eigenvector
//! satisfying 4ac - b^2 > 0 gives (a,b,c). The eigenvalues come from the closed-form roots of the
//! characteristic cubic; no iterative library is needed. The conic is then converted to
//! center / semi-axes / rotation.
class EllipseFitter
{
public:
    static const std::size_t kMinPoints = 5;
    static EllipseFitResult fit(const std::vector<Point2D>& points);
};

#endif // EllipseFitter_h
