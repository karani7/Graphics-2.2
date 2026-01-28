#include <GL/glut.h>
#include <iostream>

float r = 1.0f, g = 0.5f, b = 0.0f;
float c, m, y;

void updateCMY() {
    c = 1.0f - r;
    m = 1.0f - g;
    y = 1.0f - b;
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    updateCMY();

    // RGB Square
    glColor3f(r, g, b);
    glBegin(GL_QUADS);
    glVertex2f(-0.7f, 0.1f);
    glVertex2f(-0.1f, 0.1f);
    glVertex2f(-0.1f, 0.7f);
    glVertex2f(-0.7f, 0.7f);
    glEnd();

    // CMY Square
    glColor3f(c, m, y);
    glBegin(GL_QUADS);
    glVertex2f(0.1f, 0.1f);
    glVertex2f(0.7f, 0.1f);
    glVertex2f(0.7f, 0.7f);
    glVertex2f(0.1f, 0.7f);
    glEnd();

    glutSwapBuffers();
}

void keyboard(unsigned char key, int x, int y) {
    switch (key) {
        case 'r': r += 0.1f; if (r > 1.0f) r = 0.0f; break;
        case 'g': g += 0.1f; if (g > 1.0f) g = 0.0f; break;
        case 'b': b += 0.1f; if (b > 1.0f) b = 0.0f; break;
    }
    std::cout << "RGB: (" << r << ", " << g << ", " << b << ") -> ";
    updateCMY();
    std::cout << "CMY: (" << c << ", " << m << ", " << y << ")" << std::endl;
    glutPostRedisplay();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutCreateWindow("RGB to CMY Conversion (Press R, G, B to adjust)");
    glClearColor(0.2f, 0.2f, 0.2f, 1.0f);
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    
    std::cout << "Press 'r', 'g', 'b' to increment color components." << std::endl;
    
    glutMainLoop();
    return 0;
}
