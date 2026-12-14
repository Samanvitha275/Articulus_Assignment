#include "Canvas.h"
#include <cmath>

std::unique_ptr<Canvas> Canvas::_instance;

Canvas::Canvas()
: _width(0)
, _height(0)
{
}

Canvas::~Canvas()
{
}

void Canvas::clear()
{
    glClear(GL_COLOR_BUFFER_BIT);
}

void Canvas::swapBuffers()
{
    glutSwapBuffers();
}

void Canvas::drawPoint(GLint cx, GLint cy, GLubyte red, GLubyte green, GLubyte blue)
{
    cy = _height - cy;
    glColor3ub(red, green, blue);
    glBegin(GL_POINTS);
    glVertex2f(cx + 0.5f, cy + 0.5f);
    glEnd();
}

void Canvas::drawCircle(GLint cx, GLint cy, GLuint radius, GLubyte red, GLubyte green, GLubyte blue)
{
    static const int numSlices = 72;
    static const GLfloat deltaAngle = 2.0f * std::atan2f(0.0f, -1.0f) / numSlices;
    cy = _height - cy;
    glColor3ub(red, green, blue);
    glBegin(GL_LINE_LOOP);
    GLfloat angle = 0.0f;
    for (int i = 0; i < numSlices; ++i, angle += deltaAngle) {
        glVertex2f(cx + 0.5f + radius * std::cosf(angle), cy + 0.5f + radius * std::sinf(angle));
    }
    glEnd();
}

void Canvas::setLineWidth(GLfloat width)
{
    glLineWidth(width);
}

void Canvas::drawEllipse(double cx, double cy, double rx, double ry, double rotation,
                         GLubyte red, GLubyte green, GLubyte blue)
{
    static const int numSlices = 144;
    static const double twoPi = 6.283185307179586476925286766559;
    const double cosRot = std::cos(rotation);
    const double sinRot = std::sin(rotation);
    glColor3ub(red, green, blue);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < numSlices; ++i) {
        const double t = twoPi * i / numSlices;
        const double ex = rx * std::cos(t);
        const double ey = ry * std::sin(t);
        const double x = cx + ex * cosRot - ey * sinRot;   // canvas space (Y down)
        const double y = cy + ex * sinRot + ey * cosRot;
        // Same conventions as drawPoint/drawCircle: flip Y for OpenGL and use pixel centers.
        glVertex2d(x + 0.5, static_cast<double>(_height) - y + 0.5);
    }
    glEnd();
}

void Canvas::refresh()
{
    glutPostRedisplay();
}

void Canvas::reshape(GLuint width, GLuint height)
{
    _width = width;
    _height = height;
    glViewport(0, 0, _width, _height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, _width, 0, _height);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void Canvas::onMouseMotion(int, int)
{
    // Default: ignore drag events.
}

Canvas& Canvas::GetInstance()
{
    return *_instance.get();
}

void Canvas::SetInstance(Canvas* instance)
{
    _instance.reset(instance);
}

void DisplayFunc()
{
    Canvas::GetInstance().display();
}

void ReshapeFunc(int width, int height)
{
    Canvas::GetInstance().reshape(width, height);
}

void MouseFunc(int button, int state, int x, int y)
{
    Canvas::GetInstance().onMouseButton(button, state, x, y);
}

// [ADDED] Forward GLUT drag events (mouse moved with a button held down) to the canvas.
void MotionFunc(int x, int y)
{
    Canvas::GetInstance().onMouseMotion(x, y);
}

void KeyboardFunc(unsigned char key, int x, int y)
{
    Canvas::GetInstance().onKeyboard(key, x, y);
}

void Canvas::create(GLuint width, GLuint height, const std::string& title)
{
    static const GLfloat pointSize = 10.0f;
    static const GLfloat lineWidth = 1.3f;
    static const GLfloat backColor[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
    _width = width;
    _height = height;
    glutInitWindowSize(_width, _height);
    glutInitDisplayMode(GLUT_RGBA | GLUT_DOUBLE);
    glutCreateWindow(title.c_str());
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);
    glClearColor(backColor[0], backColor[1], backColor[2], backColor[3]);
    glEnable(GL_POINT_SMOOTH);
    glPointSize(pointSize);
    glEnable(GL_LINE_SMOOTH);
    glLineWidth(lineWidth);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glutDisplayFunc(DisplayFunc);
    glutReshapeFunc(ReshapeFunc);
    glutKeyboardFunc(KeyboardFunc);
    glutMouseFunc(MouseFunc);
    glutMotionFunc(MotionFunc);   // [ADDED] enables click-and-drag
    Canvas::SetInstance(this);
}
