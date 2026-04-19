#include <GL/glut.h>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <math.h>
#include <ctime>
#define _USE_MATH_DEFINES
#include <cmath>
// Window dimensions
const int WIDTH = 800;
const int HEIGHT = 600;
bool S_isNight = true;
bool isDay = true;
bool NA_isNight = false;


float cloudOffset1 = 0.0f;
float cloudOffset2 = 100.0f;
float cloudOffset3 = 200.0f;
float timeOfDay = 0.0f; // 0 = day, 1 = night
int lastTime = 0;
// Scene identifiers
const int SCENE_MURSHED = 1;
const int SCENE_SAMIRA  = 2;
const int SCENE_CAR     = 3;
const int SCENE_NABIN   = 4;
const int SCENE_NAWAZIS = 5;
int currentScene = SCENE_MURSHED;



// Forward declarations
void display();
void keyboard(unsigned char key, int x, int y);
void updateAll(int value);

// Murshed scene
void M_init();
void M_display();
void M_keyboard(unsigned char key, int x, int y);
void M_update(int value);

// Samira scene
void S_init();
void S_display();
void S_keyboard(unsigned char key, int x, int y);
void S_update(int value);

// Car/Mosque scene
void C_init();
void C_display();
void C_keyboard(unsigned char key, int x, int y);
void C_update(int value);

// Nabin scene
void N_init();
void N_display();
void N_keyboard(unsigned char key, int x, int y);
void N_update(int value);

void NA_init();
void NA_display();
void NA_keyboard(unsigned char key, int x, int y);
void NA_update(int value);

// draw a GLUT bitmap string at window coords (x,y)
void renderBitmapString(float x, float y, void *font, const char *s) {
  glRasterPos2f(x, y);
  for (const char* c = s; *c; ++c)
    glutBitmapCharacter(font, *c);
}
// instruction text for scenes 1–5
const char* sceneInstructions[] = {
  "", // dummy for index 0
  "1: Murshed  |  J: Toggle Day/Night",
  "2: Samira  |  N: Night  |  D: Day",
  "3: Nur Islam  |  A: Toggle Day/Night",
  "4: Nabin  |  N/E: Night/Day  |  P/R: Pause/Resume Plane",
  "5: Nawazis  |  J: Toggle Day/Night"
};


int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(WIDTH, HEIGHT);
    glutCreateWindow("Merged Graphics Scenes");

    // Initialize all scenes
    M_init();
    S_init();
    C_init();
    N_init();
    NA_init();


    // Register callbacks
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(0, updateAll, 0);

    // Setup orthographic projection
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, WIDTH, 0.0, HEIGHT);

    glutMainLoop();
    return 0;
}

void display() {
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glClear(GL_COLOR_BUFFER_BIT);
    switch (currentScene) {
        case SCENE_MURSHED: M_display(); break;
        case SCENE_SAMIRA:  S_display(); break;
        case SCENE_CAR:     C_display(); break;
        case SCENE_NABIN:   N_display(); break;
        case SCENE_NAWAZIS: NA_display(); break;

        default:            break;
    }
     glDisable(GL_DEPTH_TEST);
  glColor3f(1.0f, 1.0f, 1.0f);
  renderBitmapString(
    10.0f,                // x pos
    HEIGHT - 20.0f,       // y pos (20px from top)
    GLUT_BITMAP_HELVETICA_18,
    sceneInstructions[currentScene]
  );

    glutSwapBuffers();
}

void keyboard(unsigned char key, int x, int y) {
    // Switch scenes with keys 1-4
    if (key >= '1' && key <= '5') {
        currentScene = key - '0';
    } else {
        // Delegate to active scene
        switch (currentScene) {
            case SCENE_MURSHED: M_keyboard(key, x, y); break;
            case SCENE_SAMIRA:  S_keyboard(key, x, y); break;
            case SCENE_CAR:     C_keyboard(key, x, y); break;
            case SCENE_NABIN:   N_keyboard(key, x, y); break;
            case SCENE_NAWAZIS: NA_keyboard(key, x, y); break;
            default:            break;
        }
    }
    glutPostRedisplay();
}

void updateAll(int value) {
    switch (currentScene) {
        case SCENE_MURSHED: M_update(value); break;
        case SCENE_SAMIRA:  S_update(value); break;
        case SCENE_CAR:     C_update(value); break;
        case SCENE_NABIN:   N_update(value); break;
        case SCENE_NAWAZIS: NA_update(value); break;

        default:            break;
    }
    glutPostRedisplay();
    glutTimerFunc(16, updateAll, 0);
}

// ----- Scene implementations -----

// Murshed scene implementation


// Murshed scene implementation (cleaned)

// Constants and globals
#define STAR_COUNT 50
static float starX[STAR_COUNT];
static float starY[STAR_COUNT];
static bool starsInitialized = false;

static float carLtoR[10] = {80, 120, 160, 200, 240, 280, 320, 360, 400, 440};
static float carRtoL[10] = {700, 660, 620, 580, 540, 500, 460, 420, 380, 340};

static bool isNight = false;

// Helper to draw a colored rectangle
void drawRectangle(float x1, float y1, float x2, float y2, float r, float g, float b) {
    glColor3f(r, g, b);
    glBegin(GL_QUADS);
      glVertex2f(x1, y1);
      glVertex2f(x2, y1);
      glVertex2f(x2, y2);
      glVertex2f(x1, y2);
    glEnd();
}

void M_drawCircle(float cx, float cy, float radius, float r, float g, float b) {
    glColor3f(r, g, b);
    glBegin(GL_POLYGON);
    for (int i = 0; i < 100; ++i) {
        float theta = 2.0f * 3.14159f * i / 100.0f;
        glVertex2f(cx + radius * cos(theta), cy + radius * sin(theta));
    }
    glEnd();
}

void drawWindow(float x, float y, float w, float h) {
    drawRectangle(x, y, x + w, y + h, 0.8f, 0.9f, 1.0f);
}

void drawHeadlight(float x, float y) {
    M_drawCircle(x, y, 2, 1.0f, 1.0f, 0.0f);
}

void drawTaillight(float x, float y) {
    M_drawCircle(x, y, 2, 1.0f, 0.0f, 0.0f);
}

void drawCar(float x, float y, float r, float g, float b, bool leftToRight) {
    drawRectangle(x, y, x + 20, y + 8, r, g, b);
    drawWindow(x + 4, y + 3, 5, 4);
    drawWindow(x + 11, y + 3, 5, 4);
    M_drawCircle(x + 4, y - 2, 2, 0, 0, 0);
    M_drawCircle(x + 16, y - 2, 2, 0, 0, 0);

    if (leftToRight) {
        drawHeadlight(x + 21, y + 4);
        drawTaillight(x - 1, y + 4);
    } else {
        drawHeadlight(x - 1, y + 4);
        drawTaillight(x + 21, y + 4);
    }
}

void drawSky() {
    float r = isNight ? 0.05f : 0.53f;
    float g = isNight ? 0.05f : 0.81f;
    float b = isNight ? 0.20f : 0.92f;
    drawRectangle(0, 0, WIDTH, HEIGHT, r, g, b);
}

void drawNightStars() {
    if (!isNight) return;
    if (!starsInitialized) {
        srand(static_cast<unsigned>(std::time(nullptr)));
        for (int i = 0; i < STAR_COUNT; ++i) {
            starX[i] = rand() % WIDTH;
            starY[i] = 400 + rand() % 200;
        }
        starsInitialized = true;
    }
    glColor3f(1.0f, 1.0f, 1.0f);
    glPointSize(2);
    glBegin(GL_POINTS);
    for (int i = 0; i < STAR_COUNT; ++i) {
        glVertex2f(starX[i], starY[i]);
    }
    glEnd();
}

void drawWater() {
    glColor3f(0.0f, 0.4f, 0.7f);
    glBegin(GL_QUADS);
        glVertex2f(0, 180);
        glVertex2f(WIDTH, 180);
        glVertex2f(WIDTH, 0);
        glVertex2f(0, 0);
    glEnd();
}

void drawLand() {
    glColor3f(0.3f, 0.2f, 0.1f);
    glBegin(GL_QUADS);
        glVertex2f(0, 180);
        glVertex2f(80, 180);
        glVertex2f(80, 230);
        glVertex2f(0, 230);

        glVertex2f(720, 180);
        glVertex2f(800, 180);
        glVertex2f(800, 230);
        glVertex2f(720, 230);
    glEnd();
}

void drawBridgeRoad() {
    glColor3f(0.2f, 0.2f, 0.2f);
    glBegin(GL_QUADS);
        glVertex2f(0, 230);
        glVertex2f(800, 230);
        glVertex2f(800, 250);
        glVertex2f(0, 250);
    glEnd();
}

void drawPillars() {
    glColor3f(0.8f, 0.1f, 0.1f);
    float baseY = 180, topY = 400;
    glBegin(GL_QUADS);
        glVertex2f(200, baseY);
        glVertex2f(220, baseY);
        glVertex2f(220, topY);
        glVertex2f(200, topY);

        glVertex2f(580, baseY);
        glVertex2f(600, baseY);
        glVertex2f(600, topY);
        glVertex2f(580, topY);
    glEnd();
}

void drawMainCable() {
    glColor3f(0.8f, 0.1f, 0.1f);
    glLineWidth(3.0f);
    glBegin(GL_LINE_STRIP);
    for (float x = 80; x <= 720; x += 2) {
        float y = -0.001f * (x - 400) * (x - 400) + 400;
        glVertex2f(x, y);
    }
    glEnd();
}

void drawVerticalCables() {
    glColor3f(0.8f, 0.1f, 0.1f);
    glLineWidth(1.5f);
    for (float x = 100; x <= 700; x += 20) {
        float y = -0.001f * (x - 400) * (x - 400) + 400;
        glBegin(GL_LINES);
            glVertex2f(x, y);
            glVertex2f(x, 250);
        glEnd();
    }
}
void drawCars() {
    for (int i = 0; i < 10; ++i) {
        float r = (i % 3 == 0) ? 1.0f : (i % 3 == 1) ? 0.0f : 0.0f;
        float g = (i % 3 == 0) ? 0.0f : (i % 3 == 1) ? 1.0f : 0.0f;
        float b = (i % 3 == 0) ? 0.0f : (i % 3 == 1) ? 0.0f : 1.0f;

        drawCar(carLtoR[i], 252, r, g, b, true);    // Top lane: left to right
        drawCar(carRtoL[i], 240, b, r, g, false);   // Bottom lane: right to left
    }
}

void drawpillarBase() {
    glColor3f(0.8f, 0.1f, 0.1f);
    glBegin(GL_QUADS);
        glVertex2f(190, 180);
        glVertex2f(230, 180);
        glVertex2f(230, 170);
        glVertex2f(190, 170);

        glVertex2f(570, 180);
        glVertex2f(610, 180);
        glVertex2f(610, 170);
        glVertex2f(570, 170);
    glEnd();
}

void drawroadBase() {
    glColor3f(0.8f, 0.1f, 0.1f);
    glBegin(GL_QUADS);
        glVertex2f(80, 230);
        glVertex2f(470, 230);
        glVertex2f(470, 220);
        glVertex2f(80, 220);

        glVertex2f(720, 230);
        glVertex2f(470, 230);
        glVertex2f(470, 220);
        glVertex2f(720, 220);
    glEnd();
}

void drawendPillars() {
    glColor3f(0.5f, 0.5f, 0.5f);
    glBegin(GL_QUADS);
        glVertex2f(80, 180);
        glVertex2f(90, 180);
        glVertex2f(90, 310);
        glVertex2f(80, 310);

        glVertex2f(710, 180);
        glVertex2f(720, 180);
        glVertex2f(720, 310);
        glVertex2f(710, 310);
    glEnd();
}

// Initialization: seed RNG and set clear color
void M_init() {
    srand(static_cast<unsigned>(std::time(nullptr)));
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
}

// Render the scene (glClear happens in the common display())
void M_display() {
    drawSky();
    drawNightStars();
    drawWater();
    drawLand();
    drawBridgeRoad();
    drawCars();
    drawPillars();
    drawMainCable();
    drawVerticalCables();
    drawpillarBase();
    drawroadBase();
    drawendPillars();
    glFlush();
}

// Toggle day/night on 'J'
void M_keyboard(unsigned char key, int x, int y) {
    if (key == 'j' || key == 'J') {
        isNight = !isNight;
        glutPostRedisplay();
    }
}

// Update car positions; rely on global timer in updateAll()
void M_update(int value) {
    for (int i = 0; i < 10; ++i) {
        carLtoR[i] += 2;
        if (carLtoR[i] > WIDTH)      carLtoR[i] = -40 - i * 40;
        carRtoL[i] -= 2;
        if (carRtoL[i] < -40)        carRtoL[i] = WIDTH + i * 40;
    }
    glutPostRedisplay();
}

// Samira scene implementation


float cloudX     = 0.0f;
// float cloudSpeed = 0.01f;    // too slow
float cloudSpeed = 1.0f;    // Initial X position
float cloudY = 500.0f; // Fixed Y position



void S_init() {
    // Seed for cloud randomness (if needed elsewhere)
    srand(static_cast<unsigned>(std::time(nullptr)));
    // White background by default
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    // Orthographic projection matching window
}
void drawBackground()
{
    // Sand
    glBegin(GL_QUADS);
    glColor3f(0.85f, 0.66f, 0.39f);
    glVertex2f(0, 0);
    glVertex2f(800, 0);
    glVertex2f(800, 200);
    glVertex2f(0, 200);
    glEnd();

    //Sky
    glBegin(GL_QUADS);
    glColor3f(0.5f, 0.8f, 1.0f);
    glVertex2f(0, 200);
    glVertex2f(800, 200);
    glVertex2f(800, 600);
    glVertex2f(0, 600);
    glEnd();

}
//Cloud
void S_drawCircle(float cx, float cy, float r, int num_segments)
{
    glBegin(GL_POLYGON);
    for (int i = 0; i < num_segments; i++)
    {
        float theta = 2.0f * M_PI * float(i) / float(num_segments);
        float dx = r * cosf(theta);
        float dy = r * sinf(theta);
        glVertex2f(cx + dx, cy + dy);
    }
    glEnd();
}

void S_drawCloud(float x, float y, float scale)
{
    glColor3f(1.0f, 1.0f, 1.0f); // White color for cloud

    S_drawCircle(x, y, 20 * scale, 100);
    S_drawCircle(x + 20 * scale, y + 10 * scale, 25 * scale, 100);
    S_drawCircle(x + 40 * scale, y, 20 * scale, 100);
    S_drawCircle(x + 10 * scale, y - 10 * scale, 18 * scale, 100);
    S_drawCircle(x + 30 * scale, y - 10 * scale, 18 * scale, 100);
}


void drawSun()
{
    float x = 700, y = 500; //sun
    float radius = 40;
    int triangleAmount = 100;

    glColor3f(1.0f, 0.75f, 0.0f);
    glBegin(GL_POLYGON);
    for (int i = 0; i < triangleAmount; ++i)
    {
        float angle = 2.0f * M_PI * i / triangleAmount;
        glVertex2f(x + radius * cos(angle), y + radius * sin(angle));
    }
    glEnd();
}


void drawPyramids()
{


//small pyramid
//Front side
    glBegin(GL_TRIANGLES);
    glColor3f(0.83f, 0.63f, 0.31f);
    glVertex2f(549.45104114468, 327.0442759732931);
    glVertex2f(430.3821286189094, 185.9934103658412);
    glVertex2f(521.9735997925791, 178.6660926719476);
    glEnd();
//shadowed side
    glBegin(GL_TRIANGLES);
    glColor3f(0.55f, 0.43f, 0.22f);
    glVertex2f(549.45104114468, 327.0442759732931);
    glVertex2f(521.9735997925791, 178.6660926719476);
    glVertex2f(704.2406274281818, 188.7411545010513);
    glEnd();
//big pyramid
//front side
    glBegin(GL_TRIANGLES);
    glColor3f(0.83f, 0.63f, 0.31f);
    glVertex2f(413.8956638076488, 411.3084294530696);
    glVertex2f(208.7307683786287, 187.8252397893146);
    glVertex2f(340.6224868687131, 170.4228602663173);
    glEnd();
    //shadowed side
    glBegin(GL_TRIANGLES);
    glColor3f(0.63f, 0.48f, 0.24f);
    glVertex2f(413.8956638076488, 411.3084294530696);
    glVertex2f(340.6224868687131, 170.4228602663173);
    glVertex2f(649.28574472398, 185.0774956541045);
    glEnd();

//medium pyramid
//front side
    glBegin(GL_TRIANGLES);
    glColor3f(0.83f, 0.63f, 0.31f);
    glVertex2f(314.9768749400855, 384.7469028127053);
    glVertex2f(118.9711266284323, 196.0684721949449);
    glVertex2f(205.9830242434186, 173.1706044015274);
    glEnd();

    //shadowed side
    glBegin(GL_TRIANGLES);
    glColor3f(0.68f, 0.50f, 0.24f);
    glVertex2f (314.9768749400855, 384.7469028127053);
    glVertex2f(205.9830242434186, 173.1706044015274);
    glVertex2f(545.7873822977332, 177.7501779602109);
    glEnd();

    //small pyramid1
    //front
    glBegin(GL_TRIANGLES);
    glColor3f(0.83f, 0.63f, 0.31f);
    glVertex2f(124.4666148988525, 256.5188431695672);
    glVertex2f(9.0613612200286, 178.6660926719476);
    glVertex2f(74.0913057533342, 166.7592014193704);
    glEnd();

    //shadowed
    glBegin(GL_TRIANGLES);
    glColor3f(0.68f, 0.50f, 0.24f);
    glVertex2f(124.4666148988525, 256.5188431695672);
    glVertex2f(74.0913057533342, 166.7592014193704);
    glVertex2f(216.0580860725222, 168.5910308428439);
    glEnd();

    //small pyramid2
    //front
    glBegin(GL_TRIANGLES);
    glColor3f(0.83f, 0.63f, 0.31f);
    glVertex2f(318.6405337870323, 254.6870137460937);
    glVertex2f(227.0490626133626, 175.0024338250008);
    glVertex2f(271.0129687767241, 166.7592014193704);
    glEnd();

    //shadowed
    glBegin(GL_TRIANGLES);
    glColor3f(0.63f, 0.48f, 0.24f);
    glVertex2f(318.6405337870323, 254.6870137460937);
    glVertex2f(271.0129687767241, 166.7592014193704);
    glVertex2f(406.5683461137552, 167.6751161311072);
    glEnd();


    //small pyramid3
    //front
    glBegin(GL_TRIANGLES);
    glColor3f(0.83f, 0.63f, 0.31f);
    glVertex2f(490.8324995935313, 260.1825020165139);
    glVertex2f(406.5683461137552, 175.0024338250008);
    glVertex2f(459.6913993944837, 166.7592014193704);
    glEnd();

    //shadowed
    glBegin(GL_TRIANGLES);
    glColor3f(0.55f, 0.43f, 0.22f);
    glVertex2f(490.8324995935313, 260.1825020165139);
    glVertex2f(459.6913993944837, 166.7592014193704);
    glVertex2f(587.9194590376212, 166.7592014193704);
    glEnd();

}
void S_drawBackgroundNight()
{
    // Sky (Night)
    glBegin(GL_QUADS);
    glColor3f(0.0f, 0.0f, 0.2f);
    glVertex2f(0, 200);
    glVertex2f(800, 200);
    glColor3f(0.05f, 0.05f, 0.2f);
    glVertex2f(800, 600);
    glVertex2f(0, 600);
    glEnd();

    // Dark sand
    glBegin(GL_QUADS);
    glColor3f(0.40f, 0.32f, 0.20f);
    glVertex2f(0, 0);
    glVertex2f(800, 0);
    glVertex2f(800, 200);
    glVertex2f(0, 200);
    glEnd();

    // Stars
    glColor3f(1.0f, 1.0f, 1.0f);
    glPointSize(2.0f);
    glBegin(GL_POINTS);
    for (int i = 0; i < 70; i++)
    {
        glVertex2f(rand() % 800, 300 + rand() % 300);
    }
    glEnd();
    //Moon
}
void drawMoon()
{
    float cx = 700, cy = 500, radius = 30;
    int triangleAmount = 40;
    float angle;

    glColor3f(1.0f, 1.0f, 0.8f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= triangleAmount; i++)
    {
        angle = i * 2.0f * M_PI / triangleAmount;
        glVertex2f(
            cx + cos(angle) * radius,
            cy + sin(angle) * radius
        );
    }
    glEnd();

}

void moveCloud()
{
    cloudX += cloudSpeed;
    if (cloudX > 900)
        cloudX = -800;
    glutPostRedisplay();
}


void S_display() {
    // Clear the frame
    glClear(GL_COLOR_BUFFER_BIT);

    // Draw day or night sky & celestial body
    if (S_isNight) {
        S_drawBackgroundNight();  // Uses all original vertices
        drawMoon();             // Uses all original vertices
    } else {
        drawBackground();       // Uses all original vertices
        drawSun();              // Uses all original vertices
    }

    // Draw moving clouds (exact original positions & shapes)
    S_drawCloud(cloudX +  50, 520, 1.0f);
    S_drawCloud(cloudX + 200, 550, 0.8f);
    S_drawCloud(cloudX + 380, 500, 1.2f);
    S_drawCloud(cloudX + 520, 540, 0.9f);
    S_drawCloud(cloudX + 680, 510, 0.7f);
    drawPyramids();
    // Flush to screen
    glFlush();
}

void S_keyboard(unsigned char key, int x, int y) {
    switch (key) {
        case 'n': case 'N':
            S_isNight = true;
            break;
        case 'd': case 'D':
            S_isNight = false;
            break;
        default:
            break;
    }
    glutPostRedisplay();
}

void S_update(int value) {
    // Move clouds
    cloudX += cloudSpeed;
    if (cloudX > 900)
        cloudX = -800;
    // Request redraw (common timer already set in updateAll)
    glutPostRedisplay();
}



// Car/Mosque scene implementation
// Car/Mosque scene implementation
static float carPosX = -400.0f;
static float carSpeed = 1.0f;


void C_init() {
    // Background color setup (from initGL)
    glClearColor(0.6f, 0.8f, 1.0f, 1.0f); // light sky blue
}
void Semicircle(float radius, float xc, float yc, float r, float g, float b) {
    glBegin(GL_POLYGON);
    glColor3ub(r, g, b);
    glVertex2f(xc, yc);
    for (int i = 0; i <= 100; ++i) {
        float angle = i * 2.0f * M_PI / 200.0f;
        float x = xc + (radius * cos(angle));
        float y = yc + (radius * sin(angle));
        glVertex2f(x, y);
    }
    glEnd();
}


void circle(float radius, float xc, float yc, float r, float g, float b) {
    glBegin(GL_POLYGON);
    glColor3ub(r, g, b);
    glVertex2f(xc, yc);
    for (int i = 0; i <= 200; ++i) {
        float angle = i * 2.0f * M_PI / 200.0f;
        float x = xc + (radius * cos(angle));
        float y = yc + (radius * sin(angle));
        glVertex2f(x, y);
    }
    glEnd();
}

void whitespace()

{
	glColor3f(1.0f, 1.0f, 1.0f);   // White color
	glBegin(GL_POLYGON);
	glVertex2f(0,0);
	glVertex2f(0.0390437131324f, 85.0804518434804f);
	glVertex2f(144.9861504234235f, 109.004932642282f);
	glVertex2f(657.1511601710694, 109.5844374726423);
	glVertex2f(800.15736392937, 85.4740482065111);
	glVertex2f(800, 0);
	glEnd();

}
void sidespace()
{
	glColor3ub(255,116,12);   // White color
	glBegin(GL_POLYGON);
	glVertex2f(0.0390437131324f, 85.0804518434804f);
	glVertex2f(144.9861504234235f, 109.004932642282f);
	glVertex2f(1.4150820335478, 118.3666399547178);
	glEnd();

	glColor3ub(255,116,12);   // White color
	glBegin(GL_POLYGON);
	glVertex2f(657.1511601710694, 109.5844374726423);
	glVertex2f(798.4773695441299f, 116.11322129281f);
	glVertex2f(800.15736392937f, 85.4740482065111f);
	glEnd();


	glColor3ub(255,116,12);   // White color
	glBegin(GL_POLYGON);
	glVertex2f(0.4711661199139, 107.9521585324209);
	glVertex2f(0, 140);
	glVertex2f(799.0333313687916f, 136.9853227703267f);
	glVertex2f(799.1096088946613, 110.4303101942105);
	glEnd();
}

void mosque()
{
    glColor3ub(255,144,66);   // White color
	glBegin(GL_POLYGON);
	glVertex2f(27.0349802101765f, 137.9445401158792f);
	glVertex2f(27.0349802101765f, 251.4506183991511f);
	glVertex2f(348.2189317351321f, 251.9149035629619f);
	glVertex2f(348.2342655785512f, 138.0929058013993f);
	glEnd();

    glColor3ub(255,144,66);   // White color
	glBegin(GL_POLYGON);
	glVertex2f(450.9806474039301f, 137.6279900465334f);
	glVertex2f(451.796695344001f, 251.1150752725459f);
	glVertex2f(772.6571925990568f, 247.1928438262664f);
	glVertex2f(770.3329611800621f, 133.7786120613812f);
	glEnd();

	 glColor3ub(255,144,66);   // White color
	glBegin(GL_POLYGON);
	glVertex2f(316.5506289427915f, 251.269836594422f);
	glVertex2f(314.8136635370383f, 319.8098570046391f);
	glVertex2f(483.4076030285885f, 319.8098570046391f);
	glVertex2f(483.8643806737574f, 251.269836594422f);
	glEnd();


	Semicircle(83.0f,398.7421571449284f, 321.0163148722646f-3,229, 231, 233);



	glColor3ub(208, 211, 212);   // White color
	glBegin(GL_POLYGON);
	glVertex2f(348.2342655785512f, 138.0929058013993f);
	glVertex2f(450.9806474039301f, 137.6279900465334f);
	glVertex2f(451.796695344001f, 251.1150752725459f);
	glVertex2f(348.2189317351321f, 251.9149035629619f);
	glEnd();

	Semicircle(50.0f,400, 250,208, 211, 212);
}

void minar1()
{
    glColor3ub(255,144,66);   // White color
	glBegin(GL_POLYGON);
	glVertex2f(27.8038962099611, 249.4960207694543);
	glVertex2f(67.1432962006924, 249.9877632693384);
	glVertex2f(67.7969846718489f, 300.937933977646f);
	glVertex2f(29.5858698775381f, 299.8910541202677f);
	glEnd();

	  glColor3ub(255,144,66);   // White color
	glBegin(GL_POLYGON);

    glVertex2f(29.5858698775381, 299.8910541202677);
	glVertex2f(67.7969846718489, 300.937933977646);
	glVertex2f(75.5029186987228, 318.3399707532337);
	glVertex2f(21.210831018511, 319.7817714104568);
	glEnd();

	Semicircle(27.0f,48.8261437488583f, 318.2637205160183f,229, 231, 233);
}
void Leftminar()
{
glColor3ub(208,211,212);   // White color


	Semicircle(45.0f,228.2013911989222, 250.6651813830024,229, 231, 233);
}

void rightminar()
{
glColor3ub(208,211,212);   // White color


	Semicircle(45.0f,572.7700730213354f, 249.8079791078563f,229, 231, 233);
}
void minar2()
{
    glColor3ub(255,144,66);   // White color
	glBegin(GL_POLYGON);
	glVertex2f(732.5443056902976, 247.1372725227648);
	glVertex2f(767.8365368759688, 246.7407305993303);
	glVertex2f(768.9298123387749f, 301.6329983696891f);
	glVertex2f(732.499512690744f, 300.4385623156553f);
	glEnd();

	  glColor3ub(255,144,66);   // White color
	glBegin(GL_POLYGON);

    glVertex2f(732.499512690744f, 300.4385623156553f);
	glVertex2f(768.9298123387749f, 301.6329983696891f);
	glVertex2f(777.353543038397f, 319.7044445112791f);
	glVertex2f(722.9440242584735f, 318.3551031261622f);
	glEnd();

	Semicircle(27.0f,750.0203911522359f, 318.290596779747f,229, 231, 233);
}

void leftminiminar()
{
    glColor3ub(255,144,66);   // White color
	glBegin(GL_POLYGON);
	glVertex2f(130.4253693744311, 251.7486497463951);
	glVertex2f(154.92147581174, 251.7486497463951);
	glVertex2f(159.4593278589759, 267.4227056709126);
	glVertex2f(125.98023079392, 267.2313965448266);
	glEnd();

	Semicircle(16.0f,143.006743015577, 267.2313965448266,229, 231, 233);
}


void rightminiminar()
{
    glColor3ub(255,144,66);   // White color
	glBegin(GL_POLYGON);
	glVertex2f(644.7690636767596, 248.4284970266257);
	glVertex2f(666.8020088019633, 248.4284970266257);
	glVertex2f(671.7961430303428, 266.0548531267885);
	glVertex2f(638.5998390417026, 266.0548531267885);
	glEnd();

	Semicircle(16.0f,655.3448773368574f, 266.0548531267885f,229, 231, 233);
}


void cloud()

{
    // cloud 1
  circle (35,250.029290289693f+50+carPosX, 480.0507895983417f,255,245,255);
  circle (35,278.029290289693f+50+carPosX, 454.0507895983417f,255,245,255);
  circle (35,222.029290289693f+50+carPosX, 450.0507895983417f,255,240,255);

  //cloud2
    circle (35,250.029290289693f+300+carPosX, 480.0507895983417f+70,255,245,255);
  circle (35,278.029290289693f+300+carPosX, 454.0507895983417f+70,255,245,255);
  circle (35,222.029290289693f+300+carPosX, 450.0507895983417f+70,255,240,255);

  //cloud2
    circle (35,250.029290289693f+400+carPosX, 480.0507895983417f-100,255,245,255);
  circle (35,278.029290289693f+400+carPosX, 454.0507895983417f-100,255,245,255);
  circle (35,222.029290289693f+400+carPosX, 450.0507895983417f-100,255,240,255);


}


void initGL() {

    glClearColor(0.6f, 0.8f, 1.0f, 1.0f); //Set background color to dark gray
}

void day() {

    glClear(GL_COLOR_BUFFER_BIT);  // Clear the color buffer
    circle  (50,100,500,255,223,0); // sun
    cloud();
    whitespace();
    sidespace();
    mosque();
    minar1();
    minar2();
    Leftminar();
    rightminar();
    leftminiminar();
    rightminiminar();
    glFlush();  // Render now
}

void Night() {
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);  // Clear the color buffer
    circle  (50,100,500,255,255,255); // sun
    cloud();
    whitespace();
    sidespace();
    mosque();
    minar1();
    minar2();
    Leftminar();
    rightminar();
    leftminiminar();
    rightminiminar();
    glFlush();  // Render now
}

void C_display() {
    glClear(GL_COLOR_BUFFER_BIT);  // Clear the color buffer
    if (isDay) {
        // bright sky
        glClearColor(0.6f, 0.8f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        day();
    } else {
        // dark night
        glClearColor(0.05f, 0.05f, 0.2f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        Night();
    }
    glFlush();  // Render now
}

void C_keyboard(unsigned char key, int x, int y) {
    if (key == 'a')      // toggle day/night
        isDay = !isDay;
    else if (key == 27)   // ESC key
        exit(0);
    glutPostRedisplay();
}

void C_update(int value) {
    carPosX += carSpeed;
    if (carPosX > 600.0f) {
        carPosX = -400.0f;
    }
    glutPostRedisplay();
}

// Nabin scene implementation
void N_init() {
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
}


bool isScene = false;
bool isSceneday = false;
bool isTour = false;
float boatX = 0.0f;
float boatY = 50.0f;
///plane
float planeX = -300.0f;
bool planeMoving = true;
///moon variable
float moonX = 700.0f;
float moonY = 500.0f;
float moonRadius = 40.0f;
int n,m,fast=10;

float _move = 0.0f;
float _move1 = 0.0f;
float _move2 = 0.0f;
float _moveY = 0.0f;
float _moveX = 0.0f;


void N_drawBackgroundnight() {
    //sky
    glBegin(GL_QUADS);

    glColor3f(0.0f, 0.0f, 0.2f);
    glVertex2f(0, 600);
    glVertex2f(800, 600);
    glColor3f(0.5f, 0.7f, 1.0f);
    glVertex2f(800, 180);
    glVertex2f(0, 180);
    glEnd();

           glColor3f(1.0f, 1.0f, 1.0f);
        glPointSize(2.0f);
        glBegin(GL_POINTS);
        for (int i = 0; i < 50; i++) {
            glVertex2f(rand() % 800, 300 + rand() % 300);
        }
        glEnd();

}

//function to draw the day
void drawBackgroundDay()
    {
        // Day sky gradient
        glBegin(GL_QUADS);
        glColor3f(0.529f, 0.808f, 0.922f);
        glVertex2f(0, 600);
        glVertex2f(800, 600);
        glColor3f(0.8f, 0.9f, 1.0f);
        glVertex2f(800, 180);
        glVertex2f(0, 180);

        glEnd();


        glColor3f(1.0f, 1.0f, 0.0f);
        float sunX = 700.0f;
        float sunY = 520.0f;
        float radius = 30.0f;
        int triangleAmount = 40;
        float angle;
        //star
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(sunX, sunY); // center
        for (int i = 0; i <= triangleAmount; i++) {
            angle = 2.0f * 3.1416f * i / triangleAmount;
            glVertex2f(
                       sunX + radius * cosf(angle),
                       sunY + radius * sinf(angle)
                       );
        }
        glEnd();
    }


    void N_drawCircle(float cx, float cy, float r, int num_segments)
    {
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(cx, cy); // Center of circle
        for (int i = 0; i <= num_segments; i++)
        {
            float theta = 2.0f * 3.1415926f * float(i) / float(num_segments);
            float x = r * cosf(theta);
            float y = r * sinf(theta);
            glVertex2f(cx + x, cy + y);
        }
        glEnd();
    }

    void N_drawCloud(float x, float y)
    {
        glColor3f(1.0f, 1.0f, 1.0f); // White color for cloud
        N_drawCircle(x, y, 30, 20);
        N_drawCircle(x + 25, y + 10, 35, 20);
        N_drawCircle(x + 50, y, 30, 20);
        N_drawCircle(x + 20, y - 10, 28, 20);
    }

    void drawMoon(float centerX, float centerY, float radius)
    {
        // Draw the moon
        glColor3f(0.9f, 0.9f, 0.8f); // Pale white for the moon
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(centerX, centerY); // Center of the moon
        for (float angle = 0; angle <= 2 * 3.14159f; angle += 0.01f)
        {
            float x = centerX + radius * cos(angle);
            float y = centerY + radius * sin(angle);
            glVertex2f(x, y);
        }
        glEnd();



    }



void drawEiffelTower()
{
    // Antenna
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_LINES);
    glVertex2f(400, 570);
    glVertex2f(400, 580);
    glEnd();

    // French flag
    glColor3f(0.0f, 0.0f, 1.0f); // Blue
    glBegin(GL_QUADS);
    glVertex2f(395, 580); // Position flag below 570
    glVertex2f(400, 580);
    glVertex2f(400, 585);
    glVertex2f(395, 585);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f); // White
    glBegin(GL_QUADS);
    glVertex2f(400, 580);
    glVertex2f(405, 580);
    glVertex2f(405, 585);
    glVertex2f(400, 585);
    glEnd();

    glColor3f(1.0f, 0.0f, 0.0f); // Red
    glBegin(GL_QUADS);
    glVertex2f(405, 580);
    glVertex2f(410, 580);
    glVertex2f(410, 585);
    glVertex2f(405, 585);
    glEnd();


    ///top top top
    glColor3f(0.90196f, 0.79608f, 0.69804f);
    glBegin(GL_TRIANGLES);
    glVertex2f(400, 570);
    glVertex2f(390, 560);
    glVertex2f(410, 560);
    glEnd();


    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(410.01928, 555);
    glVertex2f(408.65891, 558.55613);
    glVertex2f(391.28751, 558.55613);
    glVertex2f(389.79602, 555);
    glVertex2f(391.69058, 556.22198);
    glVertex2f(393.4, 557.2);
    glVertex2f(407.11944, 557.2);
    glVertex2f(408.40376, 556.0872);
    glVertex2f(410.01928, 555);
    glEnd();




    glColor3f(0.0549f, 0.1529f, 0.3490f);
    ///top top
    glBegin(GL_QUADS);
    glVertex2f(390, 530);
    glVertex2f(392, 552);
    glVertex2f(408, 552);
    glVertex2f(410, 530);
    glEnd();

    ///top top top last
    glColor3f(0.90196f, 0.79608f, 0.69804f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(410, 551.586);
    glVertex2f(409.99, 552.51);
    glVertex2f(407.86, 554);
    glVertex2f(391.98, 554);
    glVertex2f(389.86, 552.51);
    glVertex2f(389.90628, 551.586);
    glVertex2f(392.04389, 553.1576);
    glVertex2f(407.95191, 553.1576);
    glVertex2f(410, 551.586);
    glEnd();

    glColor3f(0.0549f, 0.1529f, 0.3490f);

    ///top frame
    glBegin(GL_QUADS);
    glVertex2f(370, 380);
    glVertex2f(430, 380);
    glVertex2f(410, 530);
    glVertex2f(390, 530);
    glEnd();
    ///MIDDLE

    ///middle upper
    glBegin(GL_QUADS);
    glVertex2f(357, 395);
    glVertex2f(443, 395);
    glVertex2f(430, 380);
    glVertex2f(370, 380);
    glEnd();

    ///middle buttom
    glBegin(GL_QUADS);
    glVertex2f(370, 380);
    glVertex2f(359, 360);
    glVertex2f(442, 360);
    glVertex2f(430, 380);
    glEnd();

    ///mid left
    glBegin(GL_QUADS);
    glVertex2f(359, 360);
    glVertex2f(310, 268.78);
    glVertex2f(370, 268.49749);
    glVertex2f(390.71,360);
    glEnd();

    ///mid right
    glBegin(GL_QUADS);
    glVertex2f(410.68,360);
    glVertex2f(430.84747, 269.71774);
    glVertex2f(489,268.78);
    glVertex2f(442, 360);
    glEnd();
    ///middle


    glBegin(GL_QUADS);
    glVertex2f(394.52176, 346.25);
    glVertex2f(382.63, 268.75);
    glVertex2f(370, 268.75);
    glVertex2f(385.71, 346.25);
    glEnd();

    glBegin(GL_QUADS);
    glVertex2f(407.58032, 346.25);
    glVertex2f(420.49, 268.75);
    glVertex2f(430.84747,268.75);
    glVertex2f(430.68, 346.25);
    glEnd();

    glBegin(GL_QUADS);
    glVertex2f(390.71, 360);
    glVertex2f(386.24,346.25);
    glVertex2f(413.18,346.25);
    glVertex2f(410.68, 360);
    glEnd();

    ///buTTOM
    ///baranda top
    glBegin(GL_QUADS);
    glVertex2f(311, 300);
    glVertex2f(489, 300);
    glVertex2f(481, 283);
    glVertex2f(321, 283);
    glEnd();


    ///baranda buttom
    glBegin(GL_QUADS);
    glVertex2f(311.0f, 268.78f);
    glVertex2f(489.0f, 268.78f);
    glVertex2f(489.0f, 283.0f);
    glVertex2f(311.0f, 283.0f);
    glEnd();


    ///bottom mid attached
    glBegin(GL_QUADS);
    glVertex2f(311.0f, 268.78f);
    glVertex2f(308.26832f, 260.0f);
    glVertex2f(491.0f, 260.0f);
    glVertex2f(489.0f, 268.78f);
    glEnd();

    ///buttom left
    glBegin(GL_QUADS);
    glVertex2f(260.0, 180.0);
    glVertex2f(340.0, 180.0);
    glVertex2f(370.0, 260.0);
    glVertex2f(308.26832, 260.0);
    glEnd();

    ///buttom right
    glBegin(GL_QUADS);
    glVertex2f(460, 180);
    glVertex2f(540, 180);
    glVertex2f(491.12898, 260);
    glVertex2f(430, 260);
    glEnd();


    ///circle
    glBegin(GL_TRIANGLE_FAN);

    glVertex2f(400.4,245);
    glVertex2f(409.48,250.02);
    glVertex2f(416.88,247.77);
    glVertex2f(423.31,244.64);
    glVertex2f(430.5,239.47);
    glVertex2f(436.04,233.75);

    glVertex2f(443.15,224.94);
    glVertex2f(430, 260);
    glVertex2f(370.0, 260.0);
    glVertex2f(357.22,225.92);
    glVertex2f(367.54,238.56);
    glVertex2f(374.14,243.65);
    glVertex2f(383.08,248.11);
    glVertex2f(392.91,250.61);

    glEnd();


}


void design()
{
    glLineWidth(1);
    glBegin(GL_LINES);
    glColor3f(0.90196f, 0.79608f, 0.69804f);

    ///FRAME

    glVertex2f(370, 380);
    glVertex2f(430, 380);
    glVertex2f(430, 380);
    glVertex2f(410, 530);
    glVertex2f(410, 530);
    glVertex2f(390, 530);
    glVertex2f(390, 530);
    glVertex2f(370, 380);

    ///TOP
    glVertex2f(390, 530);
    glVertex2f(392, 553.1576);
    glVertex2f(408,553.1576);
    glVertex2f(410, 530);



    ///upper,middle,buttom

    glVertex2f(387.32, 509.93);
    glVertex2f(412.68, 509.93);

    glVertex2f(384.69, 490.17);
    glVertex2f(415.38, 490.17);


    glVertex2f(382.37, 472.46);
    glVertex2f(417.7, 472.46);


    ///upper CROSS
    ///UPPER
    glVertex2f(390, 530);
    glVertex2f(400, 510);
    glVertex2f(387.32, 510);
    glVertex2f(400.6, 530);

    glVertex2f(410, 530);
    glVertex2f(400, 510);
    glVertex2f(400.6, 530);
    glVertex2f(412.68, 510);

    ///MIDDLE
    glVertex2f(384.69, 490);
    glVertex2f(400, 510);
    glVertex2f(400, 490);
    glVertex2f(387.32, 510);

    glVertex2f(400, 510);
    glVertex2f(415.38, 490);
    glVertex2f(400, 490);
    glVertex2f(412.68, 510);

    ///  BUTTOM

    glVertex2f(384.69, 490);
    glVertex2f(400, 472);
    glVertex2f(400, 490);
    glVertex2f(382,472);
    glVertex2f(400, 472);
    glVertex2f(415.38, 490);
    glVertex2f(400, 490);
    glVertex2f(417, 472);
    glVertex2f(400, 472.4177);
    glVertex2f(400, 530);
    ///rotate quard
    glVertex2f(400.4352, 440.50806);
    glVertex2f(420.45665, 456.06756);
    glVertex2f(420.45665, 456.06756);
    glVertex2f(399.90258, 472.4177);
    glVertex2f(399.90258, 472.4177);
    glVertex2f(380.24811, 456.06756);
    glVertex2f(380.24811, 456.06756);
    glVertex2f(400.4352, 440.50806);

    //cross
    glVertex2f(376.66038, 440);
    glVertex2f(417, 472);

    glVertex2f(382, 472);
    glVertex2f(423, 440);

    ///RECTANGULAR

    glVertex2f(395.47, 395);
    glVertex2f(404.58, 395);
    glVertex2f(404.58, 395);
    glVertex2f(400.4352, 440);
    glVertex2f(400.4352, 440);
    glVertex2f(395.47, 395);

    ///buttoms lines

    glVertex2f(376.66, 440);
    glVertex2f(423.06402, 440);

    glVertex2f(375, 415);
    glVertex2f(425, 415);


    ///CROSS
    //LEFT
    glVertex2f(376.66, 440);
    glVertex2f(398, 415);

    glVertex2f(375, 415);
    glVertex2f(400, 440);

    glVertex2f(375, 415);
    glVertex2f(396, 395);

    glVertex2f(398, 415);
    glVertex2f(373, 395);


    //RIGHT

    glVertex2f(400, 440);
    glVertex2f(425, 415);
    glVertex2f(423, 440);
    glVertex2f(403, 415);

    glVertex2f(403, 415);
    glVertex2f(427, 395);
    glVertex2f(425, 415);
    glVertex2f(404, 395);

////////////////////////Middle///////////////////////////////////////


    ///upper part
    glVertex2f(357, 395);
    glVertex2f(443, 395);

    glVertex2f(357, 395);
    glVertex2f(370, 380);

    glVertex2f(370, 380);
    glVertex2f(430, 380);

    glVertex2f(443, 395);
    glVertex2f(430, 380);


    n=370;
    for(int i=0; i<5; i++)
    {
        glVertex2f(n, 380);
        glVertex2f(n, 395);

        n+=15;
    }

    ///second
    glVertex2f(370, 380);
    glVertex2f(359, 360);

    glVertex2f(359, 360);
    glVertex2f(442, 360);

    glVertex2f(442, 360);
    glVertex2f(430, 380);

    ///middle point of cross
    glVertex2f(389, 380);
    glVertex2f(389, 360);



    glVertex2f(403, 380);
    glVertex2f(403, 360);

    glVertex2f(420, 380);
    glVertex2f(420, 360);



    ///cross
    glVertex2f(359, 360);
    glVertex2f(389, 380);
    glVertex2f(370, 380);
    glVertex2f(389, 360);

    glVertex2f(389, 380);
    glVertex2f(403, 360);
    glVertex2f(403, 380);
    glVertex2f(389, 360);

    glVertex2f(403, 380);
    glVertex2f(420, 360);
    glVertex2f(403, 360);
    glVertex2f(420, 380);

    glVertex2f(420, 380);
    glVertex2f(442, 360);
    glVertex2f(430, 380);
    glVertex2f(420, 360);


    ///third main
    glVertex2f(359, 360);
    glVertex2f(442, 360);

    ///left
    //leftline
    glVertex2f(310, 268.78);
    glVertex2f(359, 360);
    //rightline
    glVertex2f(370, 268.49749);
    glVertex2f(390.71,360);
    //upper
    glVertex2f(341,328.78);
    glVertex2f(383.44872, 328.78);
    //middle
    glVertex2f(340, 268.78);
    glVertex2f(374, 360);

    //cross

    glVertex2f(341, 328.78);
    glVertex2f(390.71, 360);
    glVertex2f(383.44872, 328.78);
    glVertex2f(359, 360);

    glVertex2f(341, 328.78);
    glVertex2f(376.23119, 298.78);
    glVertex2f(324, 298.78);
    glVertex2f(383.44872, 328.78);



    ///right
    //leftline
    glVertex2f(430.84747, 269.71774);
    glVertex2f(410.68,360);
    //rightline
    glVertex2f(489,268.78);
    glVertex2f(442, 360);

    //upperline
    glVertex2f(419,328.78);
    glVertex2f(457,328.78);


    //middle
    glVertex2f(459, 269.71774);
    glVertex2f(426,360);

    //cross
    glVertex2f(457,328.78);
    glVertex2f(415.68,360);
    glVertex2f(442, 360);
    glVertex2f(419,328.78);

    glVertex2f(475,298.78);
    glVertex2f(419,328.78);
    glVertex2f(457,328.78);
    glVertex2f(427,298.78);


    ///buttom
    glVertex2f(308.26832, 268.49749);
    glVertex2f(487.79331, 268.49749);


    ///baranda
    ///upper

    glVertex2f(311, 300);
    glVertex2f(489, 300);

    glVertex2f(311, 300);
    glVertex2f(321,283);

    glVertex2f(489, 300);
    glVertex2f(481, 283);


    n=321;
    for(int i=0; i<16; i++)
    {
        glVertex2f(n, 283);
        glVertex2f(n, 300);

        n+=10;
    }



    ///lower
    glVertex2f(311.0f, 268.78f);
    glVertex2f(311, 283);

    glVertex2f(489.0f, 268.78f);
    glVertex2f(489, 283);

    glVertex2f(311, 283);
    glVertex2f(489, 283);


    //n=311,<18/17;
    n=311;
    for(int i=0; i<18; i++)
    {
        glVertex2f(n, 268);
        glVertex2f(n, 283);

        n+=10;
    }

//2 legs and middle

    glVertex2f(311.0f, 268.78f);
    glVertex2f(489.0f, 268.78f);

    glVertex2f(308.26832f, 260.0f);
    glVertex2f(311.0f, 268.78f);

    glVertex2f(308.26832f, 260.0f);
    glVertex2f(491.0f, 260.0f);

    glVertex2f(491.0f, 260.0f);
    glVertex2f(489.0f, 268.78f);

    ///CROSS
    n = 300;
    m = 300;
    for (int i = 0; i < 7; i++)
    {
        glVertex2f(n += 20, 268.78f);
        glVertex2f(m += 25, 260.0f);
    }


    n = 300;
    m = 300;


    for (int i = 0; i < 8; i++)
    {
        glVertex2f(m += 20, 260.0f);
        glVertex2f(n += 23, 268.78f);
    }

    ///leftline
    glVertex2f(260.0f, 180.0f);
    glVertex2f(308.26832f, 260.0f);
    ///rightline

    glVertex2f(340.0f, 180.0f);
    glVertex2f(370.0f, 260.0f);


    ///upperline
    glVertex2f(308.26832f, 260.0f);
    glVertex2f(370.0f, 260.0f);

    ///second
    glVertex2f(289.23774f, 229.9f);
    glVertex2f(358.3f, 229.9f);
    ///third
    glVertex2f(275.24822f, 206.26671f);
    glVertex2f(348.31048f, 206.26671f);
    ///fourth
    glVertex2f(260.0f, 180.0f);
    glVertex2f(340.0f, 180.0f);

    ///middle
    glVertex2f(339, 259.60827);
    glVertex2f(300, 180.50063);

    ///cross
    glVertex2f(308.26832, 260);
    glVertex2f(358.3, 229.9);
    glVertex2f(370, 260);
    glVertex2f(289.23774, 229.9);

    glVertex2f(289.23774, 229.9);
    glVertex2f(348.31, 206.27);
    glVertex2f(358.3, 229.9);
    glVertex2f(275.25, 206.27);


    glVertex2f(348.31, 206.27);
    glVertex2f(260, 180);
    glVertex2f(275.25, 206.27);
    glVertex2f(340, 180);

    ///right side
    ///leftline
    glVertex2f(460, 180);
    glVertex2f(430, 260);
    ///rightline
    glVertex2f(540, 180);
    glVertex2f(491.12898, 260);
    ///upper
    glVertex2f(430, 260);
    glVertex2f(491.12898, 260);
    ///second
    glVertex2f(441.76769, 229.9);
    glVertex2f(509.49545, 229.9);
    ///third
    glVertex2f(450.78388, 206.26671);
    glVertex2f(523.32726, 206.26671);
    ///fourth
    glVertex2f(460, 180);
    glVertex2f(540, 180);
    ///middle
    glVertex2f(460, 260.25271);
    glVertex2f(500, 180.53881);

    ///cross
    glVertex2f(430, 260);
    glVertex2f(509.49545, 229.9);
    glVertex2f(491.12898, 260);
    glVertex2f(441.76769, 229.9);

    glVertex2f(441.76769, 229.9);
    glVertex2f(523.32726, 206.26671);
    glVertex2f(509.49545, 229.9);
    glVertex2f(450.78388, 206.26671);

    glVertex2f(450.78388, 206.26671);
    glVertex2f(540, 180);
    glVertex2f(523.32726, 206.26671);
    glVertex2f(460, 180);


    ////////////////////////////////////circle///////////////////

    glVertex2f(362.6199, 241.80135);
    glVertex2f(370, 249.4);

    glVertex2f(370, 249.4);
    glVertex2f(379.77243, 255.5);


    glVertex2f(379.77243, 255.5);
    glVertex2f(390.0269, 259.17231);

    glVertex2f(390.0269, 259.17231);
    glVertex2f(399.7541, 260.06321);

    glVertex2f(399.7541, 260.06321);
    glVertex2f(410.01765, 258.57231);

    glVertex2f(410.01765, 258.57231);
    glVertex2f(419.55396, 255.5);

    glVertex2f(419.55396, 255.5);
    glVertex2f(428.07879, 249.33418);

    glVertex2f(428.07879, 249.33418);
    glVertex2f(434.89493, 241.80135);

    glVertex2f(434.89493, 241.80135);
    glVertex2f(438.23049, 237.87726);

    //back circle

    glVertex2f(357.22,225.92);
    glVertex2f(367.54,238.56);

    glVertex2f(367.54,238.56);
    glVertex2f(374.14,243.65);

    glVertex2f(374.14,243.65);
    glVertex2f(383.08,248.11);

    glVertex2f(383.08,248.11);
    glVertex2f(392.91,250.61);

    glVertex2f(392.91,250.61);
    glVertex2f(400.4,251.07);

    glVertex2f(400.4,251.07);
    glVertex2f(409.48,250.02);

    glVertex2f(409.48,250.02);
    glVertex2f(416.88,247.77);

    glVertex2f(416.88,247.77);
    glVertex2f(423.31,244.64);

    glVertex2f(423.31,244.64);
    glVertex2f(430.5,239.47);

    glVertex2f(430.5,239.47);
    glVertex2f(436.04,233.75);

    glVertex2f(436.04,233.75);
    glVertex2f(443.15,224.94);

    ///bracket line

    glVertex2f(360.15,233.74);
    glVertex2f(361.45,231.71);

    glVertex2f(361.74,237.97);
    glVertex2f(364.25,235.19);

    glVertex2f(364.8199, 243.00135);
    glVertex2f(367.53,238.55);

    glVertex2f(365.89,249.03);
    glVertex2f(372.25,242.38);


    glVertex2f(368.32,255.51);
    glVertex2f(376.73,244.19);

    glVertex2f(370,260);
    glVertex2f(379.46,246.59);

    glVertex2f(374.13,260);
    glVertex2f(382.06,247.72);

    glVertex2f(377.68492, 260.09447);
    glVertex2f(385.24,248.53);

    glVertex2f(382.68492, 260.09447);
    glVertex2f(388.24,248.53);

    glVertex2f(386.68492, 260.09447);
    glVertex2f(389.98,250.1);

    glVertex2f(389.75, 260.09447);
    glVertex2f(392.91,250.61);

    glVertex2f(393.01, 260.09447);
    glVertex2f(395.69,250.92);

    glVertex2f(398.49, 260.09447);
    glVertex2f(400.13,251.01);

    glVertex2f(404.10473, 259.94886);
    glVertex2f(404.85,250.72);

    glVertex2f(409.04,260);
    glVertex2f(408.35, 250.25);


    glVertex2f(413.7,260);
    glVertex2f(412.58, 249.25);

    glVertex2f(420.45,260);
    glVertex2f(418.69, 246.21);


    glVertex2f(430, 260);
    glVertex2f(423.31, 244.64);

    glVertex2f(432.9, 252.26);
    glVertex2f(427.32441, 242.96751);

    glVertex2f(434.63, 247.64);
    glVertex2f(429.09, 240.66);

    glVertex2f(436.57, 242.47);
    glVertex2f(432.89, 238.21);


    glVertex2f(434.99, 234.99);
    glVertex2f(438.23, 237.88);

    glVertex2f(440.77, 231.27);
    glVertex2f(438.23, 230.88);


    glEnd();

}


void hill()
{
    glColor3f(0.094, 0.255, 0.475);


    glBegin(GL_POLYGON);

    glVertex2f(0, 190);
    glVertex2f(0, 210);
    glVertex2f(10, 220);
    glVertex2f(15, 225);
    glVertex2f(20, 221);
    glVertex2f(20, 190);

    for (float x = 20; x <= 800; x += 10)
    {
        float y = 190 + 40 * sin(x * 0.05f);
        glVertex2f(x, y);
    }

    glVertex2f(800, 190);
    glVertex2f(0, 190);

    glEnd();
}

void drawRiver6()
{
    glBegin(GL_QUADS);
    glColor3f(0.086f, 0.576f, 0.686f);
    glVertex2f(0, 90);
    glVertex2f(800, 0);
    glColor3f(0.078f, 0.541f, 0.671f);
    glVertex2f(800, 170);
    glVertex2f(0, 170);
    glEnd();
}

void line(int x, int y, int x1, int y1)
{
    glBegin(GL_LINES);
    glVertex2f(x, y);
    glVertex2f(x1, y1);
    glEnd();
}

void road()
{

    //  main road
    glBegin(GL_TRIANGLES);
    glColor3f(0.475f, 0.369f, 0.435f);
    glVertex2f(0.0f, 90.0f);
    glVertex2f(800.0f, 0.0f);
    glVertex2f(0.0f, 0.0f);
    glEnd();

    // top border
    glBegin(GL_QUADS);
    glColor3f(0.0f, 0.388f, 0.467f);
    glVertex2f(0, 95);
    glVertex2f(800, 5);
    glVertex2f(800, 0);
    glVertex2f(0, 90);
    glEnd();

    // line
    glLineWidth(3);
    glColor3f(0.376f, 0.278f, 0.353f);

    line(0, 60, 60, 82);
    line(0, 5, 240, 68);

    line(200, 0, 380, 50);

    line(400, 0, 490, 40);
    glEnd();

    // bracket
    glColor3f(0.086f, 0.255f, 0.376f);

    line(0, 160, 800, 120);
    line(0, 130, 800, 90);
    line(0, 110, 800, 60);


    line(5, 95, 5, 165);
    line(50, 90, 50, 165);
    line(200, 75, 200, 155);
    line(300, 60, 300, 155);
    line(400, 45, 400, 150);
    line(500, 34, 500, 150);
    line(600, 25, 600, 150);
    line(700, 15, 700, 150);
    glEnd();

    // light
    glBegin(GL_QUADS);
    glColor3f(0.047f, 0.141f, 0.286f);
    glVertex2f(660, 5);
    glVertex2f(680, 5);
    glVertex2f(680, 250);
    glVertex2f(660, 250);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.945f, 0.722f, 0.314f);
    glVertex2f(650, 270);
    glVertex2f(660, 250);
    glVertex2f(680, 250);
    glVertex2f(690, 270);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.047f, 0.141f, 0.286f);
    glVertex2f(650, 270);
    glVertex2f(660, 290);
    glVertex2f(680, 290);
    glVertex2f(690, 270);
    glEnd();

    line(690, 270, 680, 250);
    line(650, 270, 660, 250);
    line(660, 250, 680, 250);
    line(670, 250, 670, 270);
}

void drawBridge6()
{

    glBegin(GL_QUADS);
    glColor3f(0.498f, 0.373f, 0.557f);
    glVertex2f(0, 170);
    glVertex2f(800, 170);
    glVertex2f(800, 190);
    glVertex2f(0, 190);
    glEnd();
}


void plane()
{
    glPushMatrix();
    glTranslatef(planeX, 0.0f, 0.0f); // Move plane first
    glScalef(0.6f, 1.0f, 1.0f);       // Then scale the whole plane

    // --- Drawing Starts ---

    glBegin(GL_POLYGON);
    glColor3f(0.8f, 0.8f, 0.8f);
    glVertex2f(463, 475);
    glVertex2f(130, 475);
    glVertex2f(96, 472);
    glVertex2f(99, 453);
    glVertex2f(115, 441);
    glVertex2f(137, 435);
    glVertex2f(156, 428);
    glVertex2f(176, 422);
    glVertex2f(196, 418);
    glVertex2f(228, 419);
    glVertex2f(488, 420);
    glVertex2f(507, 423);
    glEnd();

    // Plane Head (Cockpit)
    glBegin(GL_POLYGON);
    glColor3f(0.8f, 0.8f, 0.8f);
    glVertex2f(463, 475);
    glVertex2f(472, 473);
    glVertex2f(484, 467);
    glVertex2f(502, 459);
    glVertex2f(511, 455);
    glVertex2f(519, 451);
    glVertex2f(523, 447);
    glVertex2f(527, 443);
    glVertex2f(528, 438);
    glVertex2f(528, 435);
    glVertex2f(526, 430);
    glVertex2f(522, 428);
    glVertex2f(517, 425);
    glVertex2f(511, 422);
    glVertex2f(504, 420);
    glVertex2f(507, 423);
    glEnd();

    // Plane Head Window
    glBegin(GL_POLYGON);
    glColor3f(0.2f, 0.2f, 0.2f);
    glVertex2f(485, 465);
    glVertex2f(481, 463);
    glVertex2f(490, 455);
    glVertex2f(494, 457);
    glVertex2f(497, 459);
    glVertex2f(501, 462);
    glVertex2f(486, 468);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.2f, 0.2f, 0.2f);
    glVertex2f(474, 442);
    glVertex2f(468, 442);
    glVertex2f(469, 446);
    glVertex2f(472, 452);
    glVertex2f(478, 452);
    glVertex2f(485, 450);
    glVertex2f(475, 438);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.2f, 0.2f, 0.2f);
    glVertex2f(466, 448);
    glVertex2f(464, 442);
    glVertex2f(452, 442);
    glVertex2f(452, 448);
    glVertex2f(454, 456);
    glVertex2f(470, 455);
    glEnd();

    // Front Door
    glBegin(GL_QUADS);
    glColor3f(0.7f, 0.7f, 0.7f);
    glVertex2f(440, 461);
    glVertex2f(424, 460);
    glVertex2f(425, 432);
    glVertex2f(442, 432);
    glEnd();

    // Front Door Handle
    glBegin(GL_QUADS);
    glColor3f(0.2f, 0.2f, 0.2f);
    glVertex2f(430, 448);
    glVertex2f(428, 448);
    glVertex2f(428, 444);
    glVertex2f(430, 444);
    glEnd();

    // Upper Wing
    glBegin(GL_QUADS);
    glColor3f(0.7f, 0.7f, 0.7f);
    glVertex2f(350, 472);
    glVertex2f(275, 531);
    glVertex2f(280, 472);
    glEnd();

    // Lower Wing
    glBegin(GL_POLYGON);
    glColor3f(0.7f, 0.7f, 0.7f);
    glVertex2f(150, 373);   // Corrected orientation
    glVertex2f(140, 374);
    glVertex2f(152, 363);
    glVertex2f(170, 364);
    glVertex2f(370, 419);
    glVertex2f(250, 419);
    glEnd();



    // Upper Wing Back
    glBegin(GL_POLYGON);
    glColor3f(0.7f, 0.7f, 0.7f);
    glVertex2f(92.45185, 525);
    glVertex2f(114.66128, 526);
    glVertex2f(140.22308, 493);
    glVertex2f(154.47064, 490);
    glVertex2f(172.90866, 488);
    glVertex2f(190.92763, 485);
    glVertex2f(206.01328, 483);
    glVertex2f(229.8989, 475);
    glVertex2f(96, 472);
    glEnd();

    // Lower Wing Back
    glBegin(GL_QUADS);
    glColor3f(0.5f, 0.5f, 0.5f);
    glVertex2f(96, 472);
    glVertex2f(160, 474);
    glVertex2f(100, 460);
    glVertex2f(76.94715, 460);

    glEnd();

    // Back Door
    glBegin(GL_QUADS);
    glColor3f(0.7f, 0.7f, 0.7f);
    glVertex2f(240, 452);
    glVertex2f(220, 451);
    glVertex2f(221, 430);
    glVertex2f(241, 430);
    glEnd();

    // Back Door Handle
    glBegin(GL_QUADS);
    glColor3f(0.2f, 0.2f, 0.2f);
    glVertex2f(230, 452);
    glVertex2f(228, 451);
    glVertex2f(228, 430);
    glVertex2f(230, 430);
    glEnd();
    glPopMatrix();
}

void N_drawBackgroundday()
{
    // Sky

    glBegin(GL_QUADS);
    glColor3f(0.15f, 0.35f, 0.6f); // Slightly deeper blue at the bottom
    glVertex2f(0, 190);
    glVertex2f(800, 190);
    glColor3f(0.3f, 0.5f, 0.7f); // Darker gradient for the upper sky
    glVertex2f(800, 600);
    glVertex2f(0, 600);
    glEnd();

    // Sun (Daytime effect)
    glColor3f(1.0f, 1.0f, 0.0f); // Yellow color for the sun
    glBegin(GL_POLYGON);
    for (int i = 0; i < 360; i++)
    {
        float theta = i * 3.14159f / 180;
        glVertex2f(650 + 50 * cos(theta), 500 + 50 * sin(theta));
    }
    glEnd();


    // Building 1 (Beige)
    glBegin(GL_QUADS);
    glColor3f(0.87f, 0.72f, 0.53f); // Light brown (Beige)
    glVertex2f(0, 190);
    glVertex2f(50, 190);
    glVertex2f(50, 250);
    glVertex2f(0, 250);
    glVertex2f(0, 250);
    glVertex2f(55, 250);
    glVertex2f(55, 255);
    glVertex2f(0, 255);
    glEnd();

// Building 2 (Blue-gray)
    glBegin(GL_QUADS);
    glColor3f(0.42f, 0.55f, 0.64f); // Blue-gray
    glVertex2f(60, 190);
    glVertex2f(180, 190);
    glVertex2f(180, 240);
    glVertex2f(60, 240);

    glVertex2f(80, 240);
    glVertex2f(160, 240);
    glVertex2f(160, 280);
    glVertex2f(80, 280);
    glEnd();

 //Building 3 (Soft Brown with Dome)
    glBegin(GL_QUADS);
    glColor3f(0.72f, 0.53f, 0.40f); // Soft Brown
    glVertex2f(200, 190);
    glVertex2f(270, 190);
    glVertex2f(270, 290);
    glVertex2f(200, 290);
    glEnd();

// Dome for Building 3
    glBegin(GL_TRIANGLE_FAN);
    glColor3f(0.85f, 0.77f, 0.66f); // Lighter Brown (Dome)
    float Cx = 235, Cy = 280;
    float radius = 35;
    glVertex2f(Cx, Cy);
    for (int i = 0; i <= 180; i += 10)
    {
        float angle = i * (3.1416 / 180.0);
        float x = Cx + radius * cos(angle);
        float y = Cy + radius * sin(angle);
        glVertex2f(x, y);
    }
    glEnd();

// Building 4 (White)
    glBegin(GL_QUADS);
    glColor3f(0.94f, 0.94f, 0.94f); // White
    glVertex2f(280, 190);
    glVertex2f(330, 190);
    glVertex2f(330, 270);
    glVertex2f(280, 270);

    glVertex2f(330, 190);
    glVertex2f(400, 190);
    glVertex2f(400, 280);
    glVertex2f(330, 280);
    glEnd();

// Building 5 (Gray-Blue)
    glBegin(GL_QUADS);
    glColor3f(0.36f, 0.44f, 0.56f); // Gray-Blue
    glVertex2f(410, 190);
    glVertex2f(500, 190);
    glVertex2f(500, 260);
    glVertex2f(410, 260);

    glVertex2f(500, 230);
    glVertex2f(580, 230);
    glVertex2f(580, 290);
    glVertex2f(500, 290);

    glVertex2f(480, 190);
    glVertex2f(600, 190);
    glVertex2f(600, 240);
    glVertex2f(480, 240);
    glEnd();

    // Building 6
    glBegin(GL_QUADS);
    glColor3f(0.96f, 0.87f, 0.70f); // Soft Cream
    glVertex2f(610, 190);
    glVertex2f(670, 190);
    glVertex2f(670, 270);
    glVertex2f(610, 270);
    glEnd();

// Dome for Building 6
//    glBegin(GL_TRIANGLE_FAN);
//    glColor3f(0.89f, 0.76f, 0.60f); // Slightly darker than cream
//    Cx = 640, Cy = 265;
//    radius = 30;
//    glVertex2f(Cx, Cy);
//    for (int i = 0; i <= 180; i += 10)
//    {
//        float angle = i * (3.1416 / 180.0);
//        float x = Cx + radius * cos(angle);
//        float y = Cy + radius * sin(angle);
//        glVertex2f(x, y);
//    }
//    glEnd();

// Building 7 (Light Blue)
    glBegin(GL_QUADS);
    glColor3f(0.68f, 0.85f, 0.90f); // Light Blue
    glVertex2f(680, 190);
    glVertex2f(750, 190);
    glVertex2f(750, 250);
    glVertex2f(680, 250);

    glVertex2f(750, 190);
    glVertex2f(820, 190);
    glVertex2f(820, 305);
    glVertex2f(750, 305);
    glEnd();


    //windows
    glColor3f(0.0f, 0.0f, 0.0f);

    glPointSize(10.0f);
    glBegin(GL_POINTS);

    // 1st
    glVertex2f(15, 210);
    glVertex2f(35, 210);
    glVertex2f(35, 230);
    glVertex2f(15, 230);
    // 2nd
    glVertex2f(80, 200);
    glVertex2f(100, 200);
    glVertex2f(80, 220);
    glVertex2f(100, 220);
    glVertex2f(100, 240);
    glVertex2f(120, 240);
    glVertex2f(100, 260);
    glVertex2f(120, 260);


    glVertex2f(150, 200);
    glVertex2f(170, 200);
    glVertex2f(170, 220);
    glVertex2f(150, 220);
    glVertex2f(135, 240);
    glVertex2f(150, 240);
    glVertex2f(135, 260);
    glVertex2f(150, 260);

    // 3th
    glVertex2f(220, 205);
    glVertex2f(245, 205);
    glVertex2f(245, 225);
    glVertex2f(220, 225);
    glVertex2f(245, 245);
    glVertex2f(220, 245);
    glVertex2f(245, 265);
    glVertex2f(220, 265);





    // 4th
    glVertex2f(295, 200);
    glVertex2f(315, 200);
    glVertex2f(295, 220);
    glVertex2f(315, 220);
    glVertex2f(295, 240);
    glVertex2f(315, 240);
    glVertex2f(295, 260);
    glVertex2f(315, 260);

    glVertex2f(360, 200);
    glVertex2f(380, 200);
    glVertex2f(360, 220);
    glVertex2f(380, 220);
    glVertex2f(360, 240);
    glVertex2f(380, 240);
    glVertex2f(360, 260);
    glVertex2f(380, 260);

    // 5th
    glVertex2f(430, 205);
    glVertex2f(450, 205);
    glVertex2f(430, 225);
    glVertex2f(450, 225);
    glVertex2f(430, 245);
    glVertex2f(450, 245);

    glVertex2f(497, 200);
    glVertex2f(515, 200);
    glVertex2f(497, 220);
    glVertex2f(515, 220);
    glVertex2f(497, 240);
    glVertex2f(515, 240);
    glVertex2f(515, 260);
    glVertex2f(515, 280);


    glVertex2f(560, 205);
    glVertex2f(580, 205);
    glVertex2f(560, 225);
    glVertex2f(580, 225);
    glVertex2f(560, 245);


    // 6th
    glVertex2f(630, 205);
    glVertex2f(650, 205);
    glVertex2f(630, 225);
    glVertex2f(650, 225);
    glVertex2f(630, 245);
    glVertex2f(650, 245);

    glVertex2f(700, 205);
    glVertex2f(720, 205);
    glVertex2f(700, 225);
    glVertex2f(720, 225);
    glVertex2f(700, 245);
    glVertex2f(720, 245);


    glVertex2f(770, 210);
    glVertex2f(795, 210);
    glVertex2f(770, 230);
    glVertex2f(795, 230);

    glEnd();
    ///////////
    glBegin(GL_QUADS);
        if (isDay) {
            // Day sky (light blue)
            glColor3f(0.5f, 0.7f, 1.0f);
            glVertex2f(0, 600);
            glVertex2f(800, 600);
            glColor3f(0.9f, 0.9f, 1.0f);
            glVertex2f(800, 180);
            glVertex2f(0, 180);
        } else {
            // Night sky (dark blue to black)
            glColor3f(0.0f, 0.0f, 0.2f);
            glVertex2f(0, 600);
            glVertex2f(800, 600);
            glColor3f(0.0f, 0.0f, 0.1f);
            glVertex2f(800, 180);
            glVertex2f(0, 180);
        }
        glEnd();

        // Stars at night only
        if (!isDay) {
            glColor3f(1.0f, 1.0f, 1.0f);
            glPointSize(2.0f);
            glBegin(GL_POINTS);
            for (int i = 0; i < 50; i++) {
                glVertex2f(rand() % 800, 300 + rand() % 300);
            }
            glEnd();
        }
    ////////
    }

void drawEiffelTowerday()
{
     //Antenna
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_LINES);
    glVertex2f(400, 570);
    glVertex2f(400, 580);
    glEnd();

    // French flag
    glColor3f(0.0f, 0.0f, 1.0f); // Blue
    glBegin(GL_QUADS);
    glVertex2f(395, 580); // Position flag below 570
    glVertex2f(400, 580);
    glVertex2f(400, 585);
    glVertex2f(395, 585);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f); // White
    glBegin(GL_QUADS);
    glVertex2f(400, 580);
    glVertex2f(405, 580);
    glVertex2f(405, 585);
    glVertex2f(400, 585);
    glEnd();

    glColor3f(1.0f, 0.0f, 0.0f); // Red
    glBegin(GL_QUADS);
    glVertex2f(405, 580);
    glVertex2f(410, 580);
    glVertex2f(410, 585);
    glVertex2f(405, 585);
    glEnd();


    ///top top top
    glColor3f(0.90196f, 0.79608f, 0.69804f);
    glBegin(GL_TRIANGLES);
    glVertex2f(400, 570);
    glVertex2f(390, 560);
    glVertex2f(410, 560);
    glEnd();


    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(410.01928, 555);
    glVertex2f(408.65891, 558.55613);
    glVertex2f(391.28751, 558.55613);
    glVertex2f(389.79602, 555);
    glVertex2f(391.69058, 556.22198);
    glVertex2f(393.4, 557.2);
    glVertex2f(407.11944, 557.2);
    glVertex2f(408.40376, 556.0872);
    glVertex2f(410.01928, 555);
    glEnd();




    glColor3f(0.0549f, 0.1529f, 0.3490f);
    ///top top
    glBegin(GL_QUADS);
    glVertex2f(390, 530);
    glVertex2f(392, 552);
    glVertex2f(408, 552);
    glVertex2f(410, 530);
    glEnd();

    ///top top top last
    glColor3f(0.90196f, 0.79608f, 0.69804f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(410, 551.586);
    glVertex2f(409.99, 552.51);
    glVertex2f(407.86, 554);
    glVertex2f(391.98, 554);
    glVertex2f(389.86, 552.51);
    glVertex2f(389.90628, 551.586);
    glVertex2f(392.04389, 553.1576);
    glVertex2f(407.95191, 553.1576);
    glVertex2f(410, 551.586);
    glEnd();

    glColor3f(0.0549f, 0.1529f, 0.3490f);

    //top frame
    glBegin(GL_QUADS);
    glVertex2f(370, 380);
    glVertex2f(430, 380);
    glVertex2f(410, 530);
    glVertex2f(390, 530);
    glEnd();
//    ///MIDDLE

    ///middle upper
    glBegin(GL_QUADS);
    glVertex2f(357, 395);
    glVertex2f(443, 395);
    glVertex2f(430, 380);
    glVertex2f(370, 380);
    glEnd();

    ///middle buttom
    glBegin(GL_QUADS);
    glVertex2f(370, 380);
    glVertex2f(359, 360);
    glVertex2f(442, 360);
    glVertex2f(430, 380);
    glEnd();

    ///mid left
    glBegin(GL_QUADS);
    glVertex2f(359, 360);
    glVertex2f(310, 268.78);
    glVertex2f(370, 268.49749);
    glVertex2f(390.71,360);
    glEnd();

    ///mid right
    glBegin(GL_QUADS);
    glVertex2f(410.68,360);
    glVertex2f(430.84747, 269.71774);
    glVertex2f(489,268.78);
    glVertex2f(442, 360);
    glEnd();
    ///middle


    glBegin(GL_QUADS);
    glVertex2f(394.52176, 346.25);
    glVertex2f(382.63, 268.75);
    glVertex2f(370, 268.75);
    glVertex2f(385.71, 346.25);
    glEnd();

    glBegin(GL_QUADS);
    glVertex2f(407.58032, 346.25);
    glVertex2f(420.49, 268.75);
    glVertex2f(430.84747,268.75);
    glVertex2f(430.68, 346.25);
    glEnd();

    glBegin(GL_QUADS);
    glVertex2f(390.71, 360);
    glVertex2f(386.24,346.25);
    glVertex2f(413.18,346.25);
    glVertex2f(410.68, 360);
    glEnd();

    ///buTTOM
    ///baranda top
    glBegin(GL_QUADS);
    glVertex2f(311, 300);
    glVertex2f(489, 300);
    glVertex2f(481, 283);
    glVertex2f(321, 283);
    glEnd();


    ///baranda buttom
    glBegin(GL_QUADS);
    glVertex2f(311.0f, 268.78f);
    glVertex2f(489.0f, 268.78f);
    glVertex2f(489.0f, 283.0f);
    glVertex2f(311.0f, 283.0f);
    glEnd();


    ///bottom mid attached
    glBegin(GL_QUADS);
    glVertex2f(311.0f, 268.78f);
    glVertex2f(308.26832f, 260.0f);
    glVertex2f(491.0f, 260.0f);
    glVertex2f(489.0f, 268.78f);
    glEnd();

    ///buttom left
    glBegin(GL_QUADS);
    glVertex2f(260.0, 180.0);
    glVertex2f(340.0, 180.0);
    glVertex2f(370.0, 260.0);
    glVertex2f(308.26832, 260.0);
    glEnd();

    ///buttom right
    glBegin(GL_QUADS);
    glVertex2f(460, 180);
    glVertex2f(540, 180);
    glVertex2f(491.12898, 260);
    glVertex2f(430, 260);
    glEnd();


    ///circle
    glBegin(GL_TRIANGLE_FAN);

    glVertex2f(400.4,245);
    glVertex2f(409.48,250.02);
    glVertex2f(416.88,247.77);
    glVertex2f(423.31,244.64);
    glVertex2f(430.5,239.47);
    glVertex2f(436.04,233.75);

    glVertex2f(443.15,224.94);
    glVertex2f(430, 260);
    glVertex2f(370.0, 260.0);
    glVertex2f(357.22,225.92);
    glVertex2f(367.54,238.56);
    glVertex2f(374.14,243.65);
    glVertex2f(383.08,248.11);
    glVertex2f(392.91,250.61);

    glEnd();
}

void hillday()
{
    glColor3f(0.0f, 0.5f, 0.0f);
    glBegin(GL_POLYGON);

    // Define the points for the hill
    glVertex2f(0, 190);
    glVertex2f(0, 210);
    glVertex2f(10, 220);
    glVertex2f(15, 225);
    glVertex2f(20, 221);
    glVertex2f(20, 190);

    for (float x = 20; x <= 800; x += 10)
    {
        float y = 190 + 40 * sin(x * 0.05f);
        glVertex2f(x, y);
    }

    glVertex2f(800, 190);
    glVertex2f(0, 190);

    glEnd();
}

void drawRiverday()
{
    glBegin(GL_QUADS);

    glColor3f(0.4f, 0.6f, 0.9f);
    glVertex2f(0, 90);
    glVertex2f(800, 0);

    glColor3f(0.3f, 0.5f, 0.8f);
    glVertex2f(800, 170);
    glVertex2f(0, 170);
    glEnd();
}

//
void roadday()
{

    //    //  main road
    glBegin(GL_TRIANGLES);
    glColor3f(0.475f, 0.369f, 0.435f);
    glVertex2f(0.0f, 90.0f);
    glVertex2f(800.0f, 0.0f);
    glVertex2f(0.0f, 0.0f);
    glEnd();

    // top border
    glBegin(GL_QUADS);
    glColor3f(0.0f, 0.388f, 0.467f);
    glVertex2f(0, 95);
    glVertex2f(800, 5);
    glVertex2f(800, 0);
    glVertex2f(0, 90);
    glEnd();

    // line
    glColor3f(0.376f, 0.278f, 0.353f);
    glLineWidth(3);
    line(0, 60, 60, 82);
    line(0, 5, 240, 68);

    line(200, 0, 380, 50);

    line(400, 0, 490, 40);
    glEnd();

    // bracket
    glColor3f(0.086f, 0.255f, 0.376f);

    line(0, 160, 800, 120);
    line(0, 130, 800, 90);
    line(0, 110, 800, 60);


    line(5, 95, 5, 165);
    line(50, 90, 50, 165);
    line(200, 75, 200, 155);
    line(300, 60, 300, 155);
    line(400, 45, 400, 150);
    line(500, 34, 500, 150);
    line(600, 25, 600, 150);
    line(700, 15, 700, 150);
    glEnd();

    // light
    glBegin(GL_QUADS);
    glColor3f(0.047f, 0.141f, 0.286f);
    glVertex2f(660, 5);
    glVertex2f(680, 5);
    glVertex2f(680, 250);
    glVertex2f(660, 250);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(1.0f, 1.0f, 1.0f);
    glVertex2f(650, 270);
    glVertex2f(660, 250);
    glVertex2f(680, 250);
    glVertex2f(690, 270);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.047f, 0.141f, 0.286f);
    glVertex2f(650, 270);
    glVertex2f(660, 290);
    glVertex2f(680, 290);
    glVertex2f(690, 270);
    glEnd();

    line(690, 270, 680, 250);
    line(650, 270, 660, 250);
    line(660, 250, 680, 250);
    line(670, 250, 670, 270);
}
float saa=0;


    void drawCloud(float x, float y)
    {
        glColor3f(1.0f, 1.0f, 1.0f); // White color for cloud
        N_drawCircle(x, y, 30, 20);
        N_drawCircle(x + 25, y + 10, 35, 20);
        N_drawCircle(x + 50, y, 30, 20);
        N_drawCircle(x + 20, y - 10, 28, 20);
    }

void drawBridgeday()
{

    glBegin(GL_QUADS);
    glColor3f(0.498f, 0.373f, 0.557f);
    glVertex2f(0, 170);
    glVertex2f(800, 170);
    glVertex2f(800, 190);
    glVertex2f(0, 190);
    glEnd();

    glPushMatrix();
    glTranslatef(saa,0.0f, 0.0f);
    N_drawCloud(200, 500);
    N_drawCloud(400, 550);
    N_drawCloud(600, 500);
    glPopMatrix();

}



void N_display() {
    glClear(GL_COLOR_BUFFER_BIT);
    if (isNight)
        N_drawBackgroundnight();
    else
       N_drawBackgroundday();

    drawEiffelTower();
    design();
    hill();
    drawRiver6();
    drawBridgeday();
    plane();  // draw plane
    road();

    glFlush();
}

void N_keyboard(unsigned char key, int x, int y) {
    switch (key) {
        case 'n': case 'N':
            isNight = true;
            break;
        case 'e': case 'E':
            isNight = false;
            break;
        case 'p': case 'P':
            planeMoving = false;
            break;
        case 'r': case 'R':
            planeMoving = true;
            break;
        case 'q': case 'Q':
        case 27:
            exit(0);
    }
    glutPostRedisplay();
}

void N_update(int value) {
    if (planeMoving) {
        planeX += 2.0f;
        if (planeX > 900.0f) planeX = -500.0f;
    }

   // advance cloud offset
   saa += 0.5f;
  if (saa > 900.0f) saa = -200.0f;

    glutPostRedisplay();
}

void NA_init() {
    // set a distinct clear color for this scene
    glClearColor(0.2f, 0.3f, 0.4f, 1.0f);
}
void drawRect(float x1, float y1, float x2, float y2) {
    glBegin(GL_QUADS);
    glVertex2f(x1, y1);
    glVertex2f(x2, y1);
    glVertex2f(x2, y2);
    glVertex2f(x1, y2);
    glEnd();
}

void drawCircle(float cx, float cy, float radius) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    float angle = 0.0f;
    while (angle <= 6.28f) {
        glVertex2f(cx + cos(angle) * radius, cy + sin(angle) * radius);
        angle += 0.1f;
    }
    glEnd();
}

void drawStar(float x, float y, float size) {
    glBegin(GL_TRIANGLES);
    // Upper triangle
    glVertex2f(x, y + size);
    glVertex2f(x - size * 0.3f, y + size * 0.3f);
    glVertex2f(x + size * 0.3f, y + size * 0.3f);

    // Lower triangle
    glVertex2f(x, y - size);
    glVertex2f(x - size * 0.3f, y - size * 0.3f);
    glVertex2f(x + size * 0.3f, y - size * 0.3f);
    glEnd();
}

void drawKaaba() {
    // Main Kaaba structure - black cube (slightly lighter at night for visibility)
    if (NA_isNight) {
        glColor3f(0.15f, 0.15f, 0.15f);
    } else {
        glColor3f(0.1f, 0.1f, 0.1f);
    }
    drawRect(350, 250, 450, 350);

    // Gold band (Kiswah border) - glowing effect at night
    if (NA_isNight) {
        glColor3f(1.0f, 0.8f, 0.2f); // Brighter gold at night
    } else {
        glColor3f(0.8f, 0.6f, 0.0f);
    }
    drawRect(345, 320, 455, 330);

    // Door of Kaaba
    if (NA_isNight) {
        glColor3f(0.8f, 0.6f, 0.2f);
    } else {
        glColor3f(0.6f, 0.4f, 0.0f);
    }
    drawRect(385, 250, 405, 290);

    // Door handle - glowing at night
    if (NA_isNight) {
        glColor3f(1.0f, 1.0f, 0.5f);
    } else {
        glColor3f(1.0f, 0.8f, 0.0f);
    }
    drawRect(400, 270, 403, 275);

    // Decorative patterns on Kiswah
    if (NA_isNight) {
        glColor3f(0.9f, 0.7f, 0.3f);
    } else {
        glColor3f(0.7f, 0.5f, 0.0f);
    }
    drawRect(360, 280, 390, 285);
    drawRect(410, 280, 440, 285);
    drawRect(360, 295, 390, 300);
    drawRect(410, 295, 440, 300);
}

void drawMinarets() {
    // Minaret color changes with time of day
    if (NA_isNight) {
        glColor3f(0.7f, 0.7f, 0.6f); // Darker at night
    } else {
        glColor3f(0.9f, 0.9f, 0.8f);
    }

    // Left minaret
    drawRect(200, 250, 220, 400);

    // Left minaret dome
    if (NA_isNight) {
        glColor3f(0.6f, 0.5f, 0.4f);
    } else {
        glColor3f(0.8f, 0.7f, 0.6f);
    }
    drawCircle(210, 400, 15);

    // Left minaret crescent - glowing at night
    if (NA_isNight) {
        glColor3f(1.0f, 1.0f, 0.7f);
    } else {
        glColor3f(0.9f, 0.8f, 0.0f);
    }
    drawCircle(210, 415, 3);

    // Right minaret
    if (NA_isNight) {
        glColor3f(0.7f, 0.7f, 0.6f);
    } else {
        glColor3f(0.9f, 0.9f, 0.8f);
    }
    drawRect(580, 250, 600, 380);

    // Right minaret dome
    if (NA_isNight) {
        glColor3f(0.6f, 0.5f, 0.4f);
    } else {
        glColor3f(0.8f, 0.7f, 0.6f);
    }
    drawCircle(590, 380, 12);

    // Right minaret crescent
    if (NA_isNight) {
        glColor3f(1.0f, 1.0f, 0.7f);
    } else {
        glColor3f(0.9f, 0.8f, 0.0f);
    }
    drawCircle(590, 392, 2);
}

void drawCourtyard() {
    // Marble courtyard floor - darker at night
    if (NA_isNight) {
        glColor3f(0.6f, 0.6f, 0.65f);
    } else {
        glColor3f(0.95f, 0.95f, 0.95f);
    }
    drawRect(0, 180, 800, 250);

    // Marble patterns - horizontal lines
    if (NA_isNight) {
        glColor3f(0.5f, 0.5f, 0.55f);
    } else {
        glColor3f(0.85f, 0.85f, 0.85f);
    }
    drawRect(0, 190, 800, 192);
    drawRect(0, 200, 800, 202);
    drawRect(0, 210, 800, 212);
    drawRect(0, 220, 800, 222);
    drawRect(0, 230, 800, 232);
    drawRect(0, 240, 800, 242);

    // Vertical marble lines
    drawRect(100, 180, 102, 250);
    drawRect(200, 180, 202, 250);
    drawRect(300, 180, 302, 250);
    drawRect(400, 180, 402, 250);
    drawRect(500, 180, 502, 250);
    drawRect(600, 180, 602, 250);
    drawRect(700, 180, 702, 250);
}

void drawArchitecture() {
    // Main colonnade structure
    if (NA_isNight) {
        glColor3f(0.7f, 0.7f, 0.6f);
    } else {
        glColor3f(0.9f, 0.9f, 0.8f);
    }

    // Left colonnade
    drawRect(50, 250, 80, 380);
    drawRect(120, 250, 150, 380);

    // Right colonnade
    drawRect(650, 250, 680, 380);
    drawRect(720, 250, 750, 380);

    // Arches between columns
    if (NA_isNight) {
        glColor3f(0.6f, 0.6f, 0.55f);
    } else {
        glColor3f(0.8f, 0.8f, 0.75f);
    }
    drawRect(80, 350, 120, 380);
    drawRect(680, 350, 720, 380);

    // Column capitals
    if (NA_isNight) {
        glColor3f(0.65f, 0.6f, 0.5f);
    } else {
        glColor3f(0.85f, 0.8f, 0.7f);
    }
    drawRect(45, 370, 85, 385);
    drawRect(115, 370, 155, 385);
    drawRect(645, 370, 685, 385);
    drawRect(715, 370, 755, 385);
}

void drawPeople() {
    // Pilgrims in white clothing (simplified figures)
    if (NA_isNight) {
        glColor3f(0.9f, 0.9f, 0.95f); // Slightly dimmer white at night
    } else {
        glColor3f(1.0f, 1.0f, 1.0f);
    }

    // Group 1 - left side
    drawCircle(150, 230, 5);  // head
    drawRect(145, 210, 155, 230);  // body

    drawCircle(180, 235, 5);
    drawRect(175, 215, 185, 235);

    // Group 2 - right side
    drawCircle(620, 225, 5);
    drawRect(615, 205, 625, 225);

    drawCircle(650, 230, 5);
    drawRect(645, 210, 655, 230);

    // Group 3 - center area
    drawCircle(320, 220, 4);
    drawRect(316, 205, 324, 220);

    drawCircle(480, 225, 4);
    drawRect(476, 210, 484, 225);
}

void drawMovingClouds() {
    if (NA_isNight) {
        glColor3f(0.3f, 0.3f, 0.4f); // Dark clouds at night
    } else {
        glColor3f(1.0f, 1.0f, 1.0f); // White clouds during day
    }

    // Moving Cloud 1
    float cloud1X = fmod(cloudOffset1, 900) - 100; // Wrap around screen
    drawCircle(cloud1X, 500, 25);
    drawCircle(cloud1X + 25, 505, 30);
    drawCircle(cloud1X + 50, 500, 25);

    // Moving Cloud 2
    float cloud2X = fmod(cloudOffset2, 950) - 150;
    drawCircle(cloud2X, 520, 20);
    drawCircle(cloud2X + 20, 525, 25);
    drawCircle(cloud2X + 40, 520, 20);

    // Moving Cloud 3
    float cloud3X = fmod(cloudOffset3, 850) - 50;
    drawCircle(cloud3X, 480, 15);
    drawCircle(cloud3X + 15, 485, 20);
    drawCircle(cloud3X + 30, 480, 15);
}

void drawSunAndMoon() {
    if (NA_isNight) {
        // Moon
        glColor3f(0.9f, 0.9f, 1.0f);
        drawCircle(700, 550, 25);

        // Moon craters (simple dark spots)
        glColor3f(0.7f, 0.7f, 0.8f);
        drawCircle(695, 555, 3);
        drawCircle(705, 545, 4);
        drawCircle(692, 545, 2);

        // Stars
        glColor3f(1.0f, 1.0f, 1.0f);
        drawStar(100, 550, 3);
        drawStar(250, 580, 2);
        drawStar(450, 570, 2.5f);
        drawStar(550, 590, 2);
        drawStar(650, 580, 3);
        drawStar(150, 520, 2);
        drawStar(350, 540, 2.5f);
        drawStar(500, 520, 2);

    } else {
        // Sun
        glColor3f(1.0f, 1.0f, 0.8f);
        drawCircle(700, 550, 30);

        // Sun rays (simplified as small rectangles)
        glColor3f(1.0f, 1.0f, 0.6f);
        drawRect(695, 590, 705, 600);
        drawRect(695, 500, 705, 510);
        drawRect(650, 545, 660, 555);
        drawRect(740, 545, 750, 555);

        // Additional diagonal rays
        drawRect(665, 580, 675, 585);
        drawRect(725, 580, 735, 585);
        drawRect(665, 515, 675, 520);
        drawRect(725, 515, 735, 520);
    }
}

void updateSkyColor() {
  if (NA_isNight) {
    glClearColor(0.1f, 0.1f, 0.3f, 1.0f);
  } else {
    glClearColor(0.7f, 0.85f, 1.0f, 1.0f);
  }
}

void NA_display() {
    // update background to day/night
    updateSkyColor();

    // clear back buffer to that color
    glClear(GL_COLOR_BUFFER_BIT);

    // draw everything in the Ka’ba scene
    drawSunAndMoon();
    drawMovingClouds();
    drawKaaba();
    drawMinarets();
    drawCourtyard();
    drawArchitecture();
    drawPeople();

    // swap buffers (you’re in double-buffer mode)
    glFlush();
}

void NA_keyboard(unsigned char key, int x, int y) {
    switch (key) {
        case 'j': case 'J':
            NA_isNight = !NA_isNight;      // toggle
            break;
        case 'n': case 'N':
            NA_isNight = true;             // force night
            break;
        case 'd': case 'D':
            NA_isNight = false;            // force day
            break;
        case 27:  // ESC
            exit(0);
    }
    glutPostRedisplay();
}


void NA_update(int value) {
    // animate those clouds
    cloudOffset1 += 1.2f;
    cloudOffset2 += 0.8f;
    cloudOffset3 += 0.5f;
    // wrap around
    if (cloudOffset1 > 900) cloudOffset1 = 0;
    if (cloudOffset2 > 900) cloudOffset2 = 0;
    if (cloudOffset3 > 900) cloudOffset3 = 0;

    glutPostRedisplay();
}
