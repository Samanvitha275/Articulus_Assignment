#ifndef MyCanvas_h
#define MyCanvas_h

#include "Canvas.h"
#include "CircleRasterizer.h"
#include "GridLayout.h"
#include "GridModel.h"

//! Problem 1: drag with the left mouse button to define a circle; on release the grid points that
//! best represent it turn blue and the original / inner / outer circles are drawn.
//! This class only handles input, state and rendering; the math lives in CircleRasterizer.
class MyCanvas : public Canvas
{
public:
    MyCanvas();
    virtual ~MyCanvas();
    void display() override;
    void onKeyboard(unsigned char key, int x, int y) override;
    void onMouseButton(int button, int state, int x, int y) override;
    void onMouseMotion(int x, int y) override;

private:
    //! Recompute the grid <-> canvas mapping for the current window size.
    void updateLayout();
    //! Forget the previous circle and return every grid point to gray.
    void resetResult();
    void beginCircle(int x, int y);
    void updateRadius(int x, int y);
    void finishCircle();
    void drawGridPoints();
    //! Draw a circle given in grid units.
    void drawGridCircle(const Point2D& center, double radius, GLubyte r, GLubyte g, GLubyte b);

    GridLayout   _layout;
    GridModel    _grid;          //!< blue = point chosen to represent the circle
    Point2D      _center;        //!< user circle center, grid space (never snapped)
    double       _radius;        //!< user circle radius, grid units
    bool         _dragging;
    bool         _hasResult;
    RasterResult _result;
};

#endif // MyCanvas_h
