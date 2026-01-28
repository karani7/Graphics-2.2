#include <GL/glut.h>
#include <vector>
#include <cstdlib>
#include <ctime>

struct Particle {
    float x, y;
    float speed;
    float length;
};

std::vector<Particle> rain;
bool isSnow = false;

void initParticles() {
    rain.clear();
    for (int i = 0; i < 200; i++) {
        rain.push_back({(float)(rand() % 200 - 100) / 100.0f, (float)(rand() % 200 - 100) / 100.0f, (float)(rand() % 10 + 5) / 1000.0f, (float)(rand() % 5 + 2) / 100.0f});
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    if (isSnow) {
        glColor3f(1.0f, 1.0f, 1.0f);
        glPointSize(3.0f);
        glBegin(GL_POINTS);
    } else {
        glColor3f(0.6f, 0.6f, 1.0f);
        glLineWidth(1.0f);
        glBegin(GL_LINES);
    }

    for (auto& p : rain) {
        if (isSnow) {
            glVertex2f(p.x, p.y);
        } else {
            glVertex2f(p.x, p.y);
            glVertex2f(p.x, p.y - p.length);
        }
    }
    glEnd();
    glutSwapBuffers();
}

void idle() {
    for (auto& p : rain) {
        p.y -= isSnow ? p.speed * 0.5f : p.speed;
        if (isSnow) p.x += (float)(rand() % 10 - 5) / 2000.0f; // Drift
        if (p.y < -1.0f) {
            p.y = 1.0f;
            p.x = (float)(rand() % 200 - 100) / 100.0f;
        }
    }
    glutPostRedisplay();
}

void keyboard(unsigned char key, int x, int y) {
    if (key == 's' || key == 'S') isSnow = !isSnow;
}

int main(int argc, char** argv) {
    srand(time(0));
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Rain/Snow Simulation - Press 's' to toggle");
    glClearColor(0.1f, 0.1f, 0.2f, 1.0f);
    initParticles();
    glutDisplayFunc(display);
    glutIdleFunc(idle);
    glutKeyboardFunc(keyboard);
    glutMainLoop();
    return 0;
}
