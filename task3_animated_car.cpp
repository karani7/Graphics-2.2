#include <GL/glut.h>
#include <cmath>

float carX = -1.2f;
float wheelAngle = 0.0f;

void drawCircle(float x, float y, float r, int segments) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y);
    for (int i = 0; i <= segments; i++) {
        float angle = 2.0f * M_PI * i / segments;
        glVertex2f(x + r * cos(angle), y + r * sin(angle));
    }
    glEnd();
}

void drawCar() {
    glPushMatrix();
    glTranslatef(carX, 0.0f, 0.0f);

    // Body
    glColor3f(0.0f, 0.5f, 1.0f);
    glBegin(GL_POLYGON);
    glVertex2f(-0.4f, -0.1f);
    glVertex2f(0.4f, -0.1f);
    glVertex2f(0.4f, 0.1f);
    glVertex2f(0.2f, 0.1f);
    glVertex2f(0.1f, 0.25f);
    glVertex2f(-0.2f, 0.25f);
    glVertex2f(-0.3f, 0.1f);
    glVertex2f(-0.4f, 0.1f);
    glEnd();

    // Wheels
    glColor3f(0.2f, 0.2f, 0.2f);
    
    glPushMatrix();
    glTranslatef(-0.25f, -0.1f, 0.0f);
    glRotatef(-wheelAngle, 0.0f, 0.0f, 1.0f);
    drawCircle(0, 0, 0.08f, 20);
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_LINES);
    glVertex2f(-0.08f, 0); glVertex2f(0.08f, 0);
    glVertex2f(0, -0.08f); glVertex2f(0, 0.08f);
    glEnd();
    glPopMatrix();

    glColor3f(0.2f, 0.2f, 0.2f);
    glPushMatrix();
    glTranslatef(0.25f, -0.1f, 0.0f);
    glRotatef(-wheelAngle, 0.0f, 0.0f, 1.0f);
    drawCircle(0, 0, 0.08f, 20);
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_LINES);
    glVertex2f(-0.08f, 0); glVertex2f(0.08f, 0);
    glVertex2f(0, -0.08f); glVertex2f(0, 0.08f);
    glEnd();
    glPopMatrix();

    glPopMatrix();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();
    drawCar();
    glutSwapBuffers();
}

void idle() {
    carX += 0.005f;
    wheelAngle += 5.0f;
    if (carX > 1.2f) carX = -1.2f;
    glutPostRedisplay();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Animated Car");
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glutDisplayFunc(display);
    glutIdleFunc(idle);
    glutMainLoop();
    return 0;
}
