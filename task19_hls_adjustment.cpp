#include <GL/glut.h>
#include <iostream>
#include <cmath>

// HLS parameters (global for real-time adjustment)
float hue = 0.0f;           // 0-360 degrees
float lightness = 50.0f;    // 0-100%
float saturation = 100.0f;  // 0-100%

// RGB output values
float r = 1.0f, g = 0.0f, b = 0.0f;

// Conversion state
bool hslMode = true;  // true = HLS mode, false = RGB mode (for comparison)

// Convert HLS to RGB
void hslToRgb(float h, float s, float l, float& r_out, float& g_out, float& b_out) {
    // Normalize values
    h = fmod(h, 360.0f);
    if (h < 0) h += 360.0f;
    
    s = s / 100.0f;
    l = l / 100.0f;
    
    float c = (1.0f - fabs(2.0f * l - 1.0f)) * s;  // Chroma
    float x = c * (1.0f - fabs(fmod(h / 60.0f, 2.0f) - 1.0f));  // Second largest component
    float m = l - c / 2.0f;  // Lightness adjustment
    
    float r_temp, g_temp, b_temp;
    
    if (h < 60.0f) {
        r_temp = c; g_temp = x; b_temp = 0.0f;
    } else if (h < 120.0f) {
        r_temp = x; g_temp = c; b_temp = 0.0f;
    } else if (h < 180.0f) {
        r_temp = 0.0f; g_temp = c; b_temp = x;
    } else if (h < 240.0f) {
        r_temp = 0.0f; g_temp = x; b_temp = c;
    } else if (h < 300.0f) {
        r_temp = x; g_temp = 0.0f; b_temp = c;
    } else {
        r_temp = c; g_temp = 0.0f; b_temp = x;
    }
    
    // Add lightness adjustment and convert to 0-1 range
    r_out = r_temp + m;
    g_out = g_temp + m;
    b_out = b_temp + m;
    
    // Clamp values to valid range
    r_out = fmax(0.0f, fmin(1.0f, r_out));
    g_out = fmax(0.0f, fmin(1.0f, g_out));
    b_out = fmax(0.0f, fmin(1.0f, b_out));
}

void updateColour() {
    hslToRgb(hue, saturation, lightness, r, g, b);
}

void drawColourWheel() {
    const int segments = 360;
    const float radius = 2.5f;
    
    // Draw HSL colour wheel
    for (int i = 0; i < segments; i++) {
        float h1 = i;
        float h2 = i + 1;
        
        float r1, g1, b1, r2, g2, b2;
        hslToRgb(h1, 100.0f, 50.0f, r1, g1, b1);
        hslToRgb(h2, 100.0f, 50.0f, r2, g2, b2);
        
        glBegin(GL_TRIANGLES);
        glColor3f(r1, g1, b1);
        glVertex3f(0.0f, 0.0f, 0.0f);
        glColor3f(r2, g2, b2);
        glVertex3f(radius * cos(h1 * M_PI / 180.0f), 
                   radius * sin(h1 * M_PI / 180.0f), 0.0f);
        glColor3f(r2, g2, b2);
        glVertex3f(radius * cos(h2 * M_PI / 180.0f), 
                   radius * sin(h2 * M_PI / 180.0f), 0.0f);
        glEnd();
    }
    
    // Draw current colour indicator
    float indicatorRadius = 0.3f;
    float x = indicatorRadius * cos(hue * M_PI / 180.0f);
    float y = indicatorRadius * sin(hue * M_PI / 180.0f);
    
    // White outer ring
    glLineWidth(3.0f);
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < 32; i++) {
        float angle = i * 2.0f * M_PI / 32.0f;
        glVertex3f(x + indicatorRadius * cos(angle), 
                   y + indicatorRadius * sin(angle), 0.05f);
    }
    glEnd();
    
    // Current colour
    glColor3f(r, g, b);
    glBegin(GL_TRIANGLE_FAN);
    glVertex3f(x, y, 0.05f);
    for (int i = 0; i <= 32; i++) {
        float angle = i * 2.0f * M_PI / 32.0f;
        glVertex3f(x + indicatorRadius * 0.7f * cos(angle), 
                   y + indicatorRadius * 0.7f * sin(angle), 0.05f);
    }
    glEnd();
}

void drawLightnessBar() {
    const int segments = 50;
    const float barWidth = 0.2f;
    const float barHeight = 4.0f;
    
    for (int i = 0; i < segments; i++) {
        float l1 = i * (100.0f / segments);
        float l2 = (i + 1) * (100.0f / segments);
        
        float r1, g1, b1, r2, g2, b2;
        hslToRgb(hue, saturation, l1, r1, g1, b1);
        hslToRgb(hue, saturation, l2, r2, g2, b2);
        
        float y1 = -2.0f + i * (barHeight / segments);
        float y2 = -2.0f + (i + 1) * (barHeight / segments);
        
        glBegin(GL_QUADS);
        glColor3f(r1, g1, b1);
        glVertex3f(2.5f, y1, 0.0f);
        glVertex3f(2.5f + barWidth, y1, 0.0f);
        glColor3f(r2, g2, b2);
        glVertex3f(2.5f + barWidth, y2, 0.0f);
        glVertex3f(2.5f, y2, 0.0f);
        glEnd();
    }
    
    // Lightness indicator
    float indicatorY = -2.0f + (lightness / 100.0f) * barHeight;
    glColor3f(1.0f, 1.0f, 0.0f);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    glVertex3f(2.4f, indicatorY, 0.1f);
    glVertex3f(2.7f, indicatorY, 0.1f);
    glEnd();
    
    // Label
    glColor3f(1.0f, 1.0f, 1.0f);
    glLineWidth(1.0f);
    glRasterPos2f(2.3f, -2.3f);
    glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, 'L');
}

void drawSaturationBar() {
    const int segments = 50;
    const float barWidth = 0.2f;
    const float barHeight = 4.0f;
    
    for (int i = 0; i < segments; i++) {
        float s1 = i * (100.0f / segments);
        float s2 = (i + 1) * (100.0f / segments);
        
        float r1, g1, b1, r2, g2, b2;
        hslToRgb(hue, s1, lightness, r1, g1, b1);
        hslToRgb(hue, s2, lightness, r2, g2, b2);
        
        float y1 = -2.0f + i * (barHeight / segments);
        float y2 = -2.0f + (i + 1) * (barHeight / segments);
        
        glBegin(GL_QUADS);
        glColor3f(r1, g1, b1);
        glVertex3f(3.2f, y1, 0.0f);
        glVertex3f(3.2f + barWidth, y1, 0.0f);
        glColor3f(r2, g2, b2);
        glVertex3f(3.2f + barWidth, y2, 0.0f);
        glVertex3f(3.2f, y2, 0.0f);
        glEnd();
    }
    
    // Saturation indicator
    float indicatorY = -2.0f + (saturation / 100.0f) * barHeight;
    glColor3f(1.0f, 1.0f, 0.0f);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    glVertex3f(3.1f, indicatorY, 0.1f);
    glVertex3f(3.4f, indicatorY, 0.1f);
    glEnd();
    
    // Label
    glColor3f(1.0f, 1.0f, 1.0f);
    glLineWidth(1.0f);
    glRasterPos2f(3.0f, -2.3f);
    glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, 'S');
}

void drawCurrentColourSquare() {
    // Large colour display
    glColor3f(r, g, b);
    glBegin(GL_QUADS);
    glVertex2f(-1.0f, -0.5f);
    glVertex2f(0.0f, -0.5f);
    glVertex2f(0.0f, 0.5f);
    glVertex2f(-1.0f, 0.5f);
    glEnd();
    
    // Border
    glColor3f(1.0f, 1.0f, 1.0f);
    glLineWidth(2.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(-1.0f, -0.5f);
    glVertex2f(0.0f, -0.5f);
    glVertex2f(0.0f, 0.5f);
    glVertex2f(-1.0f, 0.5f);
    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();
    
    // Draw colour wheel
    drawColourWheel();
    
    // Draw lightness bar
    drawLightnessBar();
    
    // Draw saturation bar
    drawSaturationBar();
    
    // Draw current colour
    drawCurrentColourSquare();
    
    glutSwapBuffers();
}

void keyboard(unsigned char key, int x, int y) {
    float hueStep = 5.0f;
    float lsStep = 2.0f;
    
    switch (key) {
        // Hue controls
        case 'h': 
            hue += hueStep;
            if (hue >= 360.0f) hue -= 360.0f;
            std::cout << "Hue increased: " << hue << " degrees" << std::endl;
            break;
        case 'H':
            hue -= hueStep;
            if (hue < 0.0f) hue += 360.0f;
            std::cout << "Hue decreased: " << hue << " degrees" << std::endl;
            break;
        
        // Lightness controls
        case 'l':
            lightness += lsStep;
            if (lightness > 100.0f) lightness = 100.0f;
            std::cout << "Lightness increased: " << lightness << "%" << std::endl;
            break;
        case 'L':
            lightness -= lsStep;
            if (lightness < 0.0f) lightness = 0.0f;
            std::cout << "Lightness decreased: " << lightness << "%" << std::endl;
            break;
        
        // Saturation controls
        case 's':
            saturation += lsStep;
            if (saturation > 100.0f) saturation = 100.0f;
            std::cout << "Saturation increased: " << saturation << "%" << std::endl;
            break;
        case 'S':
            saturation -= lsStep;
            if (saturation < 0.0f) saturation = 0.0f;
            std::cout << "Saturation decreased: " << saturation << "%" << std::endl;
            break;
        
        // Reset
        case 'r':
        case 'R':
            hue = 0.0f;
            lightness = 50.0f;
            saturation = 100.0f;
            std::cout << "Parameters reset to defaults" << std::endl;
            break;
        
        // Mode toggle
        case 'm':
        case 'M':
            hslMode = !hslMode;
            std::cout << "Mode: " << (hslMode ? "HLS" : "RGB comparison") << std::endl;
            break;
    }
    
    updateColour();
    glutPostRedisplay();
}

void printControls() {
    std::cout << "\n=== HLS Colour Model Controls ===" << std::endl;
    std::cout << "H/h: Adjust Hue (current: " << hue << " degrees)" << std::endl;
    std::cout << "L/l: Adjust Lightness (current: " << lightness << "%)" << std::endl;
    std::cout << "S/s: Adjust Saturation (current: " << saturation << "%)" << std::endl;
    std::cout << "R: Reset to defaults (H=0, L=50%, S=100%)" << std::endl;
    std::cout << "M: Toggle HLS/RGB mode" << std::endl;
    std::cout << "\nCurrent RGB values: R=" << r << ", G=" << g << ", B=" << b << std::endl;
    std::cout << "===============================\n" << std::endl;
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(1000, 700);
    glutCreateWindow("HLS Colour Model - Real-time Adjustment");
    
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    
    updateColour();
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    
    printControls();
    
    glutMainLoop();
    return 0;
}

