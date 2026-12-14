#include "Geometry.h"
#include <cmath>
#include <sstream>

namespace {
// Relative eigenvalue ratio below which a point cloud is treated as a line.
const double kCollinearTolerance = 1e-9;
}

double distanceBetween(const Point2D& a, const Point2D& b)
{
    const double dx = a.x - b.x;
    const double dy = a.y - b.y;
    return std::sqrt(dx * dx + dy * dy);
}

bool isNearlyCollinear(const std::vector<Point2D>& points)
{
    if (points.size() < 2) {
        return true;
    }
    double meanX = 0.0, meanY = 0.0;
    for (std::size_t i = 0; i < points.size(); ++i) {
        meanX += points[i].x;
        meanY += points[i].y;
    }
    meanX /= points.size();
    meanY /= points.size();

    double sxx = 0.0, sxy = 0.0, syy = 0.0;
    for (std::size_t i = 0; i < points.size(); ++i) {
        const double dx = points[i].x - meanX;
        const double dy = points[i].y - meanY;
        sxx += dx * dx;
        sxy += dx * dy;
        syy += dy * dy;
    }
    // Closed-form eigenvalues of [[sxx, sxy], [sxy, syy]].
    const double halfTrace = 0.5 * (sxx + syy);
    const double radius = std::sqrt(0.25 * (sxx - syy) * (sxx - syy) + sxy * sxy);
    const double lambdaMax = halfTrace + radius;
    const double lambdaMin = halfTrace - radius;
    if (lambdaMax <= 0.0) {
        return true; // all points coincide
    }
    return lambdaMin <= kCollinearTolerance * lambdaMax;
}

std::string describeFitStatus(const char* shape, FitStatus status, std::size_t selected, std::size_t required)
{
    std::ostringstream out;
    switch (status) {
    case FIT_OK:
        out << "Best-fit " << shape << " computed from " << selected << " points";
        break;
    case FIT_TOO_FEW_POINTS:
        out << "Insufficient points: " << selected << " selected, at least " << required
            << " needed for a " << shape;
        break;
    case FIT_COLLINEAR:
        out << "Degenerate input: the selected points are collinear, no " << shape << " can be fitted";
        break;
    default:
        out << "Numerically unstable input: no valid " << shape << " found for these points";
        break;
    }
    return out.str();
}
