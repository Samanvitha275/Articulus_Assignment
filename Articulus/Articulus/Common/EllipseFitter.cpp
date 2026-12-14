#include "EllipseFitter.h"
#include "LinearSolver.h"
#include <algorithm>
#include <cmath>

namespace {

const double kPi = 3.14159265358979323846;

// Real roots of  t^3 + p t^2 + q t + r = 0. Returns the number of roots written to out[].
int solveCubic(double p, double q, double r, double out[3])
{
    const double shift = p / 3.0;
    const double P = q - p * p / 3.0;
    const double Q = 2.0 * p * p * p / 27.0 - p * q / 3.0 + r;
    const double disc = Q * Q / 4.0 + P * P * P / 27.0;

    int count = 0;
    if (disc > 0.0 || P >= 0.0) {
        // One real root (Cardano).
        const double s = std::sqrt(std::max(disc, 0.0));
        out[count++] = std::cbrt(-Q / 2.0 + s) + std::cbrt(-Q / 2.0 - s) - shift;
    } else {
        // Three real roots (trigonometric form).
        const double m = 2.0 * std::sqrt(-P / 3.0);
        double arg = 3.0 * Q / (P * m);
        arg = std::max(-1.0, std::min(1.0, arg));
        const double phi = std::acos(arg) / 3.0;
        for (int k = 0; k < 3; ++k) {
            out[count++] = m * std::cos(phi - 2.0 * kPi * k / 3.0) - shift;
        }
    }
    // Polish with a few Newton steps to remove cancellation error.
    for (int i = 0; i < count; ++i) {
        for (int it = 0; it < 3; ++it) {
            const double x = out[i];
            const double f = ((x + p) * x + q) * x + r;
            const double df = (3.0 * x + 2.0 * p) * x + q;
            if (std::fabs(df) < 1e-300) {
                break;
            }
            out[i] = x - f / df;
        }
    }
    return count;
}

void cross(const double u[3], const double v[3], double out[3])
{
    out[0] = u[1] * v[2] - u[2] * v[1];
    out[1] = u[2] * v[0] - u[0] * v[2];
    out[2] = u[0] * v[1] - u[1] * v[0];
}

double norm(const double v[3])
{
    return std::sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

// Eigenvector of the 3x3 matrix m for eigenvalue lambda: the null vector of (m - lambda I),
// i.e. the cross product of the two most independent rows. Returns false if rank < 2.
bool eigenvector(const double m[3][3], double lambda, double vec[3])
{
    double rows[3][3];
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            rows[i][j] = m[i][j] - (i == j ? lambda : 0.0);
        }
    }
    double best[3] = { 0, 0, 0 };
    double bestNorm = 0.0;
    for (int i = 0; i < 3; ++i) {
        const int j = (i + 1) % 3;
        double c[3];
        cross(rows[i], rows[j], c);
        const double len = norm(c);
        if (len > bestNorm) {
            bestNorm = len;
            best[0] = c[0]; best[1] = c[1]; best[2] = c[2];
        }
    }
    if (bestNorm < 1e-14) {
        return false;
    }
    for (int i = 0; i < 3; ++i) {
        vec[i] = best[i] / bestNorm;
    }
    return true;
}

// Convert conic coefficients to center / semi-axes / rotation (in the fitting's own units).
bool conicToEllipse(const double k[6], Ellipse& out)
{
    const double a = k[0], b = k[1], c = k[2], d = k[3], e = k[4], f = k[5];
    const double det = 4.0 * a * c - b * b;
    if (!(det > 0.0)) {
        return false;
    }
    const double x0 = (b * e - 2.0 * c * d) / det;
    const double y0 = (b * d - 2.0 * a * e) / det;
    // Constant term after translating the conic to its center.
    const double fc = a * x0 * x0 + b * x0 * y0 + c * y0 * y0 + d * x0 + e * y0 + f;

    const double mid  = 0.5 * (a + c);
    const double rad  = std::sqrt(0.25 * (a - c) * (a - c) + 0.25 * b * b);
    const double lam1 = mid + rad;     // eigenvalue belonging to direction phi
    const double lam2 = mid - rad;     // eigenvalue belonging to direction phi + 90 degrees
    const double phi  = 0.5 * std::atan2(b, a - c);
    if (lam1 == 0.0 || lam2 == 0.0) {
        return false;
    }
    const double sq1 = -fc / lam1;
    const double sq2 = -fc / lam2;
    if (!(sq1 > 0.0) || !(sq2 > 0.0) || !std::isfinite(sq1) || !std::isfinite(sq2)) {
        return false;
    }
    double semiA = std::sqrt(sq1);
    double semiB = std::sqrt(sq2);
    double rotation = phi;
    if (semiA < semiB) {               // report the major axis as A
        std::swap(semiA, semiB);
        rotation += 0.5 * kPi;
    }
    out.center = Point2D(x0, y0);
    out.semiAxisA = semiA;
    out.semiAxisB = semiB;
    out.rotation = rotation;
    return true;
}

} // namespace

EllipseFitResult EllipseFitter::fit(const std::vector<Point2D>& points)
{
    EllipseFitResult result;
    const std::size_t n = points.size();
    if (n < kMinPoints) {
        result.status = FIT_TOO_FEW_POINTS;
        return result;
    }
    if (isNearlyCollinear(points)) {
        result.status = FIT_COLLINEAR;
        return result;
    }

    // Normalize for conditioning (translate to centroid, scale to ~[-1,1]).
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

    // Scatter matrices: D1 = [x^2 xy y^2], D2 = [x y 1];  S1 = D1'D1, S2 = D1'D2, S3 = D2'D2.
    double s1[3][3] = { { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } };
    double s2[3][3] = { { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } };
    double s3[3][3] = { { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } };
    for (std::size_t p = 0; p < n; ++p) {
        const double u = (points[p].x - meanX) / scale;
        const double v = (points[p].y - meanY) / scale;
        const double d1[3] = { u * u, u * v, v * v };
        const double d2[3] = { u, v, 1.0 };
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                s1[i][j] += d1[i] * d1[j];
                s2[i][j] += d1[i] * d2[j];
                s3[i][j] += d2[i] * d2[j];
            }
        }
    }

    // T = -S3^-1 S2'  (3x3), column i solves S3 * T[:,i] = -S2[i][:]'.
    double t[3][3];
    for (int i = 0; i < 3; ++i) {
        const double rhs[3] = { -s2[i][0], -s2[i][1], -s2[i][2] };
        double col[3];
        if (!solve3x3(s3, rhs, col)) {
            result.status = FIT_COLLINEAR;
            return result;
        }
        for (int j = 0; j < 3; ++j) {
            t[j][i] = col[j];
        }
    }

    // M = S1 + S2 T, then apply C1^-1 (the constraint matrix inverse): rows (m3/2, -m2, m1/2).
    double mm[3][3];
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            mm[i][j] = s1[i][j] + s2[i][0] * t[0][j] + s2[i][1] * t[1][j] + s2[i][2] * t[2][j];
        }
    }
    double m[3][3];
    for (int j = 0; j < 3; ++j) {
        m[0][j] = 0.5 * mm[2][j];
        m[1][j] = -mm[1][j];
        m[2][j] = 0.5 * mm[0][j];
    }

    // Eigenvalues from the characteristic polynomial  l^3 - tr l^2 + (sum of 2x2 minors) l - det.
    const double tr = m[0][0] + m[1][1] + m[2][2];
    const double minors = (m[0][0] * m[1][1] - m[0][1] * m[1][0])
                        + (m[0][0] * m[2][2] - m[0][2] * m[2][0])
                        + (m[1][1] * m[2][2] - m[1][2] * m[2][1]);
    const double det = m[0][0] * (m[1][1] * m[2][2] - m[1][2] * m[2][1])
                     - m[0][1] * (m[1][0] * m[2][2] - m[1][2] * m[2][0])
                     + m[0][2] * (m[1][0] * m[2][1] - m[1][1] * m[2][0]);
    double roots[3];
    const int rootCount = solveCubic(-tr, minors, -det, roots);

    // Pick the eigenvector that satisfies the ellipse condition 4ac - b^2 > 0.
    bool found = false;
    double a1[3] = { 0, 0, 0 };
    double bestScore = 0.0;
    for (int i = 0; i < rootCount; ++i) {
        double vec[3];
        if (!eigenvector(m, roots[i], vec)) {
            continue;
        }
        const double score = 4.0 * vec[0] * vec[2] - vec[1] * vec[1];   // |vec| = 1
        if (score > bestScore) {
            bestScore = score;
            a1[0] = vec[0]; a1[1] = vec[1]; a1[2] = vec[2];
            found = true;
        }
    }
    if (!found) {
        result.status = FIT_UNSTABLE;
        return result;
    }

    // Remaining conic coefficients: (d, e, f) = T * (a, b, c).
    double conic[6];
    conic[0] = a1[0]; conic[1] = a1[1]; conic[2] = a1[2];
    for (int i = 0; i < 3; ++i) {
        conic[3 + i] = t[i][0] * a1[0] + t[i][1] * a1[1] + t[i][2] * a1[2];
    }

    Ellipse normalized;
    if (!conicToEllipse(conic, normalized)) {
        result.status = FIT_UNSTABLE;
        return result;
    }

    // Undo the normalization (uniform scale + translation keeps the rotation unchanged).
    result.ellipse.center = Point2D(normalized.center.x * scale + meanX, normalized.center.y * scale + meanY);
    result.ellipse.semiAxisA = normalized.semiAxisA * scale;
    result.ellipse.semiAxisB = normalized.semiAxisB * scale;
    result.ellipse.rotation = normalized.rotation;
    if (!std::isfinite(result.ellipse.center.x) || !std::isfinite(result.ellipse.center.y)
        || !std::isfinite(result.ellipse.semiAxisA) || !std::isfinite(result.ellipse.semiAxisB)) {
        result.status = FIT_UNSTABLE;
        return result;
    }
    result.status = FIT_OK;
    return result;
}
