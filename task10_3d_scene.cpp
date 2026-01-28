#include <GL/glut.h>
#include <cmath>

float camX = 0, camY = 2, camZ = 5;
float lookX = 0, lookY = 0, lookZ = 0;

void drawTable() {
    glPushMatrix();
    glColor3f(0.5f, 0.35f, 0.05f); // Brown
    // Top
    glPushMatrix();
    glScalef(2.0f, 0.1f, 1.2f);
    glutSolidCube(1.0f);
    glPopMatrix();
    // Legs
    float legX[] = {-0.9, 0.9, 0.9, -0.9};
    float legZ[] = {-0.5, -0.5, 0.5, 0.5};
    for (int i = 0; i < 4; i++) {
        glPushMatrix();
        glTranslatef(legX[i], -0.5f, legZ[i]);
        glScalef(0.1f, 1.0f, 0.1f);
        glutSolidCube(1.0f);
        glPopMatrix();
    }
    glPopMatrix();
}

void drawChair(float x, float z, float rotation) {
    glPushMatrix();
    glTranslatef(x, -0.3f, z);
    glRotatef(rotation, 0, 1, 0);
    glColor3f(0.4f, 0.25f, 0.05f);
    // Seat
    glPushMatrix();
    glScalef(0.6f, 0.1f, 0.6f);
    glutSolidCube(1.0f);
    glPopMatrix();
    // Legs
    float legX[] = {-0.25, 0.25, 0.25, -0.25};
    float legZ[] = {-0.25, -0.25, 0.25, 0.25};
    for (int i = 0; i < 4; i++) {
        glPushMatrix();
        glTranslatef(legX[i], -0.3f, legZ[i]);
        glScalef(0.08f, 0.6f, 0.08f);
        glutSolidCube(1.0f);
        glPopMatrix();
    }
    // Back
    glPushMatrix();
    glTranslatef(0, 0.4f, -0.25f);
    glScalef(0.6f, 0.8f, 0.1f);
    glutSolidCube(1.0f);
    glPopMatrix();
    glPopMatrix();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    gluLookAt(camX, camY, camZ, lookX, lookY, lookZ, 0, 1, 0);

    // Floor
    glColor3f(0.7f, 0.7f, 0.7f);
    glBegin(GL_QUADS);
    glVertex3f(-5, -1, -5);
    glVertex3f(5, -1, -5);
    glVertex3f(5, -1, 5);
    glVertex3f(-5, -1, 5);
    glEnd();

    drawTable();
    drawChair(0, 1.2, 0);
    drawChair(0, -1.2, 180);
    drawChair(1.5, 0, -90);
    drawChair(-1.5, 0, 90);

    glutSwapBuffers();
}

void specialKeys(int key, int x, int y) {
    switch (key) {
        case GLUT_KEY_LEFT:  camX -= 0.2; break;
        case GLUT_KEY_RIGHT: camX += 0.2; break;
        case GLUT_KEY_UP:    camZ -= 0.2; break;
        case GLUT_KEY_DOWN:  camZ += 0.2; break;
    }
    glutPostRedisplay();
}

void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0f, (float)w / h, 0.1f, 100.0f);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("3D Scene - Navigation");
    glEnable(GL_DEPTH_TEST);
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutSpecialFunc(specialKeys);
    glutMainLoop();
    return 0;
}
