#include "MyCanvas.h"

int main(int argc, char** argv)
{
    // Initialize GLUT with command line arguments
    glutInit(&argc, argv);
    // Create the canvas for Problem 1 (ownership passes to the Canvas singleton)
    MyCanvas* canvas = new MyCanvas();
    canvas->create(400, 400, "Problem 1 - Circle Rasterization");
    // Run the GLUT event loop
    glutMainLoop();
    return 0;
}
