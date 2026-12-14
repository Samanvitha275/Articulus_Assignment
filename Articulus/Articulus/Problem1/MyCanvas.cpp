#include "MyCanvas.h"
#include <cstdlib>

namespace {

const GLubyte kGray[3] = { 160, 160, 160 };
const GLubyte kBlue[3] = { 0, 0, 255 };
const GLubyte kRed[3]  = { 255, 0, 0 };

const GLfloat kThickPen = 4.0f;
const GLfloat kThinPen  = 1.3f;   // same as the canvas default pen
const unsigned char kEscape = 27;

} // namespace

MyCanvas::MyCanvas()
: _radius(0.0)
, _dragging(false)
, _hasResult(false)
{
}

MyCanvas::~MyCanvas()
{
}

void MyCanvas::updateLayout()
{
    _layout.resize(_width, _height);
}

void MyCanvas::resetResult()
{
    _grid.clear();
    _result = RasterResult();
    _hasResult = false;
    _radius = 0.0;
}

void MyCanvas::beginCircle(int x, int y)
{
    updateLayout();
    resetResult();                                           // new drag -> back to the initial state
    _center = _layout.canvasToGrid(Point2D(x, y));           // exact position, no snapping
    _dragging = true;
}

void MyCanvas::updateRadius(int x, int y)
{
    const Point2D mouse = _layout.canvasToGrid(Point2D(x, y));
    _radius = distanceBetween(_center, mouse);               // floating point until drawing
}

void MyCanvas::finishCircle()
{
    _dragging = false;
    _result = CircleRasterizer::rasterize(Circle(_center, _radius), grid::kSize);
    for (std::size_t i = 0; i < _result.points.size(); ++i) {
        _grid.setSelected(_result.points[i].col, _result.points[i].row, true);
    }
    _hasResult = true;                                       // an empty result is handled in display()
}

void MyCanvas::onMouseButton(int button, int state, int x, int y)
{
    if (button != GLUT_LEFT_BUTTON) {
        return;
    }
    if (state == GLUT_DOWN) {
        beginCircle(x, y);
    } else if (state == GLUT_UP && _dragging) {
        updateRadius(x, y);
        finishCircle();
    }
    refresh();
}

void MyCanvas::onMouseMotion(int x, int y)
{
    if (_dragging) {
        updateRadius(x, y);
        refresh();
    }
}

void MyCanvas::onKeyboard(unsigned char key, int, int)
{
    if (key == kEscape) {
        std::exit(0);
    }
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

void MyCanvas::drawGridCircle(const Point2D& center, double radius, GLubyte r, GLubyte g, GLubyte b)
{
    const Point2D c = _layout.gridToCanvas(center);
    const double pixelRadius = radius * _layout.spacing();
    drawEllipse(c.x, c.y, pixelRadius, pixelRadius, 0.0, r, g, b);
}

void MyCanvas::display()
{
    updateLayout();
    clear();
    drawGridPoints();

    if (_dragging && _radius > 0.0) {
        // Live preview of the circle being dragged.
        setLineWidth(kThickPen);
        drawGridCircle(_center, _radius, kBlue[0], kBlue[1], kBlue[2]);
        setLineWidth(kThinPen);
    } else if (_hasResult && _radius > 0.0) {
        setLineWidth(kThickPen);
        drawGridCircle(_center, _radius, kBlue[0], kBlue[1], kBlue[2]);   // original circle
        setLineWidth(kThinPen);
        if (_result.hasBounds) {                                          // skipped for empty selection
            drawGridCircle(_center, _result.innerRadius, kRed[0], kRed[1], kRed[2]);
            drawGridCircle(_center, _result.outerRadius, kRed[0], kRed[1], kRed[2]);
        }
    }
    swapBuffers();
}
