#include <GL/glut.h>
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

float circleX = 0.0f, circleY = 0.0f;
float dx = 0.01f, dy = 0.007f;
float radius = 0.1f;

void drawCircle(float r, int segments) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0, 0);
    for (int i = 0; i <= segments; i++) {
        float angle = 2.0f * M_PI * i / segments;
        glVertex2f(r * cos(angle), r * sin(angle));
    }
    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();
    
    // Draw the circle at its current position
    glPushMatrix();
    glTranslatef(circleX, circleY, 0.0f);
    glColor3f(0.2f, 0.6f, 0.8f);
    drawCircle(radius, 50);
    glPopMatrix();
    
    glutSwapBuffers();
}

void update(int value) {
    // Update position
    circleX += dx;
    circleY += dy;

    // Bounce off edges (assuming coordinate system is -1 to 1)
    if (circleX + radius > 1.0f || circleX - radius < -1.0f) {
        dx = -dx;
    }
    if (circleY + radius > 1.0f || circleY - radius < -1.0f) {
        dy = -dy;
    }

    glutPostRedisplay();
    glutTimerFunc(16, update, 0); // ~60 FPS
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Moving Circle - Bouncing");
    
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    
    glutDisplayFunc(display);
    glutTimerFunc(16, update, 0);
    
    glutMainLoop();
    return 0;
}
