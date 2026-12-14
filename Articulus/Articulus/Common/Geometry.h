#ifndef Geometry_h
#define Geometry_h

#include <cstddef>
#include <string>
#include <vector>

//! Basic 2D geometry types shared by the rasterizer, the fitters and the canvases.
//! All geometry in this project is computed in double precision.

struct Point2D
{
    double x;
    double y;
    Point2D() : x(0.0), y(0.0) {}
    Point2D(double px, double py) : x(px), y(py) {}
};

struct Circle
{
    Point2D center;
    double  radius;
    Circle() : radius(0.0) {}
    Circle(const Point2D& c, double r) : center(c), radius(r) {}
};

//! Ellipse with semi-axis A along direction 'rotation' (radians, measured from +X toward +Y)
//! and semi-axis B perpendicular to it. After fitting, A >= B.
struct Ellipse
{
    Point2D center;
    double  semiAxisA;
    double  semiAxisB;
    double  rotation;
    Ellipse() : semiAxisA(0.0), semiAxisB(0.0), rotation(0.0) {}
};

//! Outcome of a curve-fitting request.
enum FitStatus
{
    FIT_OK,
    FIT_TOO_FEW_POINTS,   //!< fewer points than the model needs
    FIT_COLLINEAR,        //!< all points lie (almost) on one line, no unique circle/ellipse
    FIT_UNSTABLE          //!< numerically singular, non-finite, or not a real circle/ellipse
};

//! Euclidean distance between two points.
double distanceBetween(const Point2D& a, const Point2D& b);

//! True when the points are collinear (or coincident) up to a relative tolerance.
//! Uses the eigenvalues of the 2x2 covariance matrix: lambdaMin <= tol * lambdaMax.
bool isNearlyCollinear(const std::vector<Point2D>& points);

//! Human readable message for a fit outcome.
//! \param shape     "circle" or "ellipse".
//! \param selected  Number of points supplied.
//! \param required  Minimum number of points the model needs.
std::string describeFitStatus(const char* shape, FitStatus status, std::size_t selected, std::size_t required);

#endif // Geometry_h
