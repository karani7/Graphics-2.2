#include <GL/glut.h>
#include <iostream>
#include <cmath>

float angle = 0.0f;
float fixedX = 0.5f, fixedY = 0.5f;
bool rotateAboutFixedPoint = false;

void drawTriangle() {
    glBegin(GL_TRIANGLES);
    glColor3f(1.0f, 0.0f, 0.0f);
    glVertex2f(-0.2f, -0.2f);
    glColor3f(0.0f, 1.0f, 0.0f);
    glVertex2f(0.2f, -0.2f);
    glColor3f(0.0f, 0.0f, 1.0f);
    glVertex2f(0.0f, 0.2f);
    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    if (rotateAboutFixedPoint) {
        glTranslatef(fixedX, fixedY, 0.0f);
        glRotatef(angle, 0.0f, 0.0f, 1.0f);
        glTranslatef(-fixedX, -fixedY, 0.0f);
    } else {
        glRotatef(angle, 0.0f, 0.0f, 1.0f);
    }

    drawTriangle();

    // Draw fixed point
    glPointSize(5.0);
    glBegin(GL_POINTS);
    glColor3f(1.0f, 1.0f, 1.0f);
    glVertex2f(fixedX, fixedY);
    glEnd();

    glutSwapBuffers();
}

void idle() {
    angle += 0.1f;
    if (angle > 360) angle -= 360;
    glutPostRedisplay();
}

void keyboard(unsigned char key, int x, int y) {
    if (key == 'f' || key == 'F') {
        rotateAboutFixedPoint = !rotateAboutFixedPoint;
        std::cout << "Rotating about " << (rotateAboutFixedPoint ? "fixed point" : "origin") << std::endl;
    }
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Triangle Rotation");
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glutDisplayFunc(display);
    glutIdleFunc(idle);
    glutKeyboardFunc(keyboard);
    std::cout << "Press 'f' to toggle between origin and fixed point rotation" << std::endl;
    glutMainLoop();
    return 0;
}
