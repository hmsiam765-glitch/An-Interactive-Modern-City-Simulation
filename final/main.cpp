#include <windows.h>
#include <GL/glut.h>
#include <math.h>
#include <stdlib.h>
#include <string>


#define PI 3.14159265358979323846


// ANIMATION VARIABLES

GLfloat cloudX = 0.0f;
GLfloat wheelAngle = 0.0f;
GLfloat speedMultiplier = 2.0f;
bool animationOn = true;
GLfloat sunX = 215.0f;
GLfloat sunY = 895.0f;




void drawRectangle(float left, float bottom, float right, float top)
{
    glBegin(GL_QUADS);
        glVertex2f(left, bottom);
        glVertex2f(right, bottom);
        glVertex2f(right, top);
        glVertex2f(left, top);
    glEnd();
}

void drawCircle(float cx, float cy, float r)
{
    int i;
    int triangleAmount = 100;
    GLfloat twicePi = 2.0f * PI;

    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(cx, cy);
        for(i = 0; i <= triangleAmount; i++)
        {
            glVertex2f(
                cx + (r * cos(i * twicePi / triangleAmount)),
                cy + (r * sin(i * twicePi / triangleAmount))
            );
        }
    glEnd();
}

void drawTriangle(float x1, float y1, float x2, float y2, float x3, float y3)
{
    glBegin(GL_TRIANGLES);
        glVertex2f(x1, y1);
        glVertex2f(x2, y2);
        glVertex2f(x3, y3);
    glEnd();
}

void drawLine(float x1, float y1, float x2, float y2, float width)
{
    glLineWidth(width);
    glBegin(GL_LINES);
        glVertex2f(x1, y1);
        glVertex2f(x2, y2);
    glEnd();
}


// SKY

void drawSky()
{
    glBegin(GL_QUADS);

    glColor3f(0.50f, 0.78f, 0.93f);

    glVertex2f(0.0f, 420.0f);
    glVertex2f(1600.0f, 420.0f);

    glColor3f(0.27f, 0.65f, 0.88f);

    glVertex2f(1600.0f, 1000.0f);
    glVertex2f(0.0f, 1000.0f);

    glEnd();
}



// SUN

void drawSun()
{
    glColor3f(0.95f, 0.92f, 0.48f);
    drawCircle(sunX, sunY, 48.0f);

    glColor3f(1.00f, 0.90f, 0.15f);
    drawCircle(sunX, sunY, 31.0f);

    glColor3f(1.00f, 0.96f, 0.34f);
    drawCircle(sunX-8, sunY+10, 13.0f);
}


// CLOUDS

void drawSingleCloud(float x, float y, float s)
{

        glColor3f(0.99f, 0.99f, 0.99f);


    drawCircle(x - 66*s, y + 3*s, 20*s);
    drawCircle(x - 48*s, y + 11*s, 23*s);
    drawCircle(x - 28*s, y + 18*s, 26*s);
    drawCircle(x - 5*s,  y + 27*s, 30*s);
    drawCircle(x + 20*s, y + 25*s, 28*s);
    drawCircle(x + 43*s, y + 17*s, 25*s);
    drawCircle(x + 63*s, y + 8*s, 21*s);

    drawCircle(x - 52*s, y - 4*s, 22*s);
    drawCircle(x - 30*s, y - 6*s, 24*s);
    drawCircle(x - 7*s,  y - 5*s, 25*s);
    drawCircle(x + 16*s, y - 4*s, 25*s);
    drawCircle(x + 39*s, y - 3*s, 23*s);
    drawCircle(x + 58*s, y - 1*s, 20*s);

    drawRectangle(x - 64*s, y - 14*s, x + 63*s, y + 4*s);
}

void drawClouds()
{
    glPushMatrix();
    glTranslatef(cloudX, 0.0f, 0.0f);


    drawSingleCloud(128.0f, 820.0f, 0.80f);
    drawSingleCloud(590.0f, 850.0f, 0.66f);
    drawSingleCloud(965.0f, 770.0f, 0.50f);


    drawSingleCloud(-1472.0f, 820.0f, 0.80f);
    drawSingleCloud(-1010.0f, 850.0f, 0.66f);
    drawSingleCloud(-635.0f, 770.0f, 0.50f);

    glPopMatrix();
}


// GRASS FIELD

void drawGrassField()
{
    // Main grass ground
    glColor3f(0.24f, 0.57f, 0.12f);
    drawRectangle(0.0f, 0.0f, 1600.0f, 650.0f);


    for(int x = 25; x < 1580; x += 50)
    {
        for(int y = 35; y < 620; y += 65)
        {
            float gx = x + ((x * y) % 15 - 7);
            float gy = y + ((x + y) % 17 - 8);

            if(((x + y) / 10) % 3 != 0)
            {
                glColor3f(0.10f, 0.45f, 0.08f);
                // grass blade
                drawLine(gx, gy, gx - 2, gy + 10, 1.2f);
                drawLine(gx, gy, gx,     gy + 12, 1.2f);
                drawLine(gx, gy, gx + 3, gy + 10, 1.2f);

                glColor3f(0.35f, 0.75f, 0.15f);
                drawLine(gx + 4, gy - 1, gx + 2, gy + 8, 1.0f);
            }
        }
    }


    for(int x = 60; x < 1540; x += 140)
    {
        float y = 60 + (x % 420);

        glColor3f(0.18f, 0.50f, 0.08f);
        drawLine(x, y, x - 4, y + 14, 1.5f);
        drawLine(x, y, x,     y + 18, 1.5f);
        drawLine(x, y, x + 5, y + 15, 1.5f);
    }
}

// FENCE

void drawFence()
{
    glColor3f(0.38f, 0.23f, 0.08f);

    drawRectangle(0, 650, 1600, 659);
    drawRectangle(0, 684, 1600, 693);

    for(int x = 8; x <= 1592; x += 45)
    {
        drawRectangle(x, 638, x + 11, 711);
        drawTriangle(x - 3, 711, x + 14, 711, x + 5.5f, 728);
    }
}


// PATH

void drawPath()
{
    glColor3f(0.70f, 0.57f, 0.38f);


    glBegin(GL_POLYGON);


        glVertex2f(70, 0);
        glVertex2f(1450, 0);


        glVertex2f(1320, 95);
        glVertex2f(1190, 180);
        glVertex2f(1050, 250);
        glVertex2f(910, 300);
        glVertex2f(805, 320);


        glVertex2f(735, 315);


        glVertex2f(650, 285);
        glVertex2f(540, 235);
        glVertex2f(430, 175);
        glVertex2f(300, 105);

    glEnd();



    glColor3f(0.39f, 0.34f, 0.25f);
    glLineWidth(2.0f);

    glBegin(GL_LINE_STRIP);

        glVertex2f(210, 0);
        glVertex2f(340, 85);
        glVertex2f(480, 165);
        glVertex2f(610, 235);
        glVertex2f(710, 285);

        glVertex2f(770, 300);

        glVertex2f(840, 295);
        glVertex2f(950, 255);
        glVertex2f(1080, 190);
        glVertex2f(1220, 100);
        glVertex2f(1350, 0);

    glEnd();



    glColor3f(0.48f, 0.49f, 0.46f);

    drawCircle(720, 285, 7);
    drawCircle(860, 280, 8);
    drawCircle(990, 235, 7);
    drawCircle(1130, 165, 7);
    drawCircle(1270, 80, 8);

    drawCircle(560, 225, 6);
}


// Pine TREE

void drawPineTree(float x, float y, float s)
{
    glColor3f(0.36f, 0.20f, 0.07f);
    drawRectangle(x - 12*s, y, x + 12*s, y + 82*s);

    glColor3f(0.08f, 0.39f, 0.10f);

    drawTriangle(x - 72*s, y + 60*s, x + 72*s, y + 60*s, x, y + 170*s);
    drawTriangle(x - 58*s, y + 112*s, x + 58*s, y + 112*s, x, y + 208*s);
    drawTriangle(x - 43*s, y + 160*s, x + 43*s, y + 160*s, x, y + 238*s);
}


// BUSH
void drawBush(float x, float y, float s)
{
   glColor3f(0.28f, 0.53f, 0.10f);

    drawCircle(x - 40*s, y + 25*s, 38*s);
    drawCircle(x, y + 38*s, 48*s);
    drawCircle(x + 44*s, y + 24*s, 35*s);
    drawCircle(x - 10*s, y + 5*s, 45*s);
}


// ROUND CANOPY TREE

void drawRoundTree(float x, float y, float s)
{

    glColor3f(0.36f, 0.20f, 0.07f);
    drawRectangle(x - 10*s, y, x + 10*s, y + 78*s);

  glColor3f(0.28f, 0.53f, 0.10f);

    drawCircle(x - 35*s, y + 91*s, 38*s);
    drawCircle(x,        y + 108*s, 46*s);
    drawCircle(x + 37*s, y + 90*s, 36*s);
    drawCircle(x - 9*s,  y + 72*s, 42*s);
}



// FLOWER

void drawFlower(float x, float y, float s, float r, float g, float b)
{
    glColor3f(0.12f, 0.42f, 0.08f);
    drawLine(x, y - 10*s, x, y + 3*s, 1.5f);

    glColor3f(r, g, b);
    drawCircle(x - 5*s, y + 5*s, 5*s);
    drawCircle(x + 5*s, y + 5*s, 5*s);
    drawCircle(x, y + 11*s, 5*s);
    drawCircle(x, y - 1*s, 5*s);

    glColor3f(1.0f, 0.82f, 0.10f);
    drawCircle(x, y + 5*s, 3.5*s);
}

void drawFlowerGroups()
{
   drawBush(48, 230, 0.95f);
    drawBush(260, 105, 0.85f);
    drawBush(520, 300, 1.00f);
    drawBush(1150, 265, 0.95f);

    // Bush 1 flowers
    drawFlower(22, 250, 0.8f, 1,1,1);
    drawFlower(50, 275, 0.7f, 1,0.05f,0.05f);
    drawFlower(75, 267, 0.7f, 1,1,1);
    drawFlower(110, 282, 0.6f, 1,0.1f,0.1f);
    drawFlower(35, 225, 0.7f, 1,1,0.8f);
    drawFlower(68, 238, 0.6f, 1,0.6f,0.8f);
    drawFlower(95, 248, 0.65f, 1,1,1);

    // Bush 2 flowers
    drawFlower(240, 100, 0.75f, 0.65f,0.4f,1);
    drawFlower(286, 122, 0.75f, 1,1,1);
    drawFlower(320, 95, 0.75f, 1,0.1f,0.1f);
    drawFlower(255, 78, 0.65f, 1,0.75f,0.85f);
    drawFlower(295, 88, 0.65f, 1,1,0.8f);
    drawFlower(340, 110, 0.60f, 1,1,1);

    // Bush 3 flowers
    drawFlower(485, 305, 0.8f, 1,1,1);
    drawFlower(520, 335, 0.75f, 1,0.1f,0.1f);
    drawFlower(555, 300, 0.75f, 1,1,1);
    drawFlower(535, 250, 0.8f, 0.7f,0.4f,1);
    drawFlower(590, 215, 0.75f, 1,0.1f,0.1f);
    drawFlower(470, 275, 0.7f, 1,0.8f,0.9f);
    drawFlower(505, 285, 0.65f, 1,1,0.85f);
    drawFlower(565, 270, 0.65f, 1,0.5f,0.9f);
    drawFlower(600, 245, 0.65f, 1,1,1);
    drawFlower(545, 225, 0.60f, 1,0.7f,0.8f);

    // Bush 4 flowers
    drawFlower(1060, 210, 0.8f, 1,1,1);
    drawFlower(1110, 260, 0.8f, 1,0.1f,0.1f);
    drawFlower(1150, 305, 0.7f, 1,0.55f,0.75f);
    drawFlower(1195, 260, 0.8f, 1,1,1);
    drawFlower(1240, 225, 0.8f, 1,0.1f,0.1f);
    drawFlower(1340, 270, 0.75f, 1,1,1);
    drawFlower(1380, 300, 0.75f, 1,0.1f,0.1f);
    drawFlower(1085, 235, 0.65f, 1,1,0.85f);
    drawFlower(1135, 225, 0.65f, 1,0.8f,1.0f);
    drawFlower(1215, 290, 0.65f, 1,1,1);
    drawFlower(1290, 245, 0.65f, 1,0.7f,0.9f);
}


// BENCH

void drawBench(float x, float y, float s)
{

    glColor3f(0.55f, 0.33f, 0.16f);


    drawRectangle(x, y + 48*s, x + 165*s, y + 58*s);
    drawRectangle(x, y + 31*s, x + 165*s, y + 41*s);


    drawRectangle(x + 4*s, y + 7*s, x + 161*s, y + 20*s);


    glColor3f(0.29f, 0.20f, 0.11f);
    drawRectangle(x + 12*s,  y + 18*s, x + 20*s,  y + 62*s);
    drawRectangle(x + 145*s, y + 18*s, x + 153*s, y + 62*s);


    drawRectangle(x + 20*s,  y - 23*s, x + 31*s,  y + 8*s);
    drawRectangle(x + 134*s, y - 23*s, x + 145*s, y + 8*s);


    drawRectangle(x + 26*s, y - 8*s, x + 139*s, y - 1*s);
}


// lamp

void drawLamp(float x, float y, float s, bool faceRight)
{
    glColor3f(0.16f, 0.18f, 0.20f);

    drawRectangle(x - 5*s, y, x + 5*s, y + 330*s);

    if(faceRight)
    {
        glLineWidth(4.0f);
        glBegin(GL_LINE_STRIP);
            glVertex2f(x, y + 330*s);
            glVertex2f(x + 16*s, y + 352*s);
            glVertex2f(x + 78*s, y + 340*s);
        glEnd();

        glColor3f(0.12f, 0.13f, 0.14f);
        drawRectangle(x + 67*s, y + 330*s, x + 98*s, y + 347*s);

       glColor3f(0.95f,0.72f,0.22f);
        drawCircle(x + 82.5*s, y + 338.5*s, 5*s);
    }
    else
    {
        glLineWidth(4.0f);
        glBegin(GL_LINE_STRIP);
            glVertex2f(x, y + 330*s);
            glVertex2f(x - 16*s, y + 352*s);
            glVertex2f(x - 78*s, y + 340*s);
        glEnd();

        glColor3f(0.12f, 0.13f, 0.14f);
        drawRectangle(x - 98*s, y + 330*s, x - 67*s, y + 347*s);

        glColor3f(0.99f,0.99f,0.99f);

        drawCircle(x - 82.5*s, y + 338.5*s, 5*s);
    }
}


// FERRIS WHEEL CABIN

void drawCabin(float x, float y, float r, float g, float b)
{
    glColor3f(r, g, b);
    drawRectangle(x - 18, y - 13, x + 18, y + 13);

    glColor3f(0.94f, 0.97f, 1.0f);
    drawRectangle(x - 11, y - 7, x + 11, y + 7);

    glColor3f(0.20f, 0.20f, 0.20f);
    drawLine(x, y + 13, x, y + 23, 2.0f);
}


// FERRIS WHEEL

void drawFerrisWheel()
{
    float cx = 1340.0f;
    float cy = 685.0f;
    float radius = 165.0f;


    glColor3f(0.34f, 0.22f, 0.08f);
    glLineWidth(7.0f);
    glBegin(GL_LINES);
        glVertex2f(cx - 15, cy - 5);
        glVertex2f(cx - 58, 385);
        glVertex2f(cx + 15, cy - 5);
        glVertex2f(cx + 64, 385);
    glEnd();


    drawRectangle(cx - 95, 377, cx + 95, 388);

    glColor3f(0.03f, 0.30f, 0.38f);
    glLineWidth(16.0f);
    glBegin(GL_LINE_LOOP);
    for(int i=0; i<120; i++)
    {
        float a = 2.0f * PI * i / 120.0f;
        glVertex2f(cx + radius*cos(a), cy + radius*sin(a));
    }
    glEnd();

    // Inner ring
    glColor3f(0.16f, 0.18f, 0.18f);
    glLineWidth(5.0f);
    glBegin(GL_LINE_LOOP);
    for(int i=0; i<100; i++)
    {
        float a = 2.0f * PI * i / 100.0f;
        glVertex2f(cx + 43*cos(a), cy + 43*sin(a));
    }
    glEnd();

    float cabinColors[8][3] = {
        {0.95f,0.10f,0.18f},
        {1.00f,0.50f,0.05f},
        {0.12f,0.65f,0.18f},
        {0.55f,0.05f,0.92f},
        {0.95f,0.05f,0.55f},
        {1.00f,0.62f,0.02f},
        {0.05f,0.65f,0.90f},
        {0.82f,0.10f,0.14f}
    };

    for(int i=0; i<8; i++)
    {
        float angle = wheelAngle + i * 45.0f;
        float rad = angle * PI / 180.0f;
        float px = cx + radius * cos(rad);
        float py = cy + radius * sin(rad);

        glColor3f(0.12f, 0.14f, 0.14f);
        drawLine(cx, cy, px, py, 2.0f);
        drawCabin(px, py, cabinColors[i][0], cabinColors[i][1], cabinColors[i][2]);
    }

    glColor3f(0.22f, 0.22f, 0.22f);
    drawCircle(cx, cy, 29);
    glColor3f(0.36f, 0.36f, 0.34f);
    drawCircle(cx, cy, 20);
    glColor3f(1.0f, 0.82f, 0.08f);
    drawCircle(cx, cy, 13);
}


// SCENE DECORATION

void drawTreesAndDecorations()
{

    drawPineTree(340, 170, 0.72f);
    drawPineTree(475, 320, 0.82f);
    drawPineTree(765, 250, 0.82f);
    drawPineTree(1015, 360, 0.82f);


    drawRoundTree(270, 65, 0.78f);
    drawRoundTree(530, 120, 0.92f);
    drawRoundTree(1160, 150, 0.90f);


    drawBench(78, 365, 0.78f);
    drawBench(42, 105, 0.76f);


    drawLamp(160, 75, 0.88f, true);
    drawLamp(1450, 95, 0.90f, true);

    drawFlowerGroups();
}


// DISPLAY

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    drawSky();
    drawSun();
    drawClouds();
    drawGrassField();
    drawFence();
    drawPath();

    drawTreesAndDecorations();


    drawFerrisWheel();

    drawPineTree(1235, 500, 0.90f);

    glFlush();
}


// ANIMATION TIMER

void update(int value)
{
    if(animationOn)
    {
        cloudX += 0.45f * speedMultiplier;

        wheelAngle -= 0.25f * speedMultiplier;


        // Sun movement
        sunX += 0.15f * speedMultiplier;

        if(sunX > 1600)
            sunX = -100;
    }

    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}


// RESET

void resetScene()
{
    cloudX = 0.0f;
    wheelAngle = 0.0f;
    speedMultiplier = 1.0f;
    animationOn = true;

}


// KEYBOARD
//S/SPACE = START/STOP, R = RESET, ESC = EXIT

void keyboard(unsigned char key, int x, int y)
{
    switch(key)
    {

        case 's':
        case 'S':
        case ' ':
            animationOn = !animationOn;
            break;

        case 'r':
        case 'R':
            resetScene();
            break;

        case 27:
            exit(0);
            break;
    }

    glutPostRedisplay();
}


// SPECIAL KEYS
// UP = FASTER, DOWN = SLOWER

void SpecialInput(int key, int x, int y)
{
    switch(key)
    {
        case GLUT_KEY_UP:
            speedMultiplier += 0.20f;
            if(speedMultiplier > 3.0f)
                speedMultiplier = 3.0f;
            break;

        case GLUT_KEY_DOWN:
            speedMultiplier -= 0.20f;
            if(speedMultiplier < 0.20f)
                speedMultiplier = 0.20f;
            break;
    }

    glutPostRedisplay();
}


// INITIALIZATION

void init()
{
    glClearColor(0.50f, 0.78f, 0.93f, 1.0f);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 1600.0, 0.0, 1000.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// SOUND


/*void PlayMusic()
{
    PlaySound("park.wav", NULL, SND_FILENAME | SND_ASYNC | SND_LOOP);
}

*/


// MAIN FUNCTION

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(1000, 700);
    glutInitWindowPosition(60, 40);
    glutCreateWindow("Amusement Park");

    init();

    //PlayMusic();
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(SpecialInput);
    glutTimerFunc(16, update, 0);


    glutMainLoop();
    return 0;
}
