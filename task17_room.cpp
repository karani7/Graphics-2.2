#include <GL/glut.h>
#include <cmath>

float camX = 0.0f, camY = 1.0f, camZ = 5.0f;
float angle = 0.0f;
float lookX = 0.0f, lookY = 1.0f, lookZ = 0.0f;

void updateLookAt() {
    lookX = camX + sin(angle);
    lookZ = camZ - cos(angle);
}

void drawRoom() {
    // Floor
    glColor3f(0.5f, 0.5f, 0.5f);
    glBegin(GL_QUADS);
    glVertex3f(-5.0f, 0.0f, -5.0f);
    glVertex3f( 5.0f, 0.0f, -5.0f);
    glVertex3f( 5.0f, 0.0f,  5.0f);
    glVertex3f(-5.0f, 0.0f,  5.0f);
    glEnd();

    // Ceiling
    glColor3f(0.8f, 0.8f, 0.8f);
    glBegin(GL_QUADS);
    glVertex3f(-5.0f, 4.0f, -5.0f);
    glVertex3f( 5.0f, 4.0f, -5.0f);
    glVertex3f( 5.0f, 4.0f,  5.0f);
    glVertex3f(-5.0f, 4.0f,  5.0f);
    glEnd();

    // Walls
    glColor3f(0.7f, 0.7f, 0.9f);
    
    // Back wall
    glBegin(GL_QUADS);
    glVertex3f(-5.0f, 0.0f, -5.0f);
    glVertex3f( 5.0f, 0.0f, -5.0f);
    glVertex3f( 5.0f, 4.0f, -5.0f);
    glVertex3f(-5.0f, 4.0f, -5.0f);
    glEnd();

    // Left wall (with window)
    glBegin(GL_QUADS);
    glVertex3f(-5.0f, 0.0f, -5.0f);
    glVertex3f(-5.0f, 0.0f,  5.0f);
    glVertex3f(-5.0f, 4.0f,  5.0f);
    glVertex3f(-5.0f, 4.0f, -5.0f);
    glEnd();
    
    // Window in Left wall
    glColor3f(0.3f, 0.8f, 1.0f);
    glBegin(GL_QUADS);
    glVertex3f(-4.99f, 1.5f, -1.0f);
    glVertex3f(-4.99f, 1.5f,  1.0f);
    glVertex3f(-4.99f, 3.0f,  1.0f);
    glVertex3f(-4.99f, 3.0f, -1.0f);
    glEnd();

    // Right wall
    glColor3f(0.7f, 0.7f, 0.9f);
    glBegin(GL_QUADS);
    glVertex3f( 5.0f, 0.0f, -5.0f);
    glVertex3f( 5.0f, 0.0f,  5.0f);
    glVertex3f( 5.0f, 4.0f,  5.0f);
    glVertex3f( 5.0f, 4.0f, -5.0f);
    glEnd();

    // Front wall (with door)
    glBegin(GL_QUADS);
    glVertex3f(-5.0f, 0.0f,  5.0f);
    glVertex3f(-1.0f, 0.0f,  5.0f);
    glVertex3f(-1.0f, 4.0f,  5.0f);
    glVertex3f(-5.0f, 4.0f,  5.0f);

    glVertex3f( 1.0f, 0.0f,  5.0f);
    glVertex3f( 5.0f, 0.0f,  5.0f);
    glVertex3f( 5.0f, 4.0f,  5.0f);
    glVertex3f( 1.0f, 4.0f,  5.0f);

    glVertex3f(-1.0f, 3.0f,  5.0f);
    glVertex3f( 1.0f, 3.0f,  5.0f);
    glVertex3f( 1.0f, 4.0f,  5.0f);
    glVertex3f(-1.0f, 4.0f,  5.0f);
    glEnd();

    // Door
    glColor3f(0.4f, 0.2f, 0.1f);
    glBegin(GL_QUADS);
    glVertex3f(-1.0f, 0.0f, 5.01f);
    glVertex3f( 1.0f, 0.0f, 5.01f);
    glVertex3f( 1.0f, 3.0f, 5.01f);
    glVertex3f(-1.0f, 3.0f, 5.01f);
    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    updateLookAt();
    gluLookAt(camX, camY, camZ, lookX, lookY, lookZ, 0, 1, 0);

    drawRoom();

    glutSwapBuffers();
}

void keyboard(unsigned char key, int x, int y) {
    float speed = 0.2f;
    switch (key) {
        case 'w': camX += sin(angle) * speed; camZ -= cos(angle) * speed; break;
        case 's': camX -= sin(angle) * speed; camZ += cos(angle) * speed; break;
        case 'a': camX -= cos(angle) * speed; camZ -= sin(angle) * speed; break;
        case 'd': camX += cos(angle) * speed; camZ += sin(angle) * speed; break;
    }
    glutPostRedisplay();
}

void specialKeys(int key, int x, int y) {
    float rotSpeed = 0.05f;
    switch (key) {
        case GLUT_KEY_LEFT: angle -= rotSpeed; break;
        case GLUT_KEY_RIGHT: angle += rotSpeed; break;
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
    glutCreateWindow("3D Room Walkthrough (WASD to move, Arrows to turn)");
    glEnable(GL_DEPTH_TEST);
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    glutMainLoop();
    return 0;
}
