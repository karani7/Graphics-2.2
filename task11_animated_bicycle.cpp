#include <GL/glut.h>
#include <cmath>

float bikeX = -1.2f;
float wheelRotation = 0.0f;

void drawCircle(float r, int segments, bool hollow) {
    if (hollow) glBegin(GL_LINE_LOOP);
    else glBegin(GL_TRIANGLE_FAN);
    if (!hollow) glVertex2f(0, 0);
    for (int i = 0; i <= segments; i++) {
        float angle = 2.0f * M_PI * i / segments;
        glVertex2f(r * cos(angle), r * sin(angle));
    }
    glEnd();
}

void drawWheel() {
    glColor3f(0.2, 0.2, 0.2);
    drawCircle(0.15, 30, true);
    // Spokes
    glBegin(GL_LINES);
    for (int i = 0; i < 8; i++) {
        float angle = i * 45.0f * M_PI / 180.0f;
        glVertex2f(0, 0);
        glVertex2f(0.15 * cos(angle), 0.15 * sin(angle));
    }
    glEnd();
}

void drawBicycle() {
    glPushMatrix();
    glTranslatef(bikeX, -0.5, 0);

    // Wheels
    glPushMatrix();
    glTranslatef(-0.3, 0.15, 0);
    glRotatef(-wheelRotation, 0, 0, 1);
    drawWheel();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.3, 0.15, 0);
    glRotatef(-wheelRotation, 0, 0, 1);
    drawWheel();
    glPopMatrix();

    // Frame
    glColor3f(0.8, 0.1, 0.1);
    glLineWidth(3.0);
    glBegin(GL_LINE_LOOP);
    glVertex2f(-0.3, 0.15);
    glVertex2f(0.1, 0.15);
    glVertex2f(0.0, 0.5);
    glVertex2f(-0.2, 0.5);
    glEnd();
    
    glBegin(GL_LINES);
    glVertex2f(0.1, 0.15);
    glVertex2f(0.3, 0.15);
    glVertex2f(0.3, 0.15);
    glVertex2f(0.2, 0.6); // Handlebar
    glVertex2f(0.2, 0.6);
    glVertex2f(0.1, 0.6);
    glEnd();

    glPopMatrix();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();
    drawBicycle();
    glutSwapBuffers();
}

void idle() {
    bikeX += 0.005f;
    wheelRotation += 5.0f;
    if (bikeX > 1.2f) bikeX = -1.2f;
    glutPostRedisplay();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Animated Bicycle");
    glClearColor(1.0, 1.0, 1.0, 1.0);
    glutDisplayFunc(display);
    glutIdleFunc(idle);
    glutMainLoop();
    return 0;
}
