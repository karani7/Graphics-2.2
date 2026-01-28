#include <GL/glew.h>
#include <GL/glut.h>
#include <iostream>

const char* vertexShaderSource = R"(
#version 120
varying vec3 normal;
varying vec3 pos;
void main() {
    normal = gl_NormalMatrix * gl_Normal;
    pos = vec3(gl_ModelViewMatrix * gl_Vertex);
    gl_Position = ftransform();
}
)";

const char* fragmentShaderSource = R"(
#version 120
varying vec3 normal;
varying vec3 pos;
void main() {
    vec3 n = normalize(normal);
    vec3 l = normalize(gl_LightSource[0].position.xyz - pos);
    vec3 v = normalize(-pos);
    vec3 r = reflect(-l, n);

    vec4 ambient = gl_FrontLightProduct[0].ambient;
    vec4 diffuse = gl_FrontLightProduct[0].diffuse * max(dot(n, l), 0.0);
    vec4 specular = gl_FrontLightProduct[0].specular * pow(max(dot(r, v), 0.0), gl_FrontMaterial.shininess);

    gl_FragColor = ambient + diffuse + specular;
}
)";

GLuint phongProgram;
bool usePhong = false;

void initShaders() {
    GLint success;
    GLchar infoLog[512];

    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);

    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);

    phongProgram = glCreateProgram();
    glAttachShader(phongProgram, vertexShader);
    glAttachShader(phongProgram, fragmentShader);
    glLinkProgram(phongProgram);
}

void init() {
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);

    GLfloat ambientLight[] = { 0.1f, 0.1f, 0.1f, 1.0f };
    GLfloat diffuseLight[] = { 0.8f, 0.8f, 0.8f, 1.0f };
    GLfloat specularLight[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    GLfloat position[] = { 1.0f, 1.0f, 1.0f, 0.0f };

    glLightfv(GL_LIGHT0, GL_AMBIENT, ambientLight);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuseLight);
    glLightfv(GL_LIGHT0, GL_SPECULAR, specularLight);
    glLightfv(GL_LIGHT0, GL_POSITION, position);

    GLfloat matAmbient[] = { 0.7f, 0.7f, 0.7f, 1.0f };
    GLfloat matDiffuse[] = { 0.8f, 0.5f, 0.2f, 1.0f };
    GLfloat matSpecular[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    GLfloat shininess[] = { 50.0f };

    glMaterialfv(GL_FRONT, GL_AMBIENT, matAmbient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, matDiffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, matSpecular);
    glMaterialfv(GL_FRONT, GL_SHININESS, shininess);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    gluLookAt(0.0, 0.0, 3.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);

    if (usePhong) {
        glUseProgram(phongProgram);
    } else {
        glUseProgram(0);
        glShadeModel(GL_SMOOTH); // Gouraud
    }

    glutSolidSphere(1.0, 20, 20);

    glutSwapBuffers();
}

void keyboard(unsigned char key, int x, int y) {
    if (key == 'p' || key == 'P') {
        usePhong = !usePhong;
        std::cout << "Shading mode: " << (usePhong ? "Phong (Per-pixel)" : "Gouraud (Per-vertex)") << std::endl;
        glutPostRedisplay();
    }
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Gouraud vs Phong Shading (Press 'P' to toggle)");
    
    glewInit();
    initShaders();
    init();
    
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    
    std::cout << "Press 'P' to toggle between Gouraud and Phong shading." << std::endl;
    
    glutMainLoop();
    return 0;
}
