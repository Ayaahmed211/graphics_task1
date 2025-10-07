#include <GL/freeglut.h>
#include <math.h>

// ---------------------------------------------------------
// Function declarations
// ---------------------------------------------------------
void drawHouse();
void drawTree();
void drawSun();
void drawCar();
void drawCloud();
void drawBench();   // <-- Added function
void display();
void init();
void keyboard(unsigned char key, int x, int y);

// ---------------------------------------------------------
// 1️⃣ House
// ---------------------------------------------------------
void drawHouse() {
    // Main body
    glColor3f(0.8f, 0.5f, 0.2f);
    glBegin(GL_POLYGON);
        glVertex2f(-0.8f, -0.5f);
        glVertex2f(-0.4f, -0.5f);
        glVertex2f(-0.4f, -0.1f);
        glVertex2f(-0.8f, -0.1f);
    glEnd();

    // Roof
    glColor3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_TRIANGLES);
        glVertex2f(-0.85f, -0.1f);
        glVertex2f(-0.35f, -0.1f);
        glVertex2f(-0.6f, 0.2f);
    glEnd();

    // Door
    glColor3f(0.4f, 0.2f, 0.0f);
    glBegin(GL_POLYGON);
        glVertex2f(-0.65f, -0.5f);
        glVertex2f(-0.55f, -0.5f);
        glVertex2f(-0.55f, -0.25f);
        glVertex2f(-0.65f, -0.25f);
    glEnd();
}

// ---------------------------------------------------------
// 2️⃣ Tree
// ---------------------------------------------------------
void drawTree() {
    // Trunk
    glColor3f(0.4f, 0.2f, 0.0f);
    glBegin(GL_POLYGON);
        glVertex2f(0.0f, -0.5f);
        glVertex2f(0.1f, -0.5f);
        glVertex2f(0.1f, -0.2f);
        glVertex2f(0.0f, -0.2f);
    glEnd();

    // Leaves
    glColor3f(0.0f, 0.8f, 0.0f);
    glBegin(GL_TRIANGLES);
        glVertex2f(-0.1f, -0.2f);
        glVertex2f(0.2f, -0.2f);
        glVertex2f(0.05f, 0.1f);
    glEnd();
}

// ---------------------------------------------------------
// 3️⃣ Sun
// ---------------------------------------------------------
void drawSun() {
    glColor3f(1.0f, 1.0f, 0.0f);
    glBegin(GL_POLYGON);
    for (int i = 0; i <= 360; i++) {
        float rad = i * 3.14159f / 180.0f;
        glVertex2f(0.95f + 0.15f * cos(rad), 0.8f + 0.15f * sin(rad));
    }
    glEnd();

    // Rays
    glColor3f(1.0f, 0.9f, 0.0f);
    glBegin(GL_LINES);
    for (int i = 0; i < 360; i += 30) {
        float rad = i * 3.14159f / 180.0f;
        glVertex2f(0.95f + 0.15f * cos(rad), 0.8f + 0.15f * sin(rad));
        glVertex2f(0.95f + 0.25f * cos(rad), 0.8f + 0.25f * sin(rad));
    }
    glEnd();
}

// ---------------------------------------------------------
// 4️⃣ Car
// ---------------------------------------------------------
void drawCar() {
    // Body
    glColor3f(0.2f, 0.2f, 0.8f);
    glBegin(GL_POLYGON);
        glVertex2f(-0.3f, -0.5f);
        glVertex2f(0.3f, -0.5f);
        glVertex2f(0.3f, -0.35f);
        glVertex2f(-0.3f, -0.35f);
    glEnd();

    // Top
    glColor3f(0.0f, 0.0f, 0.6f);
    glBegin(GL_POLYGON);
        glVertex2f(-0.2f, -0.35f);
        glVertex2f(0.2f, -0.35f);
        glVertex2f(0.1f, -0.2f);
        glVertex2f(-0.1f, -0.2f);
    glEnd();

    // Wheels
    glColor3f(0.0f, 0.0f, 0.0f);
    for (int k = 0; k < 2; k++) {
        float cx = (k == 0) ? -0.2f : 0.2f;
        float cy = -0.5f;
        glBegin(GL_POLYGON);
        for (int i = 0; i < 360; i++) {
            float rad = i * 3.14159f / 180.0f;
            glVertex2f(cx + 0.05f * cos(rad), cy + 0.05f * sin(rad));
        }
        glEnd();
    }
}

// ---------------------------------------------------------
// 5️⃣ Cloud
// ---------------------------------------------------------
void drawCloud() {
    glColor3f(1.0f, 1.0f, 1.0f);
    for (float i = 0; i < 3; i++) {
        glBegin(GL_POLYGON);
        for (int j = 0; j < 360; j++) {
            float rad = j * 3.14159f / 180.0f;
            glVertex2f(-0.6f + i * 0.1f + 0.08f * cos(rad),
                       0.7f + 0.05f * sin(rad));
        }
        glEnd();
    }
}

// ---------------------------------------------------------
// 6️⃣ Bench (NEW)
// ---------------------------------------------------------
void drawBench() {
    // Seat
    glColor3f(0.6f, 0.3f, 0.0f);
    glBegin(GL_POLYGON);
        glVertex2f(0.4f, -0.38f);
        glVertex2f(0.7f, -0.38f);
        glVertex2f(0.7f, -0.35f);
        glVertex2f(0.4f, -0.35f);
    glEnd();

    // Legs
    glColor3f(0.4f, 0.2f, 0.0f);
    glBegin(GL_POLYGON);
        glVertex2f(0.42f, -0.5f);
        glVertex2f(0.44f, -0.5f);
        glVertex2f(0.44f, -0.38f);
        glVertex2f(0.42f, -0.38f);
    glEnd();

    glBegin(GL_POLYGON);
        glVertex2f(0.66f, -0.5f);
        glVertex2f(0.68f, -0.5f);
        glVertex2f(0.68f, -0.38f);
        glVertex2f(0.66f, -0.38f);
    glEnd();

    // Optional backrest
    glColor3f(0.5f, 0.25f, 0.1f);
    glBegin(GL_POLYGON);
        glVertex2f(0.4f, -0.35f);
        glVertex2f(0.7f, -0.35f);
        glVertex2f(0.7f, -0.32f);
        glVertex2f(0.4f, -0.32f);
    glEnd();
}

// ---------------------------------------------------------
// Display
// ---------------------------------------------------------
void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    // Ground
    glColor3f(0.0f, 0.8f, 0.0f);
    glBegin(GL_POLYGON);
        glVertex2f(-1.0f, -0.5f);
        glVertex2f(1.0f, -0.5f);
        glVertex2f(1.0f, -1.0f);
        glVertex2f(-1.0f, -1.0f);
    glEnd();

    drawHouse();
    drawTree();
    drawSun();
    drawCar();
    drawBench();   // <-- Draw bench beside car
    drawCloud();

    glFlush();
}

// ---------------------------------------------------------
// Initialization
// ---------------------------------------------------------
void init() {
    glClearColor(0.6f, 0.9f, 1.0f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-1.0, 0.9, -1.0, 1.0);
}

// ---------------------------------------------------------
// Keyboard
// ---------------------------------------------------------
void keyboard(unsigned char key, int x, int y) {
    if (key == 27) exit(0); // ESC
}

// ---------------------------------------------------------
// Main
// ---------------------------------------------------------
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutCreateWindow("2D Scene - Team of 5 Members");
    init();
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutMainLoop();
    return 0;
}
