#include <GL/glut.h>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <ctime>

struct Particle {
    float x, y;
    float vx, vy;
    float r, g, b;
    float life;
};

std::vector<Particle> particles;

void spawnFirework(float x, float y) {
    float r = (rand() % 100) / 100.0f;
    float g = (rand() % 100) / 100.0f;
    float b = (rand() % 100) / 100.0f;
    for (int i = 0; i < 100; i++) {
        float angle = (rand() % 360) * M_PI / 180.0f;
        float speed = (rand() % 100) / 5000.0f;
        particles.push_back({x, y, (float)cos(angle) * speed, (float)sin(angle) * speed, r, g, b, 1.0f});
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glPointSize(2.0f);
    glBegin(GL_POINTS);
    for (auto& p : particles) {
        glColor4f(p.r, p.g, p.b, p.life);
        glVertex2f(p.x, p.y);
    }
    glEnd();
    glutSwapBuffers();
}

void idle() {
    for (int i = 0; i < particles.size(); i++) {
        particles[i].x += particles[i].vx;
        particles[i].y += particles[i].vy;
        particles[i].vy -= 0.00005f; // Gravity
        particles[i].life -= 0.01f;
        if (particles[i].life <= 0) {
            particles.erase(particles.begin() + i);
            i--;
        }
    }
    if (rand() % 50 == 0) {
        spawnFirework((rand() % 200 - 100) / 100.0f, (rand() % 200 - 100) / 100.0f);
    }
    glutPostRedisplay();
}

int main(int argc, char** argv) {
    srand(time(0));
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Fireworks Particle System");
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glutDisplayFunc(display);
    glutIdleFunc(idle);
    glutMainLoop();
    return 0;
}
