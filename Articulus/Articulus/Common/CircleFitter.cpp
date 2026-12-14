#include "CircleFitter.h"
#include "LinearSolver.h"
#include <algorithm>
#include <cmath>

namespace {
// In normalized units (data scaled to ~[-1,1]) a larger radius means "practically a straight line".
const double kMaxNormalizedRadius = 1e4;
}

CircleFitResult CircleFitter::fit(const std::vector<Point2D>& points)
{
    CircleFitResult result;
    const std::size_t n = points.size();
    if (n < kMinPoints) {
        result.status = FIT_TOO_FEW_POINTS;
        return result;
    }
    if (isNearlyCollinear(points)) {   // also covers repeated/coincident points
        result.status = FIT_COLLINEAR;
        return result;
    }

    // Normalize: translate to the centroid, scale by the largest deviation.
    double meanX = 0.0, meanY = 0.0;
    for (std::size_t i = 0; i < n; ++i) {
        meanX += points[i].x;
        meanY += points[i].y;
    }
    meanX /= n;
    meanY /= n;
    double scale = 0.0;
    for (std::size_t i = 0; i < n; ++i) {
        scale = std::max(scale, std::max(std::fabs(points[i].x - meanX), std::fabs(points[i].y - meanY)));
    }
    if (!(scale > 0.0)) {
        result.status = FIT_COLLINEAR;
        return result;
    }

    // Accumulate the sums of the normal equations in one pass: O(n).
    double suu = 0, suv = 0, svv = 0, su = 0, sv = 0, suz = 0, svz = 0, sz = 0;
    for (std::size_t i = 0; i < n; ++i) {
        const double u = (points[i].x - meanX) / scale;
        const double v = (points[i].y - meanY) / scale;
        const double z = u * u + v * v;
        suu += u * u;  suv += u * v;  svv += v * v;
        su  += u;      sv  += v;
        suz += u * z;  svz += v * z;  sz += z;
    }

    // Normal equations  [suu suv su; suv svv sv; su sv n] [A B C]^T = -[suz svz sz]^T
    const double a[3][3] = { { suu, suv, su }, { suv, svv, sv }, { su, sv, static_cast<double>(n) } };
    const double b[3]    = { -suz, -svz, -sz };
    double abc[3];
    if (!solve3x3(a, b, abc)) {
        result.status = FIT_COLLINEAR;
        return result;
    }

    const double centerU = -0.5 * abc[0];
    const double centerV = -0.5 * abc[1];
    const double radiusSq = 0.25 * (abc[0] * abc[0] + abc[1] * abc[1]) - abc[2];
    if (!std::isfinite(centerU) || !std::isfinite(centerV) || !std::isfinite(radiusSq) || !(radiusSq > 0.0)) {
        result.status = FIT_UNSTABLE;
        return result;
    }
    const double radiusNorm = std::sqrt(radiusSq);
    if (radiusNorm > kMaxNormalizedRadius) {
        result.status = FIT_UNSTABLE;      // nearly collinear: radius explodes
        return result;
    }

    // Undo the normalization.
    result.circle = Circle(Point2D(centerU * scale + meanX, centerV * scale + meanY), radiusNorm * scale);
    result.status = FIT_OK;
    return result;
}
