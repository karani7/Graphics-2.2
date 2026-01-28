#include <GL/glut.h>
#include <cmath>

float angle = 0.0f;
float maxAngle = 45.0f;
float pendulumLength = 0.6f;
float t = 0.0f;

void drawCircle(float r, int segments) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0, 0);
    for (int i = 0; i <= segments; i++) {
        float theta = 2.0f * M_PI * i / segments;
        glVertex2f(r * cos(theta), r * sin(theta));
    }
    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    // Pivot point
    glColor3f(0.0f, 0.0f, 0.0f);
    drawCircle(0.02f, 10);

    // Calculate current angle based on time (simple harmonic motion)
    angle = maxAngle * sin(t);

    glRotatef(angle, 0.0f, 0.0f, 1.0f);

    // Pendulum string
    glColor3f(0.5f, 0.5f, 0.5f);
    glBegin(GL_LINES);
    glVertex2f(0, 0);
    glVertex2f(0, -pendulumLength);
    glEnd();

    // Bob
    glTranslatef(0.0f, -pendulumLength, 0.0f);
    glColor3f(0.2f, 0.2f, 0.8f);
    drawCircle(0.05f, 20);

    glutSwapBuffers();
}

void idle() {
    t += 0.02f;
    glutPostRedisplay();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Pendulum Animation");
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glutDisplayFunc(display);
    glutIdleFunc(idle);
    glutMainLoop();
    return 0;
}
