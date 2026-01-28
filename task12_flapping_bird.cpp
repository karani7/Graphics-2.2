#include <GL/glut.h>
#include <cmath>

float flapAngle = 0.0f;
float flapSpeed = 0.1f;

void drawWing(bool right) {
    float sign = right ? 1.0f : -1.0f;
    GLfloat ctrlPoints[4][3] = {
        {0.0f, 0.0f, 0.0f},
        {0.2f * sign, 0.3f + (float)sin(flapAngle) * 0.2f, 0.0f},
        {0.5f * sign, 0.3f + (float)sin(flapAngle) * 0.2f, 0.0f},
        {0.8f * sign, 0.0f, 0.0f}
    };

    glEnable(GL_MAP1_VERTEX_3);
    glMap1f(GL_MAP1_VERTEX_3, 0.0, 1.0, 3, 4, &ctrlPoints[0][0]);
    
    glBegin(GL_LINE_STRIP);
    for (int i = 0; i <= 30; i++) {
        glEvalCoord1f((GLfloat)i / 30.0);
    }
    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    glColor3f(0.0f, 0.0f, 0.0f);
    // Body
    glBegin(GL_TRIANGLES);
    glVertex2f(-0.1f, 0.0f);
    glVertex2f(0.1f, 0.0f);
    glVertex2f(0.0f, 0.1f);
    glEnd();

    // Wings
    drawWing(true);
    drawWing(false);

    glutSwapBuffers();
}

void idle() {
    flapAngle += flapSpeed;
    glutPostRedisplay();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Flapping Bird");
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glutDisplayFunc(display);
    glutIdleFunc(idle);
    glutMainLoop();
    return 0;
}
