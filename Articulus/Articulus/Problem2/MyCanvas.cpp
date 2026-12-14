#include "MyCanvas.h"
#include <cstdlib>
#include <iostream>

namespace {

const GLubyte kGray[3]    = { 160, 160, 160 };
const GLubyte kBlue[3]    = { 0, 0, 255 };
const GLubyte kRed[3]     = { 255, 0, 0 };
const GLubyte kMagenta[3] = { 200, 0, 200 };

const GLfloat kFitPen = 2.5f;
const GLfloat kThinPen = 1.3f;            // same as the canvas default pen
const double  kPickFraction = 0.4;        // a click must be within 40% of the spacing of a point
const unsigned char kEscape = 27;

} // namespace

MyCanvas::MyCanvas()
: _hasCircle(false)
, _hasEllipse(false)
{
}

MyCanvas::~MyCanvas()
{
}

void MyCanvas::updateLayout()
{
    _layout.resize(_width, _height);
}

void MyCanvas::clearFits()
{
    _hasCircle = false;
    _hasEllipse = false;
}

void MyCanvas::resetAll()
{
    _grid.clear();
    clearFits();
}

void MyCanvas::showStatus(const std::string& message) const
{
    std::cout << message << std::endl;
}

void MyCanvas::onMouseButton(int button, int state, int x, int y)
{
    if (button != GLUT_LEFT_BUTTON || state != GLUT_DOWN) {
        return;
    }
    updateLayout();
    int col = 0, row = 0;
    if (!_layout.pickNearest(Point2D(x, y), kPickFraction * _layout.spacing(), col, row)) {
        return;                       // click too far from every grid point
    }
    _grid.toggle(col, row);
    clearFits();                      // a fit computed for the old selection would be stale
    refresh();
}

void MyCanvas::fitCircle()
{
    const std::vector<Point2D> points = _grid.selectedPoints();
    const CircleFitResult fit = CircleFitter::fit(points);
    showStatus(describeFitStatus("circle", fit.status, points.size(), CircleFitter::kMinPoints));
    _hasCircle = (fit.status == FIT_OK);
    if (_hasCircle) {
        _circle = fit.circle;
    }
}

void MyCanvas::fitEllipse()
{
    const std::vector<Point2D> points = _grid.selectedPoints();
    const EllipseFitResult fit = EllipseFitter::fit(points);
    showStatus(describeFitStatus("ellipse", fit.status, points.size(), EllipseFitter::kMinPoints));
    _hasEllipse = (fit.status == FIT_OK);
    if (_hasEllipse) {
        _ellipse = fit.ellipse;
    }
}

void MyCanvas::onKeyboard(unsigned char key, int, int)
{
    switch (key) {
    case 'g': case 'G':
        fitCircle();
        break;
    case 'e': case 'E':
        fitEllipse();
        break;
    case 'c': case 'C':
        resetAll();
        break;
    case kEscape:
        std::exit(0);
    default:
        return;
    }
    refresh();
}

void MyCanvas::drawGridPoints()
{
    for (int row = 0; row < grid::kSize; ++row) {
        for (int col = 0; col < grid::kSize; ++col) {
            const Point2D p = _layout.gridToCanvas(Point2D(col, row));
            const GLubyte* c = _grid.isSelected(col, row) ? kBlue : kGray;
            drawPoint(static_cast<GLint>(p.x + 0.5), static_cast<GLint>(p.y + 0.5), c[0], c[1], c[2]);
        }
    }
}

void MyCanvas::drawFittedShapes()
{
    const double s = _layout.spacing();
    setLineWidth(kFitPen);
    if (_hasCircle) {
        const Point2D c = _layout.gridToCanvas(_circle.center);
        drawEllipse(c.x, c.y, _circle.radius * s, _circle.radius * s, 0.0, kRed[0], kRed[1], kRed[2]);
    }
    if (_hasEllipse) {
        const Point2D c = _layout.gridToCanvas(_ellipse.center);
        drawEllipse(c.x, c.y, _ellipse.semiAxisA * s, _ellipse.semiAxisB * s, _ellipse.rotation,
                    kMagenta[0], kMagenta[1], kMagenta[2]);
    }
    setLineWidth(kThinPen);
}

void MyCanvas::display()
{
    updateLayout();
    clear();
    drawGridPoints();
    drawFittedShapes();
    swapBuffers();
}
