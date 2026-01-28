#include <GL/glut.h>
#include <cmath>

float angle = 0.0f;
float walkSpeed = 0.05f;

void drawCircle(float x, float y, float radius) {
    int triangleAmount = 20;
    float PI = 3.14159265358979323846;
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y);
    for (int i = 0; i <= triangleAmount; i++) {
        glVertex2f(
            x + (radius * cos(i * 2.0f * PI / triangleAmount)),
            y + (radius * sin(i * 2.0f * PI / triangleAmount))
        );
    }
    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    glColor3f(1.0f, 1.0f, 1.0f);

    // Torso
    glBegin(GL_LINES);
    glVertex2f(0.0f, 0.0f);
    glVertex2f(0.0f, 0.4f);
    glEnd();

    // Head
    drawCircle(0.0f, 0.5f, 0.1f);

    float legAngle = sin(angle) * 30.0f;
    float armAngle = -sin(angle) * 30.0f;

    // Left Leg
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 0.0f);
    glRotatef(legAngle, 0.0f, 0.0f, 1.0f);
    glBegin(GL_LINES);
    glVertex2f(0.0f, 0.0f);
    glVertex2f(-0.1f, -0.4f);
    glEnd();
    glPopMatrix();

    // Right Leg
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 0.0f);
    glRotatef(-legAngle, 0.0f, 0.0f, 1.0f);
    glBegin(GL_LINES);
    glVertex2f(0.0f, 0.0f);
    glVertex2f(0.1f, -0.4f);
    glEnd();
    glPopMatrix();

    // Left Arm
    glPushMatrix();
    glTranslatef(0.0f, 0.3f, 0.0f);
    glRotatef(armAngle, 0.0f, 0.0f, 1.0f);
    glBegin(GL_LINES);
    glVertex2f(0.0f, 0.0f);
    glVertex2f(-0.2f, -0.2f);
    glEnd();
    glPopMatrix();

    // Right Arm
    glPushMatrix();
    glTranslatef(0.0f, 0.3f, 0.0f);
    glRotatef(-armAngle, 0.0f, 0.0f, 1.0f);
    glBegin(GL_LINES);
    glVertex2f(0.0f, 0.0f);
    glVertex2f(0.2f, -0.2f);
    glEnd();
    glPopMatrix();

    glutSwapBuffers();
}

void idle() {
    angle += walkSpeed;
    glutPostRedisplay();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Animated Stick Figure Walking");
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glutDisplayFunc(display);
    glutIdleFunc(idle);
    glutMainLoop();
    return 0;
}
