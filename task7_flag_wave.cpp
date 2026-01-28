#include <GL/glut.h>
#include <cmath>

float timeOffset = 0.0f;

void drawFlag() {
    int segments = 20;
    float width = 1.0f;
    float height = 0.6f;
    float startX = -0.5f;
    float startY = -0.3f;

    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= segments; i++) {
        float x = startX + (float)i / segments * width;
        float y_offset = 0.05f * sin(5.0f * x + timeOffset);
        
        // Alternate colors for stripes
        if (i % 2 == 0) glColor3f(1.0f, 0.0f, 0.0f);
        else glColor3f(1.0f, 1.0f, 1.0f);

        glVertex2f(x, startY + y_offset);
        glVertex2f(x, startY + height + y_offset);
    }
    glEnd();

    // Flagpole
    glColor3f(0.3f, 0.2f, 0.1f);
    glLineWidth(5.0f);
    glBegin(GL_LINES);
    glVertex2f(startX, startY - 0.4f);
    glVertex2f(startX, startY + height + 0.1f);
    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();
    drawFlag();
    glutSwapBuffers();
}

void idle() {
    timeOffset += 0.1f;
    glutPostRedisplay();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Flag Wave Animation");
    glClearColor(0.5f, 0.7f, 1.0f, 1.0f); // Sky blue
    glutDisplayFunc(display);
    glutIdleFunc(idle);
    glutMainLoop();
    return 0;
}
