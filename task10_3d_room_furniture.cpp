#include <GL/glut.h>
#include <cmath>
#include <iostream>

// Camera and navigation variables
float camX = 0.0f, camY = 1.5f, camZ = 8.0f;  // Camera position
float lookX = 0.0f, lookY = 1.5f, lookZ = 0.0f;  // Look-at point
float angle = 0.0f;  // Camera rotation angle
float moveSpeed = 0.15f;
float rotSpeed = 0.03f;

// Animation time variable
float animTime = 0.0f;

// Draw a cube (used for table top, chair seat, etc.)
void drawCube(float x, float y, float z, float width, float height, float depth, float r, float g, float b) {
    glColor3f(r, g, b);
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(width, height, depth);
    glutSolidCube(1.0);
    glPopMatrix();
}

// Draw a cylinder (used for table legs, chair legs, etc.)
void drawCylinder(float x, float y, float z, float radius, float height, float r, float g, float b) {
    glColor3f(r, g, b);
    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(90, 1, 0, 0);
    GLUquadric* quad = gluNewQuadric();
    gluQuadricOrientation(quad, GLU_OUTSIDE);
    gluCylinder(quad, radius, radius, height, 16, 1);
    gluDeleteQuadric(quad);
    glPopMatrix();
}

// Draw a sphere (used for decoration)
void drawSphere(float x, float y, float z, float radius, float r, float g, float b) {
    glColor3f(r, g, b);
    glPushMatrix();
    glTranslatef(x, y, z);
    glutSolidSphere(radius, 16, 16);
    glPopMatrix();
}

// Draw a table
void drawTable() {
    // Table top
    drawCube(0.0f, 1.2f, 0.0f, 3.0f, 0.15f, 2.0f, 0.6f, 0.4f, 0.2f);
    
    // Table legs
    float legRadius = 0.08f;
    float legHeight = 1.1f;
    float legOffsetX = 1.3f;
    float legOffsetZ = 0.8f;
    
    drawCylinder(-legOffsetX, 0.55f, -legOffsetZ, legRadius, legHeight, 0.3f, 0.2f, 0.1f);
    drawCylinder(legOffsetX, 0.55f, -legOffsetZ, legRadius, legHeight, 0.3f, 0.2f, 0.1f);
    drawCylinder(-legOffsetX, 0.55f, legOffsetZ, legRadius, legHeight, 0.3f, 0.2f, 0.1f);
    drawCylinder(legOffsetX, 0.55f, legOffsetZ, legRadius, legHeight, 0.3f, 0.2f, 0.1f);
    
    // Center decoration (vase with flower)
    drawSphere(0.0f, 1.35f, 0.0f, 0.15f, 0.2f, 0.5f, 0.8f);  // Vase
    
    // Flower stem
    glColor3f(0.2f, 0.6f, 0.2f);
    glPushMatrix();
    glTranslatef(0.0f, 1.5f, 0.0f);
    glRotatef(90, 1, 0, 0);
    GLUquadric* stemQuad = gluNewQuadric();
    gluCylinder(stemQuad, 0.02f, 0.02f, 0.3f, 8, 1);
    gluDeleteQuadric(stemQuad);
    glPopMatrix();
    
    // Flower petals
    drawSphere(0.0f, 1.8f, 0.0f, 0.1f, 1.0f, 0.2f, 0.2f);  // Center
    for (int i = 0; i < 6; i++) {
        float petalAngle = i * 60.0f * M_PI / 180.0f;
        float px = 0.15f * cos(petalAngle);
        float pz = 0.15f * sin(petalAngle);
        drawSphere(px, 1.8f, pz, 0.08f, 1.0f, 0.9f, 0.3f);
    }
}

// Draw a chair
void drawChair(float offsetX, float offsetZ, float rotationY) {
    glPushMatrix();
    glTranslatef(offsetX, 0.0f, offsetZ);
    glRotatef(rotationY, 0, 1, 0);
    
    // Chair seat
    drawCube(0.0f, 0.5f, 0.0f, 0.6f, 0.08f, 0.6f, 0.5f, 0.3f, 0.15f);
    
    // Chair back
    drawCube(0.0f, 0.95f, -0.26f, 0.6f, 0.8f, 0.08f, 0.5f, 0.3f, 0.15f);
    
    // Chair back bars
    drawCube(-0.15f, 0.95f, -0.3f, 0.05f, 0.7f, 0.03f, 0.45f, 0.25f, 0.12f);
    drawCube(0.15f, 0.95f, -0.3f, 0.05f, 0.7f, 0.03f, 0.45f, 0.25f, 0.12f);
    
    // Chair legs
    float legRadius = 0.04f;
    float legHeight = 0.5f;
    float legOffsetX = 0.25f;
    float legOffsetZ = 0.25f;
    
    drawCylinder(-legOffsetX, 0.25f, -legOffsetZ, legRadius, legHeight, 0.25f, 0.15f, 0.08f);
    drawCylinder(legOffsetX, 0.25f, -legOffsetZ, legRadius, legHeight, 0.25f, 0.15f, 0.08f);
    drawCylinder(-legOffsetX, 0.25f, legOffsetZ, legRadius, legHeight, 0.25f, 0.15f, 0.08f);
    drawCylinder(legOffsetX, 0.25f, legOffsetZ, legRadius, legHeight, 0.25f, 0.15f, 0.08f);
    
    glPopMatrix();
}

// Draw the floor
void drawFloor() {
    glColor3f(0.6f, 0.5f, 0.4f);
    glBegin(GL_QUADS);
    glVertex3f(-10.0f, 0.0f, -10.0f);
    glVertex3f( 10.0f, 0.0f, -10.0f);
    glVertex3f( 10.0f, 0.0f,  10.0f);
    glVertex3f(-10.0f, 0.0f,  10.0f);
    glEnd();
    
    // Floor grid
    glColor3f(0.5f, 0.4f, 0.3f);
    glBegin(GL_LINES);
    for (float i = -10; i <= 10; i += 1.0f) {
        glVertex3f(i, 0.01f, -10.0f);
        glVertex3f(i, 0.01f, 10.0f);
        glVertex3f(-10.0f, 0.01f, i);
        glVertex3f(10.0f, 0.01f, i);
    }
    glEnd();
}

// Draw the room walls
void drawWalls() {
    // Back wall
    glColor3f(0.85f, 0.85f, 0.8f);
    glBegin(GL_QUADS);
    glVertex3f(-10.0f, 0.0f, -10.0f);
    glVertex3f( 10.0f, 0.0f, -10.0f);
    glVertex3f( 10.0f, 5.0f, -10.0f);
    glVertex3f(-10.0f, 5.0f, -10.0f);
    glEnd();
    
    // Left wall
    glBegin(GL_QUADS);
    glVertex3f(-10.0f, 0.0f, -10.0f);
    glVertex3f(-10.0f, 0.0f,  10.0f);
    glVertex3f(-10.0f, 5.0f,  10.0f);
    glVertex3f(-10.0f, 5.0f, -10.0f);
    glEnd();
    
    // Right wall (with window)
    glColor3f(0.75f, 0.75f, 0.7f);
    glBegin(GL_QUADS);
    glVertex3f(10.0f, 0.0f, -10.0f);
    glVertex3f(10.0f, 0.0f,  10.0f);
    glVertex3f(10.0f, 5.0f,  10.0f);
    glVertex3f(10.0f, 5.0f, -10.0f);
    glEnd();
    
    // Window on right wall
    glColor3f(0.4f, 0.6f, 0.9f);
    glBegin(GL_QUADS);
    glVertex3f(9.99f, 2.0f, -2.0f);
    glVertex3f(9.99f, 2.0f,  2.0f);
    glVertex3f(9.99f, 4.0f,  2.0f);
    glVertex3f(9.99f, 4.0f, -2.0f);
    glEnd();
    
    // Window frame
    glColor3f(0.4f, 0.3f, 0.2f);
    glLineWidth(3.0f);
    glBegin(GL_LINES);
    // Horizontal bars
    glVertex3f(9.99f, 3.0f, -2.0f);
    glVertex3f(9.99f, 3.0f, 2.0f);
    // Vertical bars
    glVertex3f(9.99f, 2.0f, 0.0f);
    glVertex3f(9.99f, 4.0f, 0.0f);
    glEnd();
}

// Draw a lamp
void drawLamp(float x, float z) {
    // Lamp base
    drawCylinder(x, 0.05f, z, 0.15f, 0.1f, 0.3f, 0.3f, 0.35f);
    
    // Lamp pole
    drawCylinder(x, 1.5f, z, 0.03f, 2.9f, 0.4f, 0.4f, 0.45f);
    
    // Lamp shade
    glColor3f(0.9f, 0.85f, 0.7f);
    glPushMatrix();
    glTranslatef(x, 3.0f, z);
    glRotatef(90, 1, 0, 0);
    GLUquadric* shadeQuad = gluNewQuadric();
    gluCylinder(shadeQuad, 0.3f, 0.2f, 0.4f, 16, 1);
    gluDeleteQuadric(shadeQuad);
    glPopMatrix();
    
    // Light glow effect (when lamp is "on")
    glColor4f(1.0f, 0.95f, 0.8f, 0.3f);
    glPushMatrix();
    glTranslatef(x, 2.8f, z);
    glutSolidSphere(0.5f, 16, 16);
    glPopMatrix();
}

// Draw a bookshelf
void drawBookshelf(float x) {
    // Main frame
    drawCube(x, 1.0f, -9.0f, 2.0f, 2.0f, 0.5f, 0.5f, 0.35f, 0.2f);
    
    // Shelves
    drawCube(x, 0.5f, -8.75f, 1.9f, 0.05f, 0.45f, 0.4f, 0.25f, 0.15f);
    drawCube(x, 1.0f, -8.75f, 1.9f, 0.05f, 0.45f, 0.4f, 0.25f, 0.15f);
    drawCube(x, 1.5f, -8.75f, 1.9f, 0.05f, 0.45f, 0.4f, 0.25f, 0.15f);
    
    // Books on shelves (simplified as coloured boxes)
    // Bottom shelf books
    drawCube(x - 0.5f, 0.7f, -8.8f, 0.15f, 0.35f, 0.3f, 0.7f, 0.2f, 0.2f);
    drawCube(x - 0.25f, 0.65f, -8.8f, 0.12f, 0.3f, 0.25f, 0.2f, 0.5f, 0.3f);
    drawCube(x + 0.1f, 0.68f, -8.8f, 0.14f, 0.32f, 0.28f, 0.8f, 0.3f, 0.1f);
    drawCube(x + 0.35f, 0.72f, -8.8f, 0.1f, 0.38f, 0.2f, 0.3f, 0.2f, 0.6f);
    
    // Middle shelf books
    drawCube(x - 0.4f, 1.18f, -8.8f, 0.13f, 0.32f, 0.26f, 0.6f, 0.1f, 0.4f);
    drawCube(x + 0.0f, 1.22f, -8.8f, 0.16f, 0.36f, 0.32f, 0.2f, 0.7f, 0.2f);
    drawCube(x + 0.3f, 1.15f, -8.8f, 0.11f, 0.28f, 0.22f, 0.9f, 0.4f, 0.1f);
    
    // Top shelf books
    drawCube(x - 0.3f, 1.68f, -8.8f, 0.14f, 0.32f, 0.28f, 0.3f, 0.3f, 0.7f);
    drawCube(x + 0.15f, 1.72f, -8.8f, 0.12f, 0.36f, 0.24f, 0.5f, 0.5f, 0.2f);
}

// Draw the complete scene
void drawScene() {
    // Draw floor and walls
    drawFloor();
    drawWalls();
    
    // Draw furniture
    drawTable();
    
    // Draw chairs around the table
    drawChair(0.0f, 1.5f, 180.0f);   // Chair in front of table
    drawChair(0.0f, -1.5f, 0.0f);    // Chair behind table
    drawChair(-1.5f, 0.0f, 90.0f);   // Chair left of table
    drawChair(1.5f, 0.0f, -90.0f);   // Chair right of table
    
    // Draw lamps
    drawLamp(-4.0f, -4.0f);
    drawLamp(4.0f, -4.0f);
    
    // Draw bookcases
    drawBookshelf(-6.0f);
    drawBookshelf(6.0f);
}

void updateLookAt() {
    lookX = camX + sin(angle);
    lookZ = camZ - cos(angle);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    
    updateLookAt();
    gluLookAt(camX, camY, camZ, lookX, lookY, lookZ, 0, 1, 0);
    
    // Draw scene
    drawScene();
    
    glutSwapBuffers();
}

void keyboard(unsigned char key, int x, int y) {
    switch (key) {
        // Movement controls
        case 'w':
        case 'W':
            camX += sin(angle) * moveSpeed;
            camZ -= cos(angle) * moveSpeed;
            break;
        case 's':
        case 'S':
            camX -= sin(angle) * moveSpeed;
            camZ += cos(angle) * moveSpeed;
            break;
        case 'a':
        case 'A':
            camX -= cos(angle) * moveSpeed;
            camZ -= sin(angle) * moveSpeed;
            break;
        case 'd':
        case 'D':
            camX += cos(angle) * moveSpeed;
            camZ += sin(angle) * moveSpeed;
            break;
        
        // Vertical movement
        case 'q':
        case 'Q':
            camY += moveSpeed;
            if (camY > 4.5f) camY = 4.5f;
            break;
        case 'e':
        case 'E':
            camY -= moveSpeed;
            if (camY < 0.5f) camY = 0.5f;
            break;
        
        // Speed controls
        case '+':
            moveSpeed += 0.05f;
            if (moveSpeed > 0.5f) moveSpeed = 0.5f;
            std::cout << "Movement speed: " << moveSpeed << std::endl;
            break;
        case '-':
            moveSpeed -= 0.05f;
            if (moveSpeed < 0.05f) moveSpeed = 0.05f;
            std::cout << "Movement speed: " << moveSpeed << std::endl;
            break;
    }
    
    glutPostRedisplay();
}

void specialKeys(int key, int x, int y) {
    switch (key) {
        case GLUT_KEY_LEFT:
            angle -= rotSpeed;
            break;
        case GLUT_KEY_RIGHT:
            angle += rotSpeed;
            break;
    }
    
    glutPostRedisplay();
}

void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0f, (float)w / h, 0.1f, 100.0f);
    glMatrixMode(GL_MODELVIEW);
}

void printControls() {
    std::cout << "\n=== 3D Room Navigation Controls ===" << std::endl;
    std::cout << "W/S: Move forward/backward" << std::endl;
    std::cout << "A/D: Move left/right (strafe)" << std::endl;
    std::cout << "Q/E: Move up/down" << std::endl;
    std::cout << "Arrow Left/Right: Rotate view" << std::endl;
    std::cout << "+/-: Adjust movement speed" << std::endl;
    std::cout << "=================================\n" << std::endl;
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(1000, 700);
    glutCreateWindow("3D Room with Furniture - Navigate with WASD");
    
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    
    printControls();
    
    glutMainLoop();
    return 0;
}

