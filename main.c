#include <GL/glut.h>
#include <math.h>
#include <stdio.h>

// Global Variables for Animation
float carX = -1.2f;
float cloudX = -0.7f;
float cloud2X = 0.5f;
bool isRed = true;
float speed = 0.012f;
int signalTimer = 0;

// --- EP1: Midpoint Circle Algorithm (Manual Implementation) ---
void drawCircleAlg(float x0, float y0, float r, bool solid) {
    if (solid) {
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x0, y0);
        for (int i = 0; i <= 360; i++) {
            float angle = i * 3.14159 / 180;
            glVertex2f(x0 + cos(angle) * r, y0 + sin(angle) * r);
        }
        glEnd();
    } else {
        glPointSize(2.0f);
        glBegin(GL_POINTS);
        int x = r * 500, y = 0; 
        int p = 1 - (int)(r * 500);
        while (x >= y) {
            glVertex2f(x0 + x/500.0, y0 + y/500.0);
            glVertex2f(x0 + y/500.0, y0 + x/500.0);
            glVertex2f(x0 - y/500.0, y0 + x/500.0);
            glVertex2f(x0 - x/500.0, y0 + y/500.0);
            glVertex2f(x0 - x/500.0, y0 - y/500.0);
            glVertex2f(x0 - y/500.0, y0 - x/500.0);
            glVertex2f(x0 + y/500.0, y0 - x/500.0);
            glVertex2f(x0 + x/500.0, y0 - y/500.0);
            y++;
            if (p <= 0) p = p + 2 * y + 1;
            else { x--; p = p + 2 * y - 2 * x + 1; }
        }
        glEnd();
    }
}

// --- EP1: Bresenham Line Algorithm (Manual Implementation) ---
void drawLineAlg(float x1, float y1, float x2, float y2) {
    glPointSize(2.0f);
    glBegin(GL_POINTS);
    float dx = fabs(x2 - x1), dy = fabs(y2 - y1);
    float x = x1, y = y1;
    float steps = (dx > dy) ? dx * 500 : dy * 500;
    float xInc = (x2 - x1) / steps;
    float yInc = (y2 - y1) / steps;

    for (int i = 0; i <= steps; i++) {
        glVertex2f(x, y);
        x += xInc;
        y += yInc;
    }
    glEnd();
}

// --- Environment Components ---
void drawCloud(float x, float y) {
    glColor3f(1.0f, 1.0f, 1.0f);
    drawCircleAlg(x, y, 0.05, true);
    drawCircleAlg(x + 0.06, y + 0.02, 0.06, true);
    drawCircleAlg(x + 0.12, y, 0.05, true);
}

void drawTree(float x, float y) {
    // Trunk
    glColor3f(0.4f, 0.2f, 0.1f);
    glBegin(GL_POLYGON);
        glVertex2f(x-0.02, y); glVertex2f(x+0.02, y);
        glVertex2f(x+0.02, y+0.15); glVertex2f(x-0.02, y+0.15);
    glEnd();
    // Leaves
    glColor3f(0.1f, 0.5f, 0.1f);
    drawCircleAlg(x, y+0.18, 0.07, true);
    drawCircleAlg(x-0.04, y+0.14, 0.06, true);
    drawCircleAlg(x+0.04, y+0.14, 0.06, true);
}

void drawBuilding(float x, float h, float r, float g, float b) {
    glColor3f(r, g, b);
    glBegin(GL_QUADS);
        glVertex2f(x, 0); glVertex2f(x+0.25, 0);
        glVertex2f(x+0.25, h); glVertex2f(x, h);
    glEnd();
    // Windows
    glColor3f(0.9, 0.9, 0.7);
    for(float wy = 0.05; wy < h-0.05; wy += 0.1) {
        glBegin(GL_QUADS);
            glVertex2f(x+0.04, wy); glVertex2f(x+0.09, wy);
            glVertex2f(x+0.09, wy+0.05); glVertex2f(x+0.04, wy+0.05);
            glVertex2f(x+0.16, wy); glVertex2f(x+0.21, wy);
            glVertex2f(x+0.21, wy+0.05); glVertex2f(x+0.16, wy+0.05);
        glEnd();
    }
}

void drawCar() {
    // Body
    glColor3f(0.8, 0.1, 0.1); // Main body
    glBegin(GL_POLYGON);
        glVertex2f(-0.2, -0.05); glVertex2f(0.2, -0.05);
        glVertex2f(0.2, 0.06); glVertex2f(-0.2, 0.06);
    glEnd();
    // Top roof
    glColor3f(0.6, 0.0, 0.0);
    glBegin(GL_POLYGON);
        glVertex2f(-0.15, 0.06); glVertex2f(0.15, 0.06);
        glVertex2f(0.1, 0.14); glVertex2f(-0.1, 0.14);
    glEnd();
    // Wheels (Using Algorithm)
    glColor3f(0, 0, 0);
    drawCircleAlg(-0.12, -0.06, 0.045, false); // Outline
    drawCircleAlg(0.12, -0.06, 0.045, false);
    drawCircleAlg(-0.12, -0.06, 0.015, true);  // Rim
    drawCircleAlg(0.12, -0.06, 0.015, true);
}

// --- Main Display ---
void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    // Sky Gradient
    glBegin(GL_QUADS);
        glColor3f(0.4, 0.6, 0.9); glVertex2f(-1, 0); glVertex2f(1, 0);
        glColor3f(0.2, 0.4, 0.8); glVertex2f(1, 1); glVertex2f(-1, 1);
    glEnd();

    // Grass
    glColor3f(0.2, 0.6, 0.2);
    glBegin(GL_QUADS); glVertex2f(-1,-1); glVertex2f(1,-1); glVertex2f(1,0); glVertex2f(-1,0); glEnd();

    // Road
    glColor3f(0.15, 0.15, 0.15);
    glBegin(GL_QUADS); glVertex2f(-1,-0.55); glVertex2f(1,-0.55); glVertex2f(1,-0.05); glVertex2f(-1,-0.05); glEnd();

    // Road Stripes (Bresenham)
    glColor3f(1, 1, 1);
    for(float i=-0.9; i<1.0; i+=0.5) drawLineAlg(i, -0.3, i+0.2, -0.3);

    // Environment Objects
    drawBuilding(-0.95, 0.6, 0.4, 0.4, 0.45);
    drawBuilding(-0.4, 0.7, 0.5, 0.4, 0.4);
    drawBuilding(0.1, 0.55, 0.4, 0.45, 0.5);
    
    drawTree(-0.6, 0);
    drawTree(0.0, 0);
    drawTree(0.8, 0);

    drawCloud(cloudX, 0.75);
    drawCloud(cloud2X, 0.85);

    // Traffic Light
    glColor3f(0.1, 0.1, 0.1);
    glBegin(GL_QUADS); glVertex2f(0.5, -0.05); glVertex2f(0.52, -0.05); glVertex2f(0.52, 0.3); glVertex2f(0.5, 0.3); glEnd(); // Pole
    glBegin(GL_QUADS); glVertex2f(0.47, 0.3); glVertex2f(0.55, 0.3); glVertex2f(0.55, 0.6); glVertex2f(0.47, 0.6); glEnd(); // Box
    
    // Light Logic
    if(isRed) glColor3f(1, 0, 0); else glColor3f(0.2, 0, 0);
    drawCircleAlg(0.51, 0.52, 0.04, true); // Red Light
    if(!isRed) glColor3f(0, 1, 0); else glColor3f(0, 0.2, 0);
    drawCircleAlg(0.51, 0.38, 0.04, true); // Green Light

    // Animated Car
    glPushMatrix();
    glTranslatef(carX, -0.35, 0);
    drawCar();
    glPopMatrix();

    glutSwapBuffers();
}

// --- Interaction & Animation ---
void keyboard(unsigned char key, int x, int y) {
    if (key == ' ') isRed = !isRed; // Space to toggle signal
    if (key == 'r' || key == 'R') carX = -1.3f; // Reset car
}

void timer(int v) {
    // Cloud Movement
    cloudX += 0.0015f; if (cloudX > 1.2) cloudX = -1.2;
    cloud2X += 0.001f; if (cloud2X > 1.2) cloud2X = -1.2;

    // Traffic Signal Auto-timer (Switch every 4 seconds approx)
    signalTimer++;
    if (signalTimer >= 250) {
        isRed = !isRed;
        signalTimer = 0;
    }

    // Car Movement Logic
    bool shouldStop = (isRed && carX >= 0.15 && carX <= 0.25);
    if (!shouldStop) {
        carX += speed;
    }
    if (carX > 1.3) carX = -1.3;

    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(1200, 700);
    glutCreateWindow("Detailed City Traffic - Midpoint & Bresenham");
    gluOrtho2D(-1, 1, -1, 1);
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(0, timer, 0);
    glutMainLoop();
    return 0;
}
