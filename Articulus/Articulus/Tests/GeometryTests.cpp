// Console tests for the pure-math modules (no OpenGL needed).
#include "../Common/CircleFitter.h"
#include "../Common/EllipseFitter.h"
#include "../Common/CircleRasterizer.h"
#include <cmath>
#include <cstdio>

static int failures = 0;
#define CHECK(cond, msg) do { if (!(cond)) { ++failures; std::printf("FAIL: %s\n", msg); } else { std::printf("pass: %s\n", msg); } } while (0)

static bool near(double a, double b, double tol) { return std::fabs(a - b) <= tol; }

int main()
{
    const double pi = 3.14159265358979323846;
    // ---- circle fitter
    std::vector<Point2D> pts;
    for (int i = 0; i < 12; ++i) pts.push_back(Point2D(9.5 + 6 * std::cos(i * pi / 6), 8.0 + 6 * std::sin(i * pi / 6)));
    CircleFitResult c = CircleFitter::fit(pts);
    CHECK(c.status == FIT_OK && near(c.circle.center.x, 9.5, 1e-9) && near(c.circle.center.y, 8.0, 1e-9) && near(c.circle.radius, 6, 1e-9), "circle: exact points");

    std::vector<Point2D> few;
    CHECK(CircleFitter::fit(few).status == FIT_TOO_FEW_POINTS, "circle: 0 points");
    few.push_back(Point2D(1, 1));
    CHECK(CircleFitter::fit(few).status == FIT_TOO_FEW_POINTS, "circle: 1 point");
    few.push_back(Point2D(3, 4));
    CHECK(CircleFitter::fit(few).status == FIT_TOO_FEW_POINTS, "circle: 2 points");
    few.push_back(Point2D(5, 7));
    CHECK(CircleFitter::fit(few).status == FIT_COLLINEAR, "circle: 3 collinear (diagonal-ish)");
    std::vector<Point2D> rep(5, Point2D(4, 4));
    CHECK(CircleFitter::fit(rep).status == FIT_COLLINEAR, "circle: repeated points");
    std::vector<Point2D> line;
    for (int i = 0; i < 20; ++i) line.push_back(Point2D(i, 3));
    CHECK(CircleFitter::fit(line).status == FIT_COLLINEAR, "circle: 20 collinear");
    std::vector<Point2D> nearLine;
    for (int i = 0; i < 20; ++i) nearLine.push_back(Point2D(i, 3));
    nearLine.push_back(Point2D(10, 3.0000001));
    CHECK(CircleFitter::fit(nearLine).status != FIT_OK, "circle: nearly collinear rejected");
    std::vector<Point2D> three; three.push_back(Point2D(0, 0)); three.push_back(Point2D(4, 0)); three.push_back(Point2D(0, 3));
    c = CircleFitter::fit(three);
    CHECK(c.status == FIT_OK && near(c.circle.radius, 2.5, 1e-9), "circle: 3-4-5 triangle circumcircle");

    // ---- ellipse fitter
    const double cx = 9.0, cy = 10.0, A = 7.0, B = 3.0, rot = 0.6;
    std::vector<Point2D> ep;
    for (int i = 0; i < 10; ++i) {
        const double t = i * 2 * pi / 10;
        ep.push_back(Point2D(cx + A * std::cos(t) * std::cos(rot) - B * std::sin(t) * std::sin(rot),
                             cy + A * std::cos(t) * std::sin(rot) + B * std::sin(t) * std::cos(rot)));
    }
    EllipseFitResult e = EllipseFitter::fit(ep);
    CHECK(e.status == FIT_OK && near(e.ellipse.center.x, cx, 1e-7) && near(e.ellipse.center.y, cy, 1e-7)
          && near(e.ellipse.semiAxisA, A, 1e-7) && near(e.ellipse.semiAxisB, B, 1e-7)
          && near(std::fmod(e.ellipse.rotation - rot + 10 * pi, pi), 0.0, 1e-7), "ellipse: rotated");
    std::printf("   got c=(%.4f,%.4f) A=%.4f B=%.4f rot=%.4f\n", e.ellipse.center.x, e.ellipse.center.y, e.ellipse.semiAxisA, e.ellipse.semiAxisB, e.ellipse.rotation);
    // horizontal / vertical / nearly circular
    for (int variant = 0; variant < 3; ++variant) {
        double a = variant == 0 ? 8 : (variant == 1 ? 2 : 5.0), b = variant == 0 ? 3 : (variant == 1 ? 7 : 4.9), r = 0.0;
        std::vector<Point2D> q;
        for (int i = 0; i < 8; ++i) { double t = i * 2 * pi / 8 + 0.1; q.push_back(Point2D(10 + a * std::cos(t), 9 + b * std::sin(t))); }
        EllipseFitResult f = EllipseFitter::fit(q); (void)r;
        const double major = a > b ? a : b, minor = a > b ? b : a;
        CHECK(f.status == FIT_OK && near(f.ellipse.semiAxisA, major, 1e-6) && near(f.ellipse.semiAxisB, minor, 1e-6), variant == 0 ? "ellipse: horizontal" : (variant == 1 ? "ellipse: vertical" : "ellipse: nearly circular"));
    }
    std::vector<Point2D> fourPts(ep.begin(), ep.begin() + 4);
    CHECK(EllipseFitter::fit(fourPts).status == FIT_TOO_FEW_POINTS, "ellipse: 4 points");
    CHECK(EllipseFitter::fit(line).status == FIT_COLLINEAR, "ellipse: collinear");
    // Hyperbola-like / parabola-like (points on y=x^2 cannot be an ellipse well; just must not crash)
    std::vector<Point2D> parab; for (int i = -3; i <= 3; ++i) parab.push_back(Point2D(10 + i, 2 + i * i));
    EllipseFitResult pf = EllipseFitter::fit(parab);
    std::printf("   parabola-ish points -> status %d (any non-crash accepted)\n", pf.status);

    // ---- rasterizer
    struct Case { double cx, cy, r; } cases[] = { {9.5, 9.5, 6.0}, {3.3, 12.7, 2.2}, {9.5, 9.5, 14.0}, {0.0, 0.0, 8.0}, {-4.0, 25.0, 15.0}, {9.5, 9.5, 0.3} };
    for (size_t k = 0; k < sizeof(cases) / sizeof(cases[0]); ++k) {
        RasterResult rr = CircleRasterizer::rasterize(Circle(Point2D(cases[k].cx, cases[k].cy), cases[k].r), 20);
        double maxErr = 0;
        for (size_t i = 0; i < rr.points.size(); ++i) {
            double d = std::sqrt(std::pow(rr.points[i].col - cases[k].cx, 2) + std::pow(rr.points[i].row - cases[k].cy, 2));
            maxErr = std::fmax(maxErr, std::fabs(d - cases[k].r));
        }
        std::printf("   circle(%.1f,%.1f r=%.1f): %zu points, max radial err %.3f, inner %.3f outer %.3f\n", cases[k].cx, cases[k].cy, cases[k].r, rr.points.size(), maxErr, rr.innerRadius, rr.outerRadius);
        CHECK(maxErr <= 0.5 + 1e-9, "rasterizer: radial error <= 0.5 grid units");
    }
    CHECK(CircleRasterizer::rasterize(Circle(Point2D(5, 5), 0.0), 20).points.empty(), "rasterizer: zero radius -> empty, no crash");
    CHECK(!CircleRasterizer::rasterize(Circle(Point2D(100, 100), 3.0), 20).hasBounds, "rasterizer: circle outside grid -> empty");

    std::printf("\n%s (%d failure(s))\n", failures ? "TESTS FAILED" : "ALL TESTS PASSED", failures);
    return failures ? 1 : 0;
}
