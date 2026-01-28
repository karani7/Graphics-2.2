#include <GL/glew.h>
#include <GL/glut.h>
#include <iostream>
#include <cmath>

// Shader sources
const char* vertexShaderSource = R"(
#version 120
varying vec2 texCoord;
varying vec3 normal;

void main() {
    texCoord = gl_MultiTexCoord0.xy;
    normal = gl_NormalMatrix * gl_Normal;
    gl_Position = ftransform();
}
)";

// Fragment shader with colour transformation effects
const char* fragmentShaderSource = R"(
#version 120
uniform sampler2D texture;
uniform int effectMode;  // 0 = original, 1 = invert, 2 = grayscale, 3 = sepia, 4 = posterize
uniform float time;
varying vec2 texCoord;
varying vec3 normal;

void main() {
    vec4 color = texture2D(texture, texCoord);
    vec3 rgb = color.rgb;
    
    if (effectMode == 1) {  // Invert colours
        rgb = vec3(1.0) - rgb;
    } 
    else if (effectMode == 2) {  // Grayscale (luminance)
        float gray = dot(rgb, vec3(0.299, 0.587, 0.114));
        rgb = vec3(gray);
    }
    else if (effectMode == 3) {  // Sepia
        float gray = dot(rgb, vec3(0.299, 0.587, 0.114));
        rgb = vec3(
            gray * 1.2,    // Red
            gray * 1.0,    // Green
            gray * 0.8     // Blue
        );
    }
    else if (effectMode == 4) {  // Posterize
        float levels = 8.0;
        rgb = floor(rgb * levels) / levels;
    }
    else if (effectMode == 5) {  // Vintage/Vignette effect
        // Apply slight desaturation
        float gray = dot(rgb, vec3(0.299, 0.587, 0.114));
        rgb = mix(rgb, vec3(gray), 0.3);
        
        // Apply warm tint
        rgb = rgb * vec3(1.1, 1.0, 0.9);
        
        // Add vignette
        vec2 center = texCoord - vec2(0.5);
        float dist = length(center);
        float vignette = 1.0 - smoothstep(0.3, 0.8, dist);
        rgb *= vignette;
    }
    else if (effectMode == 6) {  // Neon/High contrast
        rgb = pow(rgb, vec3(0.8));  // Increase contrast
        rgb = rgb * 1.2;  // Boost brightness
    }
    else if (effectMode == 7) {  // Dreamy/Soft
        // Slight blur simulation through neighbour sampling
        vec2 texelSize = vec2(1.0/64.0);
        vec4 blurred = vec4(0.0);
        for(int x = -2; x <= 2; x++) {
            for(int y = -2; y <= 2; y++) {
                vec2 offset = vec2(float(x), float(y)) * texelSize;
                blurred += texture2D(texture, texCoord + offset);
            }
        }
        blurred /= 25.0;
        
        // Mix original with blurred and add glow
        rgb = mix(color.rgb, blurred.rgb, 0.5);
        rgb += vec3(0.1, 0.05, 0.15) * sin(time * 2.0);
    }
    
    // Apply lighting effect
    vec3 lightDir = normalize(vec3(1.0, 1.0, 1.0));
    float diff = max(dot(normalize(normal), lightDir), 0.2);
    rgb *= (0.7 + 0.3 * diff);
    
    gl_FragColor = vec4(clamp(rgb, 0.0, 1.0), color.a);
}
)";

// Shader program
GLuint shaderProgram;
GLint effectModeLocation;
GLint timeLocation;

// Texture
GLuint textureID;

// Animation
float rotationAngle = 0.0f;
float autoRotateSpeed = 0.5f;

// Current effect mode
int currentEffect = 0;
const char* effectNames[] = {
    "Original",
    "Invert Colours",
    "Grayscale",
    "Sepia",
    "Posterize",
    "Vintage/Vignette",
    "Neon/High Contrast",
    "Dreamy/Soft"
};
const int numEffects = 8;

void createProceduralTexture() {
    const int width = 256;
    const int height = 256;
    GLubyte image[width][height][4];
    
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            // Create a colourful pattern
            float r = sin(i * 0.1f) * 0.5f + 0.5f;
            float g = cos(j * 0.1f) * 0.5f + 0.5f;
            float b = sin((i + j) * 0.1f) * 0.5f + 0.5f;
            
            // Add some geometric patterns
            float pattern = 0.0f;
            if ((i / 16) % 2 == 0 && (j / 16) % 2 == 0) {
                pattern = 0.2f;
            }
            
            image[i][j][0] = (GLubyte)((r + pattern) * 255);
            image[i][j][1] = (GLubyte)((g + pattern) * 255);
            image[i][j][2] = (GLubyte)((b + pattern) * 255);
            image[i][j][3] = (GLubyte)255;
        }
    }
    
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, image);
}

void initShaders() {
    GLint success;
    GLchar infoLog[512];
    
    // Compile vertex shader
    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);
    
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        std::cout << "Vertex shader compilation failed: " << infoLog << std::endl;
    }
    
    // Compile fragment shader
    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);
    
    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
        std::cout << "Fragment shader compilation failed: " << infoLog << std::endl;
    }
    
    // Link shaders
    shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);
    
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
        std::cout << "Shader program linking failed: " << infoLog << std::endl;
    }
    
    // Get uniform locations
    effectModeLocation = glGetUniformLocation(shaderProgram, "effectMode");
    timeLocation = glGetUniformLocation(shaderProgram, "time");
    
    std::cout << "Shaders compiled and linked successfully!" << std::endl;
}

void drawTexturedCube() {
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, textureID);
    
    // Front face
    glBegin(GL_QUADS);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-1.0f, -1.0f,  1.0f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f( 1.0f, -1.0f,  1.0f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f( 1.0f,  1.0f,  1.0f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-1.0f,  1.0f,  1.0f);
    glEnd();
    
    // Back face
    glBegin(GL_QUADS);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(-1.0f, -1.0f, -1.0f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(-1.0f,  1.0f, -1.0f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f( 1.0f,  1.0f, -1.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f( 1.0f, -1.0f, -1.0f);
    glEnd();
    
    // Top face
    glBegin(GL_QUADS);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-1.0f,  1.0f, -1.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-1.0f,  1.0f,  1.0f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f( 1.0f,  1.0f,  1.0f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f( 1.0f,  1.0f, -1.0f);
    glEnd();
    
    // Bottom face
    glBegin(GL_QUADS);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(-1.0f, -1.0f, -1.0f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f( 1.0f, -1.0f, -1.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f( 1.0f, -1.0f,  1.0f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(-1.0f, -1.0f,  1.0f);
    glEnd();
    
    // Right face
    glBegin(GL_QUADS);
    glTexCoord2f(1.0f, 0.0f); glVertex3f( 1.0f, -1.0f, -1.0f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f( 1.0f,  1.0f, -1.0f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f( 1.0f,  1.0f,  1.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f( 1.0f, -1.0f,  1.0f);
    glEnd();
    
    // Left face
    glBegin(GL_QUADS);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-1.0f, -1.0f, -1.0f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(-1.0f, -1.0f,  1.0f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(-1.0f,  1.0f,  1.0f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-1.0f,  1.0f, -1.0f);
    glEnd();
    
    glDisable(GL_TEXTURE_2D);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    
    gluLookAt(0.0, 0.0, 4.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);
    
    glPushMatrix();
    glRotatef(rotationAngle, 1.0f, 1.0f, 0.0f);
    
    // Use shader program
    glUseProgram(shaderProgram);
    glUniform1i(effectModeLocation, currentEffect);
    glUniform1f(timeLocation, rotationAngle * 0.01f);
    
    drawTexturedCube();
    
    glUseProgram(0);  // Disable shaders
    glPopMatrix();
    
    glutSwapBuffers();
}

void idle() {
    rotationAngle += autoRotateSpeed;
    glutPostRedisplay();
}

void keyboard(unsigned char key, int x, int y) {
    switch (key) {
        // Effect controls
        case '1':
            currentEffect = 0;
            std::cout << "Effect: " << effectNames[0] << std::endl;
            break;
        case '2':
            currentEffect = 1;
            std::cout << "Effect: " << effectNames[1] << std::endl;
            break;
        case '3':
            currentEffect = 2;
            std::cout << "Effect: " << effectNames[2] << std::endl;
            break;
        case '4':
            currentEffect = 3;
            std::cout << "Effect: " << effectNames[3] << std::endl;
            break;
        case '5':
            currentEffect = 4;
            std::cout << "Effect: " << effectNames[4] << std::endl;
            break;
        case '6':
            currentEffect = 5;
            std::cout << "Effect: " << effectNames[5] << std::endl;
            break;
        case '7':
            currentEffect = 6;
            std::cout << "Effect: " << effectNames[6] << std::endl;
            break;
        case '8':
            currentEffect = 7;
            std::cout << "Effect: " << effectNames[7] << std::endl;
            break;
        
        // Cycle through effects
        case ' ':
            currentEffect = (currentEffect + 1) % numEffects;
            std::cout << "Effect: " << effectNames[currentEffect] << std::endl;
            break;
        
        // Rotation speed controls
        case '+':
        case '=':
            autoRotateSpeed += 0.2f;
            std::cout << "Rotation speed: " << autoRotateSpeed << std::endl;
            break;
        case '-':
            autoRotateSpeed -= 0.2f;
            if (autoRotateSpeed < 0.0f) autoRotateSpeed = 0.0f;
            std::cout << "Rotation speed: " << autoRotateSpeed << std::endl;
            break;
        
        // Manual rotation
        case 'r':
        case 'R':
            rotationAngle += 5.0f;
            break;
        
        case 'p':
        case 'P':
            autoRotateSpeed = (autoRotateSpeed > 0.1f) ? 0.0f : 0.5f;
            std::cout << "Auto-rotation: " << (autoRotateSpeed > 0.0f ? "ON" : "OFF") << std::endl;
            break;
    }
    
    glutPostRedisplay();
}

void printControls() {
    std::cout << "\n=== Shader Colour Transformations ===" << std::endl;
    std::cout << "1: Original" << std::endl;
    std::cout << "2: Invert Colours" << std::endl;
    std::cout << "3: Grayscale" << std::endl;
    std::cout << "4: Sepia" << std::endl;
    std::cout << "5: Posterize" << std::endl;
    std::cout << "6: Vintage/Vignette" << std::endl;
    std::cout << "7: Neon/High Contrast" << std::endl;
    std::cout << "8: Dreamy/Soft" << std::endl;
    std::cout << "Space: Cycle through effects" << std::endl;
    std::cout << "+/-: Adjust rotation speed" << std::endl;
    std::cout << "R: Manual rotation step" << std::endl;
    std::cout << "P: Toggle auto-rotation" << std::endl;
    std::cout << "====================================\n" << std::endl;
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
    glutInitWindowSize(900, 700);
    glutCreateWindow("Shader Colour Transformations");
    
    // Initialize GLEW
    glewInit();
    if (glewIsSupported("GL_VERSION_2_0")) {
        std::cout << "OpenGL 2.0 supported!" << std::endl;
    } else {
        std::cout << "Warning: OpenGL 2.0 not fully supported" << std::endl;
    }
    
    glEnable(GL_DEPTH_TEST);
    
    createProceduralTexture();
    initShaders();
    
    glutDisplayFunc(display);
    glutIdleFunc(idle);
    glutKeyboardFunc(keyboard);
    glutReshapeFunc(reshape);
    
    printControls();
    
    glutMainLoop();
    return 0;
}

