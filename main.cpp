#include <windows.h>
#include <GL/glut.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>

#define PI 3.14159265f

#ifndef M_PI
#define M_PI PI
#endif

typedef enum {
    SCENE_MENU = 0,
    SCENE_SUMMER,
    SCENE_RAINY,
    SCENE_WINTER
} SceneType;

static SceneType currentScene = SCENE_MENU;

static void setupProjection()
{
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 800.0, 0.0, 600.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

static void drawText(float x, float y, const char *text, void *font)
{
    const char *p;
    glRasterPos2f(x, y);
    for (p = text; *p; ++p) {
        glutBitmapCharacter(font, *p);
    }
}

static void drawTextCentered(float y, const char *text, void *font)
{
    int width = 0;
    const char *p;
    for (p = text; *p; ++p) {
        width += glutBitmapWidth(font, *p);
    }
    drawText((800.0f - (float)width) * 0.5f, y, text, font);
}

/* ========================= Summer Scene ========================= */

///////////////////////For Summer :



/*    Bird & cloud state    */
float summer_birdPos[5][2];
int   summer_birdDir[5];

/*    Flower positions    */
float summer_flowerX[15];
float summer_flowerY[15];

/*    Animation state    */
float summer_carX    = -100.0f;
float summer_carSpeed = 1.8f;
// BUS
float summer_busX = 150.0f;
int summer_busMove = 1;
float summer_busSpeed = 1.4f;

float summer_boatX   =  480.0f;
int   summer_boatDir =  1;
float summer_boatSpeed = 1.0f;
float summer_kiteX   =  300.0f;
float summer_kiteY   =  480.0f;
int   summer_kiteDir =  1;
float summer_ballX   =  100.0f;
float summer_ballY   =  210.0f;
float summer_ballVX  =  1.4f;
float summer_ballVY  =  1.8f;
int   summer_frame   =  0;
int   summer_windMode =  1;   /* 0=calm  1=normal  2=strong */
bool  summer_isNight = true;

/*
   summer_drawCircle     identical signature/structure
   to reference (GL_TRIANGLE_FAN, 100 segments)
                                               */
void summer_drawCircle(float x, float y, float radius)
{
    int i;
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y);
    for (i = 0; i <= 100; i++) {
        float angle = 2.0f * PI * i / 100;
        float dx = radius * cosf(angle);
        float dy = radius * sinf(angle);
        glVertex2f(x + dx, y + dy);
    }
    glEnd();
}

/*
   summer_drawRectangle     identical to reference
                                               */
void summer_drawRectangle(float x1, float y1, float x2, float y2)
{
    glBegin(GL_QUADS);
    glVertex2f(x1, y1);
    glVertex2f(x2, y1);
    glVertex2f(x2, y2);
    glVertex2f(x1, y2);
    glEnd();
}

/*
   summer_init
                                               */
void summer_init(void)
{
    int i;

    /* birds */
    for (i = 0; i < 5; i++) {
        summer_birdPos[i][0] = 80.0f + i * 135.0f;
        summer_birdPos[i][1] = 480.0f + i * 10.0f;
        summer_birdDir[i]    = (i % 2) * 2 - 1;
    }

    /* flowers   fixed pattern, no rand() */
    for (i = 0; i < 15; i++) {
        summer_flowerX[i] = 30.0f + i * 52.0f;
        summer_flowerY[i] = 200.0f + (float)((i * 13) % 18);
    }

    glClearColor(0.52f, 0.80f, 0.98f, 1.0f);   /* clear sky blue */
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 800.0, 0.0, 600.0);
    glMatrixMode(GL_MODELVIEW);
}

/*
   summer_drawSky    bright summer gradient via quads
                                               */
void summer_drawSky(void)
{
    glBegin(GL_QUADS);
    if (summer_isNight)
        glColor3f(0.02f, 0.04f, 0.15f);
    else
        glColor3f(0.26f, 0.65f, 0.96f);   /* deep sky blue top */
    glVertex2f(0,   600);
    glVertex2f(800, 600);
    if (summer_isNight)
        glColor3f(0.07f, 0.12f, 0.28f);
    else
        glColor3f(0.64f, 0.88f, 1.00f);   /* pale horizon */
    glVertex2f(800, 340);
    glVertex2f(0,   340);
    glEnd();
}

/*
   summer_drawSun    bright sun or night moon
                                               */
void summer_drawSun(void)
{
    int i;
    float cx = 90.0f, cy = 530.0f;

    if (summer_isNight) {
        glColor3f(0.90f, 0.92f, 0.82f);
        summer_drawCircle(cx, cy, 34);
        glColor3f(0.02f, 0.04f, 0.15f);
        summer_drawCircle(cx + 13, cy + 8, 31);

        glColor3f(0.92f, 0.94f, 0.78f);
        for (i = 0; i < 28; i++) {
            float sx = (float)((i * 73) % 760 + 20);
            float sy = (float)(390 + (i * 41) % 180);
            summer_drawCircle(sx, sy, (i % 3 == 0) ? 1.8f : 1.1f);
        }
        return;
    }

    /* rays */
    glColor3f(1.0f, 0.92f, 0.30f);
    glLineWidth(2.5f);
    for (i = 0; i < 12; i++) {
        float a = i * (2.0f * PI / 12) + summer_frame * 0.005f;
        glBegin(GL_LINES);
        glVertex2f(cx + cosf(a) * 44.0f, cy + sinf(a) * 44.0f);
        glVertex2f(cx + cosf(a) * 62.0f, cy + sinf(a) * 62.0f);
        glEnd();
    }
    glLineWidth(1.0f);

    /* outer glow disc */
    glColor3f(1.0f, 0.95f, 0.50f);
    summer_drawCircle(cx, cy, 40);
    /* bright core */
    glColor3f(1.0f, 1.0f, 0.70f);
    summer_drawCircle(cx, cy, 28);
}

/*
   summer_drawClouds    fluffy white summer clouds
                                               */
void summer_drawOneCloud(float cx, float cy, float s)
{
    glColor3f(1.0f, 1.0f, 1.0f);
    summer_drawCircle(cx,          cy,        22 * s);
    summer_drawCircle(cx + 30*s,   cy,        28 * s);
    summer_drawCircle(cx + 62*s,   cy,        22 * s);
    summer_drawCircle(cx + 14*s,   cy + 14*s, 20 * s);
    summer_drawCircle(cx + 46*s,   cy + 14*s, 20 * s);

    glColor3f(0.92f, 0.95f, 1.0f);
    summer_drawCircle(cx + 5*s,    cy + 22*s, 14 * s);
    summer_drawCircle(cx + 35*s,   cy + 26*s, 16 * s);
    summer_drawCircle(cx + 65*s,   cy + 20*s, 13 * s);
}

void summer_drawClouds(void)
{
    /* clouds drift slowly left */
    float drift = (float)(summer_frame % 3600) * 0.06f;
    summer_drawOneCloud((float)fmod( 60.0f + drift, 900.0f) - 80.0f, 540, 0.90f);
    summer_drawOneCloud((float)fmod(250.0f + drift, 900.0f) - 80.0f, 555, 1.05f);
    summer_drawOneCloud((float)fmod(460.0f + drift, 900.0f) - 80.0f, 545, 0.95f);
    summer_drawOneCloud((float)fmod(660.0f + drift, 900.0f) - 80.0f, 530, 0.80f);
}

/*
   summer_drawBirds    same wing flap as reference
                                               */
void summer_drawBirds(void)
{
    int i;
    glColor3f(0.10f, 0.10f, 0.14f);
    glLineWidth(2);
    for (i = 0; i < 5; i++) {
        float wing = 5.0f + 3.0f * sinf(summer_frame * 0.18f + i * 2.5f);
        glBegin(GL_LINES);
        glVertex2f(summer_birdPos[i][0] - 9, summer_birdPos[i][1] + wing);
        glVertex2f(summer_birdPos[i][0],     summer_birdPos[i][1]);
        glVertex2f(summer_birdPos[i][0],     summer_birdPos[i][1]);
        glVertex2f(summer_birdPos[i][0] + 9, summer_birdPos[i][1] + wing);
        glEnd();
    }
    glLineWidth(1);
}

/*
   summer_drawHills    rolling green hills in background
                                               */
void summer_drawHills(void)
{
    int i;

    /* back hill   lighter green */
    glColor3f(0.42f, 0.76f, 0.35f);
    glBegin(GL_POLYGON);
    glVertex2f(0, 340);
    for (i = 0; i <= 800; i += 8) {
        float h = 340.0f
            + 55.0f * sinf(i * 0.008f)
            + 30.0f * sinf(i * 0.015f + 1.0f);
        glVertex2f((float)i, h);
    }
    glVertex2f(800, 340);
    glEnd();

    /* front hill   deeper green */
    glColor3f(0.30f, 0.65f, 0.24f);
    glBegin(GL_POLYGON);
    glVertex2f(0, 338);
    for (i = 0; i <= 800; i += 8) {
        float h = 338.0f
            + 38.0f * sinf(i * 0.011f + 0.8f)
            + 22.0f * sinf(i * 0.020f + 0.5f);
        glVertex2f((float)i, h);
    }
    glVertex2f(800, 338);
    glEnd();
}

/*
   drawGrass + summer_drawGround
                                               */


void summer_drawGround(void)
{
    glBegin(GL_QUADS);
    glColor3f(0.25f, 0.65f, 0.18f);
    glVertex2f(0,   0);
    glVertex2f(800, 0);
    glColor3f(0.30f, 0.72f, 0.22f);
    glVertex2f(800, 190);
    glVertex2f(0,   190);
    glEnd();
}

/*
   summer_drawBeach    sandy strip on right side
                                               */
/*
   summer_drawBeach    full riverside beach
                                               */
void summer_drawBeach(void)
{
    int i;

    // Main sand area
    glBegin(GL_POLYGON);

    glColor3f(0.92f, 0.74f, 0.42f);

    glVertex2f(0, 268);

    for(i = 0; i <= 800; i += 8)
    {
        float y = 275
                + sinf(i * 0.02f) * 6
                + sinf(i * 0.05f) * 3;

        glVertex2f(i, y);
    }

    glVertex2f(800, 190);
    glVertex2f(0, 190);

    glEnd();

    // Dry sand texture
    glColor3f(0.55f, 0.42f, 0.24f);
    for(i = 0; i < 28; i++)
    {
        float x = (float)((i * 67 + 18) % 780 + 10);
        float y = 202.0f + (float)((i * 31) % 55);
        glBegin(GL_LINES);
        glVertex2f(x, y);
        glVertex2f(x + 8.0f, y + 1.5f);
        glEnd();
    }

    // Small stones and shells
    for(i = 0; i < 14; i++)
    {
        float x = (float)((i * 83 + 35) % 760 + 20);
        float y = 205.0f + (float)((i * 29) % 45);

        if (i % 2 == 0) {
            glColor3f(0.78f, 0.70f, 0.58f);
            summer_drawCircle(x, y, 2.0f);
        } else {
            glColor3f(0.96f, 0.88f, 0.74f);
            glBegin(GL_LINE_STRIP);
            glVertex2f(x - 3, y);
            glVertex2f(x, y + 2);
            glVertex2f(x + 3, y);
            glEnd();
        }
    }

    // Wet sand near river
    glBegin(GL_POLYGON);

    glColor3f(0.68f, 0.54f, 0.34f);

    glVertex2f(0, 268);

    for(i = 0; i <= 800; i += 8)
    {
        float y = 270
                + sinf(i * 0.02f) * 5;

        glVertex2f(i, y);
    }

    glVertex2f(800, 262);
    glVertex2f(0, 262);

    glEnd();

    // Curved foam line where river meets beach
    glColor3f(0.88f, 0.94f, 0.88f);
    glLineWidth(2.0f);
    glBegin(GL_LINE_STRIP);
    for(i = 0; i <= 800; i += 12)
    {
        float y = 267.0f + sinf(i * 0.035f + summer_frame * 0.025f) * 3.0f;
        glVertex2f((float)i, y);
    }
    glEnd();
    glLineWidth(1.0f);

    glColor3f(0.78f, 0.86f, 0.82f);
    for(i = 0; i < 12; i++)
    {
        float x = (float)((i * 71 + summer_frame / 3) % 820) - 10.0f;
        float y = 263.0f + (i % 3) * 3.0f;
        glBegin(GL_LINES);
        glVertex2f(x, y);
        glVertex2f(x + 18, y + 1);
        glEnd();
    }
}
/*
   summer_drawRiver    bright blue summer water
                                               */
void summer_drawRiver(void)
{
    int i;
    glBegin(GL_QUADS);
    glColor3f(0.18f, 0.52f, 0.88f);
    glVertex2f(0, 280);
    glVertex2f(800, 280);
    glColor3f(0.14f, 0.42f, 0.78f);
    glVertex2f(800, 340);
    glVertex2f(0,   340);
    glEnd();

    /* sparkle ripples */
    glColor3f(0.70f, 0.88f, 1.00f);
    for (i = 0; i < 18; i++) {
        float x = (float)((int)(i * 50.0f + summer_frame * 0.5f) % 850) - 25.0f;
        float y = 295.0f + (i % 4) * 11.0f;
        glBegin(GL_LINES);
        glVertex2f(x,      y);
        glVertex2f(x + 22, y);
        glEnd();
    }
}



/*
   summer_drawBoat    colorful summer sails
                                               */
void summer_drawBoat(void)
{
    float x = summer_boatX, y = 300.0f;
    float cabinLight = summer_isNight ? 0.95f : 0.70f;

    /* hull */
    glColor3f(0.18f, 0.22f, 0.28f);
    glBegin(GL_POLYGON);
    glVertex2f(x - 8,  y + 18);
    glVertex2f(x + 88, y + 18);
    glVertex2f(x + 72, y);
    glVertex2f(x + 6,  y);
    glEnd();

    glColor3f(0.62f, 0.30f, 0.12f);
    summer_drawRectangle(x + 2, y + 17, x + 78, y + 21);

    glColor3f(0.72f, 0.76f, 0.78f);
    summer_drawRectangle(x + 28, y + 21, x + 62, y + 38);

    /* cabin windows */
    if (summer_isNight)
        glColor3f(1.0f, 0.88f, 0.30f);
    else
        glColor3f(cabinLight, 0.88f, 1.00f);
    summer_drawRectangle(x + 33, y + 26, x + 42, y + 34);
    summer_drawRectangle(x + 47, y + 26, x + 56, y + 34);

    glColor3f(0.35f, 0.36f, 0.38f);
    summer_drawRectangle(x + 24, y + 38, x + 66, y + 42);

    glColor3f(0.20f, 0.22f, 0.24f);
    summer_drawRectangle(x + 64, y + 23, x + 70, y + 38);
    glColor3f(0.12f, 0.14f, 0.16f);
    summer_drawRectangle(x + 62, y + 39, x + 72, y + 43);
}
void summer_drawBuilding(void)
{
    int i,j;

    float offsetX = 520;
    float shade = summer_isNight ? 0.55f : 1.0f;

    // MAIN BUILDING
    glColor3f(0.86f * shade,0.88f * shade,0.92f * shade);
    summer_drawRectangle(40+offsetX,92,180+offsetX,260);

    // Right shadow
    glColor3f(0.70f * shade,0.72f * shade,0.76f * shade);
    summer_drawRectangle(180+offsetX,92,195+offsetX,260);

    // Roof
    glColor3f(0.28f * shade,0.28f * shade,0.30f * shade);

    glBegin(GL_TRIANGLES);

    glVertex2f(30+offsetX,260);
    glVertex2f(110+offsetX,290);
    glVertex2f(190+offsetX,260);

    glEnd();

    // Entrance
    glColor3f(0.18f,0.18f,0.20f);

    summer_drawRectangle(95+offsetX,92,125+offsetX,155);

    glColor3f(0.55f,0.82f,1.0f);

    summer_drawRectangle(98+offsetX,96,122+offsetX,151);

    // Windows
    for(i=0;i<3;i++)
    {
        for(j=0;j<3;j++)
        {
            float wx=60+j*40+offsetX;
            float wy=175+i*28;

            glColor3f(0.20f,0.20f,0.22f);

            summer_drawRectangle(wx,wy,wx+24,wy+18);

            if (summer_isNight)
                glColor3f(1.0f,0.82f,0.22f);
            else
                glColor3f(0.60f,0.88f,1.0f);

            summer_drawRectangle(wx+2,wy+2,
                          wx+22,wy+16);
        }
    }

    // Balcony
    glColor3f(0.45f,0.45f,0.48f);

    summer_drawRectangle(50+offsetX,160,
                  170+offsetX,166);

    for(i=0;i<10;i++)
    {
        glBegin(GL_LINES);

        glVertex2f(55+i*11+offsetX,160);
        glVertex2f(55+i*11+offsetX,176);

        glEnd();
    }

    // FLAG POLE ON TOP
    glColor3f(0.6f,0.6f,0.6f);

    glLineWidth(3);

    glBegin(GL_LINES);

    glVertex2f(110+offsetX,290);
    glVertex2f(110+offsetX,345);

    glEnd();

    glLineWidth(1);

    // Bangladesh Flag
    glColor3f(0.0f,0.45f,0.18f);

    glBegin(GL_QUADS);

    glVertex2f(110+offsetX,340);
    glVertex2f(160+offsetX,343);

    glVertex2f(158+offsetX,315);
    glVertex2f(110+offsetX,313);

    glEnd();

    glColor3f(0.85f,0,0);

    summer_drawCircle(132+offsetX,328,8);
}

//house
void summer_drawSmallHouse()
{
    // Left bottom ground corner
    float x = 20;
    float y = 55;

    // House body
    if (summer_isNight)
        glColor3f(0.48f,0.37f,0.28f);
    else
        glColor3f(0.95f,0.82f,0.60f);

    summer_drawRectangle(x,y,
                  x+95,y+70);

    // Roof
    glColor3f(0.65f,0.15f,0.10f);

    glBegin(GL_TRIANGLES);

    glVertex2f(x-12,y+70);
    glVertex2f(x+47,y+108);
    glVertex2f(x+107,y+70);

    glEnd();

    // Door
    glColor3f(0.35f,0.18f,0.05f);

    summer_drawRectangle(x+38,y,
                  x+58,y+38);

    // Left window
    if (summer_isNight)
        glColor3f(1.0f,0.82f,0.25f);
    else
        glColor3f(0.55f,0.85f,1.0f);

    summer_drawRectangle(x+12,
                  y+35,
                  x+30,
                  y+53);

    // Right window
    summer_drawRectangle(x+65,
                  y+35,
                  x+83,
                  y+53);

    // Chimney
    glColor3f(0.45f,0.2f,0.1f);

    summer_drawRectangle(x+68,
                  y+85,
                  x+78,
                  y+112);

    // Grass base
    glColor3f(0.25f,0.65f,0.18f);

    summer_drawRectangle(x-15,
                  y-5,
                  x+110,
                  y);

    // Small tree beside house

}


 /*  summer_drawTreeAt    lush summer foliage
                                               */
void summer_drawTreeAt(float x, float y, float scale)
{
    /* trunk */
    glColor3f(0.42f, 0.24f, 0.08f);
    summer_drawRectangle(x - 6*scale, y, x + 6*scale, y + 48*scale);

    /* foliage   layered bright greens */
    glColor3f(0.14f, 0.52f, 0.10f);
    summer_drawCircle(x - 22*scale, y + 50*scale, 30*scale);
    summer_drawCircle(x + 22*scale, y + 50*scale, 30*scale);
    summer_drawCircle(x,            y + 48*scale, 34*scale);

    glColor3f(0.18f, 0.62f, 0.14f);
    summer_drawCircle(x - 26*scale, y + 68*scale, 26*scale);
    summer_drawCircle(x + 26*scale, y + 68*scale, 26*scale);
    summer_drawCircle(x,            y + 72*scale, 30*scale);
    summer_drawCircle(x - 10*scale, y + 60*scale, 20*scale);
    summer_drawCircle(x + 10*scale, y + 60*scale, 20*scale);

    glColor3f(0.22f, 0.72f, 0.18f);
    summer_drawCircle(x - 18*scale, y + 90*scale, 24*scale);
    summer_drawCircle(x + 18*scale, y + 90*scale, 24*scale);
    summer_drawCircle(x,            y + 95*scale, 27*scale);

    glColor3f(0.28f, 0.80f, 0.22f);
    summer_drawCircle(x - 12*scale, y + 112*scale, 20*scale);
    summer_drawCircle(x + 12*scale, y + 112*scale, 20*scale);
    summer_drawCircle(x,            y + 118*scale, 23*scale);

    glColor3f(0.35f, 0.88f, 0.28f);
    summer_drawCircle(x - 6*scale,  y + 132*scale, 15*scale);
    summer_drawCircle(x + 6*scale,  y + 132*scale, 15*scale);
    summer_drawCircle(x,            y + 140*scale, 17*scale);
}

void summer_drawTree(void)
{
    summer_drawTreeAt(220, 188, 1.00f);
    summer_drawTreeAt(285, 185, 0.75f);
    summer_drawTreeAt(720, 185, 0.90f);
    summer_drawTreeAt(770, 182, 0.65f);
}

/*
   drawPalmTree    beach palm on right side
                                               */
void summer_drawPalmAt(float x, float y, float scale)
{
    int i;

    float sway = sinf(summer_frame * 0.05f) * 5.0f;

    // ================= TRUNK =================
    glColor3f(0.55f, 0.35f, 0.12f);

    glLineWidth(10.0f * scale);

    glBegin(GL_LINE_STRIP);

    glVertex2f(x, y);
    glVertex2f(x + 4 * scale,  y + 25 * scale);
    glVertex2f(x + 8 * scale,  y + 55 * scale);
    glVertex2f(x + 14 * scale, y + 85 * scale);
    glVertex2f(x + sway,       y + 120 * scale);

    glEnd();

    // Trunk highlight
    glColor3f(0.70f, 0.50f, 0.22f);

    glLineWidth(3.0f * scale);

    glBegin(GL_LINE_STRIP);

    glVertex2f(x + 2 * scale,  y + 5 * scale);
    glVertex2f(x + 6 * scale,  y + 35 * scale);
    glVertex2f(x + 10 * scale, y + 65 * scale);
    glVertex2f(x + sway + 2,   y + 115 * scale);

    glEnd();

    glLineWidth(1.0f);

    // ================= TRUNK RINGS =================
    glColor3f(0.42f, 0.24f, 0.08f);

    for(i = 0; i < 8; i++)
    {
        float ry = y + 12 * scale + i * 13 * scale;
        float rx = x + i * 1.8f * scale;

        glBegin(GL_LINES);

        glVertex2f(rx - 6 * scale, ry);
        glVertex2f(rx + 6 * scale, ry + 1);

        glEnd();
    }

    // ================= PALM LEAVES =================
    {
        float tx = x + sway;
        float ty = y + 120 * scale;

        float angles[8] =
        {
            160, 130, 100, 70,
             40,  10, -20, -50
        };

        for(i = 0; i < 8; i++)
        {
            float a = (angles[i] +
                      sinf(summer_frame * 0.06f + i) * 6.0f)
                      * PI / 180.0f;

            float len = 60.0f * scale;

            float ex = tx + cosf(a) * len;
            float ey = ty + sinf(a) * len;

            // Main leaf stem
            glColor3f(0.05f, 0.45f + i * 0.03f, 0.08f);

            glLineWidth(4.0f * scale);

            glBegin(GL_LINES);

            glVertex2f(tx, ty);
            glVertex2f(ex, ey);

            glEnd();

            // Small leaf branches
            int j;

            for(j = 1; j <= 5; j++)
            {
                float px = tx + (ex - tx) * j / 6.0f;
                float py = ty + (ey - ty) * j / 6.0f;

                float side = 10.0f * scale;

                glBegin(GL_LINES);

                glVertex2f(px, py);
                glVertex2f(px + cosf(a + PI/2.8f) * side,
                           py + sinf(a + PI/2.8f) * side);

                glVertex2f(px, py);
                glVertex2f(px + cosf(a - PI/2.8f) * side,
                           py + sinf(a - PI/2.8f) * side);

                glEnd();
            }
        }

        glLineWidth(1.0f);

        // ================= COCONUTS =================
        glColor3f(0.45f, 0.25f, 0.05f);

        summer_drawCircle(tx - 8 * scale, ty - 10 * scale, 6 * scale);
        summer_drawCircle(tx + 2 * scale, ty - 12 * scale, 6 * scale);
        summer_drawCircle(tx - 2 * scale, ty - 20 * scale, 5 * scale);
    }
}

void summer_drawPalmTrees(void)
{
    summer_drawPalmAt(90, 188, 1.00f);
    summer_drawPalmAt(150, 186, 0.78f);
    summer_drawPalmAt(220, 189, 0.90f);
}

/*
   summer_drawRoad    same layout as reference
                                               */
void summer_drawRoad(void)
{
    int i;
    glBegin(GL_QUADS);
    glColor3f(0.28f, 0.28f, 0.30f);
    glVertex2f(0,   200);
    glVertex2f(800, 200);
    glColor3f(0.34f, 0.34f, 0.36f);
    glVertex2f(800, 265);
    glVertex2f(0,   265);
    glEnd();

    glColor3f(0.50f, 0.50f, 0.48f);
    summer_drawRectangle(0, 265, 800, 270);
    summer_drawRectangle(0, 196, 800, 200);

    /* centre dashes */
    glColor3f(0.95f, 0.88f, 0.20f);
    for (i = 0; i < 24; i++)
        summer_drawRectangle(i * 38.0f, 231, i * 38.0f + 20, 233);
}

/*
   summer_drawCar    bright red summer car
                                               */
void summer_drawCar(void)
{
    float x = summer_carX, y = 250.0f;
    float shade = summer_isNight ? 0.70f : 1.0f;

    /* body */
    glColor3f(0.0f * shade, 0.0f * shade, 1.0f * shade);
    summer_drawRectangle(x, y, x + 65, y + 13);

    /* roof */
    glColor3f(0.75f * shade, 0.08f * shade, 0.05f * shade);
    glBegin(GL_QUADS);
    glVertex2f(x + 14, y + 13);
    glVertex2f(x + 48, y + 13);
    glVertex2f(x + 44, y + 24);
    glVertex2f(x + 18, y + 24);
    glEnd();

    /* windows */
    glColor3f(0.65f, 0.88f, 1.00f);
    summer_drawRectangle(x + 16, y + 14, x + 22, y + 23);
    summer_drawRectangle(x + 24, y + 14, x + 38, y + 23);
    summer_drawRectangle(x + 40, y + 14, x + 47, y + 23);

    /* wheels */
    glColor3f(0.14f, 0.14f, 0.14f);
    summer_drawCircle(x + 14, y - 1, 6);
    summer_drawCircle(x + 52, y - 1, 6);
    glColor3f(0.60f, 0.60f, 0.62f);
    summer_drawCircle(x + 14, y - 1, 3);
    summer_drawCircle(x + 52, y - 1, 3);

    /* headlight */
    glColor3f(1.00f, 0.98f, 0.75f);
    summer_drawRectangle(x + 63, y + 2, x + 65, y + 7);

    if (summer_isNight) {
        glColor3f(0.95f, 0.82f, 0.25f);
        glBegin(GL_TRIANGLES);
        glVertex2f(x + 65, y + 2);
        glVertex2f(x + 65, y + 8);
        glVertex2f(x + 112, y + 5);
        glEnd();
    }
}

void summer_drawBus()
{
    float x = summer_busX;
    float y = 208;
    float shade = summer_isNight ? 0.72f : 1.0f;
    int i;

    // main double-decker body
    glColor3f(0.03f * shade, 0.48f * shade, 0.16f * shade);
    glBegin(GL_POLYGON);
    glVertex2f(x + 4,   y);
    glVertex2f(x + 126, y);
    glVertex2f(x + 132, y + 8);
    glVertex2f(x + 132, y + 61);
    glVertex2f(x + 124, y + 68);
    glVertex2f(x + 10,  y + 68);
    glVertex2f(x,       y + 58);
    glVertex2f(x,       y + 8);
    glEnd();

    glColor3f(0.06f * shade, 0.62f * shade, 0.22f * shade);
    summer_drawRectangle(x + 6, y + 5, x + 126, y + 33);
    summer_drawRectangle(x + 9, y + 37, x + 121, y + 64);

    glColor3f(0.92f * shade, 0.93f * shade, 0.18f * shade);
    summer_drawRectangle(x + 7, y + 33, x + 126, y + 37);
    summer_drawRectangle(x + 8, y + 3, x + 126, y + 6);

    // windows
    if (summer_isNight)
        glColor3f(1.0f, 0.86f, 0.30f);
    else
        glColor3f(0.62f, 0.88f, 1.0f);

    for(i=0;i<4;i++)
    {
        summer_drawRectangle(x + 15 + i * 22, y + 43, x + 32 + i * 22, y + 58);
        summer_drawRectangle(x + 15 + i * 22, y + 14, x + 32 + i * 22, y + 27);
    }
    summer_drawRectangle(x + 106, y + 43, x + 119, y + 58);

    glColor3f(0.25f, 0.30f, 0.32f);
    summer_drawRectangle(x + 104, y + 7, x + 122, y + 31);
    glColor3f(0.75f, 0.88f, 0.96f);
    summer_drawRectangle(x + 108, y + 14, x + 118, y + 28);

    glColor3f(0.95f, 0.95f, 0.68f);
    summer_drawRectangle(x + 128, y + 12, x + 132, y + 22);

    // wheels
    glColor3f(0.08f, 0.08f, 0.08f);
    summer_drawCircle(x + 25, y - 1, 9);
    summer_drawCircle(x + 104, y - 1, 9);

    glColor3f(0.66f, 0.66f, 0.66f);
    summer_drawCircle(x + 25, y - 1, 4);
    summer_drawCircle(x + 104, y - 1, 4);
}

/*
   summer_drawBench    same as reference
                                               */
void summer_drawBench(void)
{
    float x = 330.0f;   // LEFT side of ice cream cart
    float y = 198.0f;

    // seat
    glColor3f(0.60f, 0.35f, 0.12f);
    summer_drawRectangle(x, y, x + 55, y + 5);

    // back support
    summer_drawRectangle(x, y + 10, x + 55, y + 15);

    // legs
    glColor3f(0.25f, 0.25f, 0.25f);
    summer_drawRectangle(x + 5, y - 15, x + 8, y);
    summer_drawRectangle(x + 45, y - 15, x + 48, y);

    // vertical supports
    summer_drawRectangle(x + 5, y, x + 8, y + 10);
    summer_drawRectangle(x + 45, y, x + 48, y + 10);

    // wooden strips
    glColor3f(0.75f, 0.45f, 0.18f);
    summer_drawRectangle(x + 2, y + 1, x + 53, y + 2);
    summer_drawRectangle(x + 2, y + 11, x + 53, y + 12);
}



/*
   summer_drawFlag    animated waving flag
                                               */
void summer_drawFlag(void)
{
    float wave = sinf(summer_frame * 0.12f) * 7.0f;
    float px = 325.0f;

    // ================= POLE =================
    glColor3f(0.55f, 0.55f, 0.58f);

    glLineWidth(3.0f);

    glBegin(GL_LINES);
    glVertex2f(px, 190);
    glVertex2f(px, 275);
    glEnd();

    glLineWidth(1.0f);

    // ================= FLAG BODY =================
    glColor3f(0.0f, 0.42f, 0.18f);

    glBegin(GL_QUADS);

    glVertex2f(px,               265);
    glVertex2f(px + 55 + wave,   268);

    glVertex2f(px + 52 + wave,   228);
    glVertex2f(px,               225);

    glEnd();

    // ================= RED CIRCLE =================
    glColor3f(0.88f, 0.0f, 0.0f);

    summer_drawCircle(px + 24 + wave * 0.5f, 246, 10);

    // ================= POLE CAP =================
    glColor3f(1.0f, 0.82f, 0.12f);

    summer_drawCircle(px, 275, 3);
}
/*
   summer_drawFlowers    colourful field flowers
                                               */
void summer_drawFlowers(void)
{
    int i, p;
    float petalColors[3][3] = {
        {1.0f, 0.35f, 0.55f},   /* pink */
        {1.0f, 0.80f, 0.10f},   /* yellow */
        {0.60f, 0.30f, 1.00f}   /* purple */
    };

    for (i = 0; i < 15; i++) {
        float x    = summer_flowerX[i];
        float y    = summer_flowerY[i];
        float sway = sinf(summer_frame * 0.07f + i) * 3.0f;
        int   type = i % 3;

        /* stem */
        glColor3f(0.22f, 0.68f, 0.14f);
        glBegin(GL_LINES);
        glVertex2f(x + sway, y);
        glVertex2f(x,        y - 14);
        glEnd();

        /* petals */
        glColor3f(petalColors[type][0],
                  petalColors[type][1],
                  petalColors[type][2]);
        for (p = 0; p < 5; p++) {
            float a = p * 2.0f * PI / 5.0f;
            summer_drawCircle(x + sway + cosf(a) * 4.5f,
                       y        + sinf(a) * 4.5f,
                       3.5f);
        }
        /* centre */
        glColor3f(1.0f, 0.95f, 0.30f);
        summer_drawCircle(x + sway, y, 3.0f);
    }
}

/*
   summer_drawUmbrella    beach umbrella with towel
                                               */
void summer_drawUmbrella(void)
{
    int i;
   float px = 140.0f, py = 215.0f;

    /* pole */
    glColor3f(0.55f, 0.28f, 0.08f);
    glLineWidth(2.5f);
    glBegin(GL_LINES);
    glVertex2f(px,     py - 5);
    glVertex2f(px - 4, py + 35);
    glEnd();
    glLineWidth(1.0f);

    /* canopy   6 alternating sectors */
    {
        float sectorCols[6][3] = {
            {1.0f, 0.30f, 0.10f},
            {1.0f, 0.85f, 0.10f},
            {0.10f, 0.70f, 0.20f},
            {0.15f, 0.45f, 0.95f},
            {0.80f, 0.10f, 0.80f},
            {1.0f, 0.30f, 0.10f}
        };
        for (i = 0; i < 6; i++) {
            float a1 = ((float)i       / 6.0f) * PI;
            float a2 = ((float)(i + 1) / 6.0f) * PI;
            glColor3f(sectorCols[i][0],
                      sectorCols[i][1],
                      sectorCols[i][2]);
            glBegin(GL_TRIANGLES);
            glVertex2f(px, py + 5);
            glVertex2f(px + cosf(a1) * 30, py + 5 + sinf(a1) * 20);
            glVertex2f(px + cosf(a2) * 30, py + 5 + sinf(a2) * 20);
            glEnd();
        }
    }

    /* rim line */
    glColor3f(0.80f, 0.80f, 0.82f);
    glLineWidth(1.5f);
    glBegin(GL_LINE_STRIP);
    for (i = 0; i <= 18; i++) {
        float a = (float)i / 18.0f * PI;
        glVertex2f(px + cosf(a) * 30, py + 5 + sinf(a) * 20);
    }
    glEnd();
    glLineWidth(1.0f);

    /* beach towel */
    glColor3f(0.95f, 0.45f, 0.18f);
    glBegin(GL_QUADS);
    glVertex2f(px - 22, py - 12);
    glVertex2f(px + 20, py - 12);
    glVertex2f(px + 20, py - 5);
    glVertex2f(px - 22, py - 5);
    glEnd();
    /* towel stripes */
    glColor3f(1.0f, 1.0f, 1.0f);
    for (i = -18; i <= 18; i += 6) {
        glBegin(GL_LINES);
        glVertex2f(px + i, py - 12);
        glVertex2f(px + i, py - 5);
        glEnd();
    }
}

/*
   summer_drawBall    bouncing beach ball
                                               */
void summer_drawBall(void)
{
    int i;
    /* body */
    glColor3f(1.0f, 0.90f, 0.10f);
    summer_drawCircle(summer_ballX, summer_ballY, 11);

    /* coloured segments */
    float segCols[4][3] = {
        {1.0f, 0.15f, 0.15f},
        {0.15f, 0.55f, 1.00f},
        {0.15f, 0.80f, 0.20f},
        {0.90f, 0.10f, 0.70f}
    };
    for (i = 0; i < 4; i++) {
        float a1 = i * PI / 2.0f;
        float a2 = a1 + PI / 2.0f;
        glColor3f(segCols[i][0], segCols[i][1], segCols[i][2]);
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(summer_ballX, summer_ballY);
        int j;
        for (j = 0; j <= 25; j++) {
            float a = a1 + (a2 - a1) * j / 25.0f;
            glVertex2f(summer_ballX + cosf(a) * 11, summer_ballY + sinf(a) * 11);
        }
        glEnd();
    }
    /* shine */
    glColor3f(1.0f, 1.0f, 1.0f);
    summer_drawCircle(summer_ballX + 3, summer_ballY + 4, 3);

    /* ground shadow */
    glColor3f(0.15f, 0.50f, 0.08f);
    glBegin(GL_QUADS);
    glVertex2f(summer_ballX - 9, 192);
    glVertex2f(summer_ballX + 9, 192);
    glVertex2f(summer_ballX + 7, 195);
    glVertex2f(summer_ballX - 7, 195);
    glEnd();
}

/*
   summer_drawKite    animated kite in sky
                                               */
void summer_drawKite(void)
{
    float x = summer_kiteX, y = summer_kiteY;
    int i;

    /* layered sport kite body */
    glColor3f(0.95f, 0.10f, 0.12f);
    glBegin(GL_TRIANGLES);
    glVertex2f(x,      y + 20);
    glVertex2f(x - 22, y);
    glVertex2f(x,      y);
    glEnd();
    glColor3f(0.08f, 0.44f, 0.95f);
    glBegin(GL_TRIANGLES);
    glVertex2f(x,      y + 20);
    glVertex2f(x,      y);
    glVertex2f(x + 22, y);
    glEnd();
    glColor3f(1.0f, 0.80f, 0.12f);
    glBegin(GL_TRIANGLES);
    glVertex2f(x,      y - 20);
    glVertex2f(x - 22, y);
    glVertex2f(x,      y);
    glEnd();
    glColor3f(0.08f, 0.70f, 0.30f);
    glBegin(GL_TRIANGLES);
    glVertex2f(x,      y - 20);
    glVertex2f(x,      y);
    glVertex2f(x + 22, y);
    glEnd();

    /* cross spars */
    glColor3f(0.55f, 0.28f, 0.08f);
    glLineWidth(1.5f);
    glBegin(GL_LINES);
    glVertex2f(x - 22, y); glVertex2f(x + 22, y);
    glVertex2f(x, y + 20); glVertex2f(x, y - 20);
    glVertex2f(x - 22, y); glVertex2f(x, y + 20);
    glVertex2f(x + 22, y); glVertex2f(x, y - 20);
    glEnd();

    glColor3f(0.08f, 0.08f, 0.12f);
    glLineWidth(1.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(x, y + 20);
    glVertex2f(x + 22, y);
    glVertex2f(x, y - 20);
    glVertex2f(x - 22, y);
    glEnd();

    /* normal simple ribbon tail */
    glColor3f(0.98f, 0.86f, 0.16f);
    glLineWidth(1.5f);
    glBegin(GL_LINE_STRIP);
    for (i = 0; i <= 20; i++) {
        float t   = i * 5.0f;
        float wx  = x + sinf((summer_frame * 0.08f + i * 0.45f)) * 3.0f;
        glVertex2f(wx, y - 20 - t);
    }
    glEnd();

    /* string to ground */
    glColor3f(0.55f, 0.45f, 0.30f);
    glLineWidth(1.0f);
    glBegin(GL_LINE_STRIP);
    glVertex2f(x, y - 20);
    glVertex2f(x - 20, y - 60);
    glVertex2f(x - 30, y - 100);
    glVertex2f(x - 35, y - 140);
    glVertex2f(340, 210);
    glEnd();
    glLineWidth(1.0f);
}

/*
   summer_drawIceCreamCart    colourful cart on road
                                               */
void summer_drawIceCreamCart(void)
{
    float x = 415.0f, y = 195.0f;

    /* wheels */
    glColor3f(0.20f, 0.20f, 0.22f);
    summer_drawCircle(x + 12, y - 4, 7);
    summer_drawCircle(x + 48, y - 4, 7);
    glColor3f(0.70f, 0.70f, 0.72f);
    summer_drawCircle(x + 12, y - 4, 4);
    summer_drawCircle(x + 48, y - 4, 4);

    /* cart body */
    glColor3f(0.18f, 0.55f, 0.95f);
    summer_drawRectangle(x, y, x + 60, y + 22);

    /* body face panel */
    glColor3f(0.30f, 0.68f, 1.00f);
    summer_drawRectangle(x + 2, y + 2, x + 58, y + 20);

    /* summer_display window */
    glColor3f(0.90f, 0.96f, 1.00f);
    summer_drawRectangle(x + 5, y + 6, x + 32, y + 18);

    /* ice cream scoops in window */
    glColor3f(1.00f, 0.70f, 0.75f);  /* strawberry */
    summer_drawCircle(x + 11, y + 14, 5);
    glColor3f(0.65f, 0.85f, 1.00f);  /* blueberry */
    summer_drawCircle(x + 19, y + 14, 5);
    glColor3f(0.70f, 1.00f, 0.72f);  /* mint */
    summer_drawCircle(x + 27, y + 14, 5);

    /* price sign on side */
    glColor3f(0.95f, 0.88f, 0.10f);
    summer_drawRectangle(x + 34, y + 6, x + 57, y + 18);
    glColor3f(0.80f, 0.12f, 0.08f);
    summer_drawRectangle(x + 36, y + 8, x + 55, y + 16);

    /* handle */
    glColor3f(0.14f, 0.36f, 0.72f);
    glLineWidth(2.5f);
    glBegin(GL_LINES);
    glVertex2f(x,     y + 11);
    glVertex2f(x - 9, y + 11);
    glEnd();
    glLineWidth(1.0f);

    /* awning */
    glColor3f(1.00f, 0.25f, 0.18f);
    glBegin(GL_TRIANGLES);
    glVertex2f(x - 5,  y + 22);
    glVertex2f(x + 65, y + 22);
    glVertex2f(x + 30, y + 32);
    glEnd();
    /* awning stripe */
    glColor3f(1.00f, 1.00f, 1.00f);
    glBegin(GL_TRIANGLES);
    glVertex2f(x + 5,  y + 22);
    glVertex2f(x + 20, y + 22);
    glVertex2f(x + 12, y + 29);
    glEnd();
    glBegin(GL_TRIANGLES);
    glVertex2f(x + 30, y + 22);
    glVertex2f(x + 45, y + 22);
    glVertex2f(x + 37, y + 29);
    glEnd();
}

/*
   summer_drawWaterPuddle    replaced by puddles /
   used for beach wet-sand pools
                                               */
void summer_drawWaterPuddle(void)
{
    glColor3f(0.40f, 0.68f, 0.90f);
    summer_drawCircle(500, 80,  16);
    summer_drawCircle(650, 55,  11);
    summer_drawCircle(720, 100, 9);
}

/*
   Keyboard    N night, Q ship speed, S/R bus, I/D car speed
                                               */
void summer_handleKeypress(
    unsigned char key,
    int x,
    int y
)
{
    if(key=='n'||key=='N')
        summer_isNight = !summer_isNight;

    if(key=='4')
        summer_isNight = false;

    if(key=='q'||key=='Q') {
        summer_boatSpeed += 0.35f;
        if (summer_boatSpeed > 4.0f)
            summer_boatSpeed = 4.0f;
    }

    if(key=='p'||key=='P') {
        summer_boatSpeed -= 0.35f;
        if (summer_boatSpeed < 0.35f)
            summer_boatSpeed = 0.35f;
    }

    if(key=='s'||key=='S')
        summer_busMove=0;

    if(key=='r'||key=='R')
        summer_busMove=1;

    if(key=='i'||key=='I') {
        summer_carSpeed += 0.4f;
        if (summer_carSpeed > 5.0f)
            summer_carSpeed = 5.0f;
    }

    if(key=='d'||key=='D') {
        summer_carSpeed -= 0.4f;
        if (summer_carSpeed < 0.4f)
            summer_carSpeed = 0.4f;
    }

    glutPostRedisplay();
}

/*
   summer_update    timer callback
                                               */
void summer_update(int value)
{
    int i;
    float windSpeed = (summer_windMode == 0) ? 0.3f :
                      (summer_windMode == 1) ? 0.6f : 1.2f;
    summer_frame++;

// BUS

if(summer_busMove)
{
    summer_busX += summer_busSpeed;

    if(summer_busX > 850)
        summer_busX = -100;
}

    /* birds */
    for (i = 0; i < 5; i++) {
        summer_birdPos[i][0] += summer_birdDir[i] * 1.1f;
        summer_birdPos[i][1] += 0.25f * sinf(summer_frame * 0.055f + i);
        if (summer_birdPos[i][0] >  830) summer_birdPos[i][0] = -30;
        if (summer_birdPos[i][0] <  -30) summer_birdPos[i][0] =  830;
    }

    /* car */
    summer_carX += summer_carSpeed;
    if (summer_carX > 830) summer_carX = -100;

    /* boat */
    summer_boatX += summer_boatDir * summer_boatSpeed;
    if (summer_boatX >  760) summer_boatDir = -1;
    if (summer_boatX <  -80) summer_boatDir =  1;

    /* kite */
    summer_kiteX += summer_kiteDir * (0.8f + windSpeed * 0.5f);
    summer_kiteY += sinf(summer_frame * 0.05f) * 0.6f;
    if (summer_kiteX > 680) summer_kiteDir = -1;
    if (summer_kiteX < 220) summer_kiteDir =  1;


    glutPostRedisplay();
    /* Timer scheduling is handled by the merged update callback. */
}

/*
   summer_display
                                               */
void summer_display(void)
{
    glClear(GL_COLOR_BUFFER_BIT);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 800.0, 0.0, 600.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    /*    BACKGROUND    */
    summer_drawSky();
    summer_drawSun();
    summer_drawClouds();
    summer_drawBirds();
    summer_drawKite();

    /*    RIVER ZONE    */
    summer_drawHills();

    summer_drawRiver();

    summer_drawBoat();


    /*    GROUND / FOREGROUND    */
    summer_drawGround();
    summer_drawBeach();

    summer_drawSmallHouse();
    summer_drawRoad();
    summer_drawCar();
    summer_drawBus();

     summer_drawTree();
        summer_drawBall();


    summer_drawBuilding();
     summer_drawUmbrella();
    summer_drawIceCreamCart();

    summer_drawBench();

    glutSwapBuffers();
}

/*
   summer_reshape
                                               */
void summer_reshape(GLsizei width, GLsizei height)
{
    if (height == 0) height = 1;
    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 800.0, 0.0, 600.0);
    glMatrixMode(GL_MODELVIEW);
}


/* Original standalone main removed for merged project. */

/* ========================= Rainy Scene ========================== */

/////////////////////////////////////////////////////////// 2 For Rainy Season :


float rainy_raindrops[300][2];
int rainy_rainSpeed[300];

float rainy_birdPos[5][2];
int rainy_birdDir[5];

float rainy_carX = -100.0f;
float rainy_boatX = 480.0f;
int rainy_boatDir = 1;
int rainy_lightningTimer = 0;
int rainy_lightningVisible = 0;
int rainy_frame = 0;
int rainy_rainMode = 1;
float rainy_car2X = 850.0f;

float rainy_busX = -250.0f;
bool rainy_busStop = false;

float rainy_vehicleSpeed = 1.6f;
bool rainy_fastMode = false;


void rainy_drawCircle(float x, float y, float radius) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y);
    for (int i = 0; i <= 100; i++) {
        float angle = 2.0f * PI * i / 100;
        float dx = radius * cos(angle);
        float dy = radius * sin(angle);
        glVertex2f(x + dx, y + dy);
    }
    glEnd();
}

void rainy_drawRectangle(float x1, float y1, float x2, float y2) {
    glBegin(GL_QUADS);
    glVertex2f(x1, y1);
    glVertex2f(x2, y1);
    glVertex2f(x2, y2);
    glVertex2f(x1, y2);
    glEnd();
}

void rainy_init(void) {
    int i;


    for (i = 0; i < 300; i++) {
        rainy_raindrops[i][0] = (float)((i * 37) % 800);
        rainy_raindrops[i][1] = (float)((i * 53) % 600);
        rainy_rainSpeed[i] = 7 + (i % 5);
    }


    for (i = 0; i < 5; i++) {
        rainy_birdPos[i][0] = 80.0f + i * 135.0f;
        rainy_birdPos[i][1] = 385.0f + i * 14.0f;
        rainy_birdDir[i] = (i % 2) * 2 - 1;
    }

    glClearColor(0.08f, 0.08f, 0.12f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 800.0, 0.0, 600.0);
    glMatrixMode(GL_MODELVIEW);
}

void rainy_drawSky(void) {
    glBegin(GL_QUADS);
    glColor3f(0.18f, 0.19f, 0.28f);
    glVertex2f(0, 600);
    glVertex2f(800, 600);
    glColor3f(0.34f, 0.36f, 0.42f);
    glVertex2f(800, 340);
    glVertex2f(0, 340);
    glEnd();
}

void rainy_drawSun(void) {
    glColor3f(0.45f, 0.40f, 0.10f);
    rainy_drawCircle(690, 495, 58);
    glColor3f(0.55f, 0.48f, 0.15f);
    rainy_drawCircle(690, 495, 35);
}



void rainy_drawOneCloud(float cx, float cy, float s) {
    // Layer 1 - darkest base
    glColor3f(0.08f, 0.08f, 0.10f);
    rainy_drawCircle(cx,           cy,        55 * s);
    rainy_drawCircle(cx + 55 * s,  cy - 5*s,  60 * s);
    rainy_drawCircle(cx + 115*s,   cy,        50 * s);
    rainy_drawCircle(cx - 50*s,    cy - 5*s,  45 * s);
    rainy_drawCircle(cx + 165*s,   cy - 5*s,  42 * s);

    // Layer 2 - mid
    glColor3f(0.13f, 0.13f, 0.16f);
    rainy_drawCircle(cx - 30*s,    cy + 18*s, 38 * s);
    rainy_drawCircle(cx + 20*s,    cy + 28*s, 48 * s);
    rainy_drawCircle(cx + 75*s,    cy + 32*s, 52 * s);
    rainy_drawCircle(cx + 130*s,   cy + 22*s, 44 * s);
    rainy_drawCircle(cx + 178*s,   cy + 10*s, 36 * s);

    // Layer 3
    glColor3f(0.18f, 0.18f, 0.22f);
    rainy_drawCircle(cx + 5*s,     cy + 45*s, 32 * s);
    rainy_drawCircle(cx + 48*s,    cy + 52*s, 38 * s);
    rainy_drawCircle(cx + 98*s,    cy + 55*s, 42 * s);
    rainy_drawCircle(cx + 148*s,   cy + 45*s, 34 * s);

    // Layer 4 - dark
    glColor3f(0.06f, 0.06f, 0.08f);
    rainy_drawCircle(cx + 20*s,    cy - 18*s, 40 * s);
    rainy_drawCircle(cx + 80*s,    cy - 20*s, 45 * s);
    rainy_drawCircle(cx + 135*s,   cy - 18*s, 38 * s);

    // Layer 5
    glColor3f(0.22f, 0.22f, 0.27f);
    rainy_drawCircle(cx + 55*s,    cy + 65*s, 25 * s);
    rainy_drawCircle(cx + 100*s,   cy + 68*s, 28 * s);
}

void rainy_drawDarkClouds(void) {

    rainy_drawOneCloud( 30,  510, 0.90f);
    rainy_drawOneCloud(230,  525, 1.05f);
    rainy_drawOneCloud(460,  515, 0.95f);
    rainy_drawOneCloud(660,  505, 0.85f);
}

void rainy_drawLightning(void) {
    if (!rainy_lightningVisible) return;

    glLineWidth(3);
    glColor3f(1.0f, 1.0f, 0.88f);
    glBegin(GL_LINE_STRIP);
    glVertex2f(360, 498);
    glVertex2f(348, 445);
    glVertex2f(368, 405);
    glVertex2f(352, 365);
    glVertex2f(372, 328);
    glVertex2f(358, 295);
    glEnd();


}


void rainy_drawRiver(void) {
    int i;
    glBegin(GL_QUADS);
    glColor3f(0.08f, 0.16f, 0.30f);
    glVertex2f(0, 280);
    glVertex2f(800, 280);
    glColor3f(0.06f, 0.12f, 0.25f);
    glVertex2f(800, 340);
    glVertex2f(0, 340);
    glEnd();

    // River ripple lines
    glColor3f(0.18f, 0.28f, 0.44f);
    for (i = 0; i < 18; i++) {
        float x = (float)((int)(i * 50.0f + rainy_frame * 0.35f) % 850) - 25.0f;
        float y = 295.0f + (i % 4) * 11.0f;
        glBegin(GL_LINES);
        glVertex2f(x, y);
        glVertex2f(x + 22, y);
        glEnd();
    }
}

void rainy_drawBridge(void) {
    int i;
    glColor3f(0.48f, 0.33f, 0.20f);
    rainy_drawRectangle(382, 268, 448, 352);

    glColor3f(0.56f, 0.40f, 0.24f);
    for (i = 0; i < 9; i++)
        rainy_drawRectangle(386, 272 + i * 9, 444, 275 + i * 9);

    glColor3f(0.36f, 0.24f, 0.14f);
    rainy_drawRectangle(378, 266, 384, 354);
    rainy_drawRectangle(446, 266, 452, 354);

    glColor3f(0.42f, 0.30f, 0.18f);
    glBegin(GL_QUADS);
    glVertex2f(370, 262);
    glVertex2f(460, 262);
    glVertex2f(448, 268);
    glVertex2f(382, 268);
    glVertex2f(382, 352);
    glVertex2f(448, 352);
    glVertex2f(460, 358);
    glVertex2f(370, 358);
    glEnd();
}

void rainy_drawBoat(void) {
    float x = rainy_boatX, y = 300.0f;

    glColor3f(0.48f, 0.20f, 0.06f);
    glBegin(GL_QUADS);
    glVertex2f(x,      y + 11);
    glVertex2f(x + 58, y + 11);
    glVertex2f(x + 50, y);
    glVertex2f(x + 8,  y);
    glEnd();

    glColor3f(0.65f, 0.35f, 0.12f);
    rainy_drawRectangle(x + 4,  y + 9,  x + 54, y + 11);

    glColor3f(0.58f, 0.30f, 0.10f);
    rainy_drawRectangle(x + 14, y + 11, x + 40, y + 22);

    glColor3f(0.45f, 0.65f, 0.88f);
    rainy_drawRectangle(x + 18, y + 14, x + 24, y + 19);
    rainy_drawRectangle(x + 28, y + 14, x + 34, y + 19);

    // Mast
    glColor3f(0.28f, 0.28f, 0.28f);
    glLineWidth(2);
    glBegin(GL_LINES);
    glVertex2f(x + 30, y + 22);
    glVertex2f(x + 30, y + 48);
    glEnd();
    glLineWidth(1);

    // Sail
    glColor3f(0.82f, 0.12f, 0.10f);
    glBegin(GL_TRIANGLES);
    glVertex2f(x + 30, y + 48);
    glVertex2f(x + 30, y + 36);
    glVertex2f(x + 48, y + 42);
    glEnd();
}

void rainy_drawBoatTerminal(void) {
    glColor3f(0.42f, 0.28f, 0.16f);
    rainy_drawRectangle(610, 338, 710, 348);

    glColor3f(0.32f, 0.22f, 0.13f);
    rainy_drawRectangle(622, 300, 628, 338);
    rainy_drawRectangle(692, 300, 698, 338);

    glColor3f(0.58f, 0.58f, 0.52f);
    rainy_drawRectangle(632, 348, 688, 374);

    glColor3f(0.28f, 0.28f, 0.26f);
    rainy_drawRectangle(640, 354, 680, 368);

    // Roof
    glColor3f(0.38f, 0.22f, 0.12f);
    glBegin(GL_TRIANGLES);
    glVertex2f(622, 374);
    glVertex2f(698, 374);
    glVertex2f(660, 398);
    glEnd();

    glColor3f(0.48f, 0.33f, 0.19f);
    rainy_drawRectangle(620, 348, 624, 374);
    rainy_drawRectangle(696, 348, 700, 374);
}

void rainy_drawGrass(void) {
    int i;
    glColor3f(0.10f, 0.28f, 0.07f);
    rainy_drawRectangle(0, 338, 800, 350);
    rainy_drawRectangle(0, 268, 800, 280);

}

void rainy_drawGround(void) {
    glBegin(GL_QUADS);
    glColor3f(0.13f, 0.22f, 0.09f);
    glVertex2f(0,   0);
    glVertex2f(800, 0);
    glColor3f(0.16f, 0.26f, 0.11f);
    glVertex2f(800, 190);
    glVertex2f(0,   190);
    glEnd();
}

void rainy_drawHouse(void) {



    //  MAIN WALL
    glColor3f(0.55f, 0.40f, 0.28f);
    rainy_drawRectangle(35, 95, 155, 190);


    // TRIANGLE ROOF
    glColor3f(0.30f, 0.10f, 0.08f);

    glBegin(GL_TRIANGLES);
    glVertex2f(18, 190);
    glVertex2f(95, 255);
    glVertex2f(172, 190);
    glEnd();

    //  ROOF LOWER BORDER
    glColor3f(0.18f, 0.07f, 0.05f);

    glBegin(GL_QUADS);
    glVertex2f(20, 188);
    glVertex2f(170, 188);
    glVertex2f(160, 198);
    glVertex2f(30, 198);
    glEnd();



    // CHIMNEY
    glColor3f(0.42f, 0.20f, 0.14f);
    rainy_drawRectangle(120, 208, 136, 255);

    glColor3f(0.25f, 0.08f, 0.05f);
    rainy_drawRectangle(117, 252, 139, 260);


    // DOOR SHADOW
    glColor3f(0.15f, 0.08f, 0.03f);
    rainy_drawRectangle(73, 92, 112, 150);

    //  DOOR
    glColor3f(0.32f, 0.16f, 0.07f);
    rainy_drawRectangle(76, 95, 110, 148);



    // DOOR KNOB
    glColor3f(0.85f, 0.72f, 0.20f);
    rainy_drawCircle(103, 122, 2);

    // DOOR STEP
    glColor3f(0.35f, 0.35f, 0.35f);
    rainy_drawRectangle(68, 90, 118, 96);

    //  LEFT WINDOW FRAME
    glColor3f(0.22f, 0.12f, 0.05f);
    rainy_drawRectangle(42, 148, 70, 180);

    // Window glass
    glColor3f(0.95f, 0.82f, 0.38f);
    rainy_drawRectangle(45, 151, 67, 177);


    // RIGHT WINDOW FRAME
    glColor3f(0.22f, 0.12f, 0.05f);
    rainy_drawRectangle(118, 148, 146, 180);

    // Window glass
    glColor3f(0.95f, 0.82f, 0.38f);
    rainy_drawRectangle(121, 151, 143, 177);


    // HOUSE SIDE SHADOW
   glColor3f(0.28f, 0.18f, 0.12f);

    glBegin(GL_QUADS);
    glVertex2f(155, 95);
    glVertex2f(170, 105);
    glVertex2f(170, 190);
    glVertex2f(155, 190);
    glEnd();
}

void rainy_drawTreeAt(float x, float y, float scale) {
    // Trunk
    glColor3f(0.25f, 0.13f, 0.05f);
    rainy_drawRectangle(x - 6 * scale, y-5, x + 6 * scale, y + 48 * scale);


    // Bottom layer
    glColor3f(0.04f, 0.16f, 0.05f);
    rainy_drawCircle(x - 22 * scale, y + 50 * scale, 30 * scale);
    rainy_drawCircle(x + 22 * scale, y + 50 * scale, 30 * scale);
    rainy_drawCircle(x,              y + 48 * scale, 34 * scale);

    // Second layer
    glColor3f(0.05f, 0.22f, 0.07f);
    rainy_drawCircle(x - 26 * scale, y + 68 * scale, 26 * scale);
    rainy_drawCircle(x + 26 * scale, y + 68 * scale, 26 * scale);
    rainy_drawCircle(x,              y + 72 * scale, 30 * scale);
    rainy_drawCircle(x - 10 * scale, y + 60 * scale, 20 * scale);
    rainy_drawCircle(x + 10 * scale, y + 60 * scale, 20 * scale);

    // Third layer
    glColor3f(0.06f, 0.28f, 0.09f);
    rainy_drawCircle(x - 18 * scale, y + 90 * scale, 24 * scale);
    rainy_drawCircle(x + 18 * scale, y + 90 * scale, 24 * scale);
    rainy_drawCircle(x,              y + 95 * scale, 27 * scale);

    // Fourth layer
    glColor3f(0.08f, 0.33f, 0.11f);
    rainy_drawCircle(x - 12 * scale, y + 112 * scale, 20 * scale);
    rainy_drawCircle(x + 12 * scale, y + 112 * scale, 20 * scale);
    rainy_drawCircle(x,              y + 118 * scale, 23 * scale);

    // Top cap
    glColor3f(0.10f, 0.38f, 0.13f);
    rainy_drawCircle(x - 6  * scale, y + 132 * scale, 15 * scale);
    rainy_drawCircle(x + 6  * scale, y + 132 * scale, 15 * scale);
    rainy_drawCircle(x,              y + 140 * scale, 17 * scale);
}

void rainy_drawTree(void) {

    // Existing front trees
    rainy_drawTreeAt(170, 188, 1.00f);
    rainy_drawTreeAt(235, 185, 0.75f);
    rainy_drawTreeAt(650, 185, 0.90f);
    rainy_drawTreeAt(710, 182, 0.65f);

    // tree  on opposite side

    rainy_drawTreeAt(120, 350, 0.40f);

    rainy_drawTreeAt(250, 348, 0.38f);
    rainy_drawTreeAt(320, 352, 0.42f);
}

void rainy_drawRoad(void) {
    int i;
    glBegin(GL_QUADS);
    glColor3f(0.20f, 0.20f, 0.23f);
    glVertex2f(0,   200);
    glVertex2f(800, 200);
    glColor3f(0.26f, 0.26f, 0.28f);
    glVertex2f(800, 265);
    glVertex2f(0,   265);
    glEnd();

    glColor3f(0.38f, 0.38f, 0.36f);
    rainy_drawRectangle(0, 265, 800, 270);
    rainy_drawRectangle(0, 196, 800, 200);

    // yellow line
    glColor3f(0.82f, 0.82f, 0.18f);
   for (i = 0; i < 24; i++) {
    float x = i * 38.0f;
    rainy_drawRectangle(x, 231, x + 20, 233);
}
}

void rainy_drawWaterPuddle(void) {
    // Puddles
    glColor3f(0.14f, 0.22f, 0.36f);
    rainy_drawCircle(500, 80,  22);
    rainy_drawCircle(650, 55,  16);
    rainy_drawCircle(720, 100, 13);
}

void rainy_drawLampPost(void) {
    // Post
    glColor3f(0.28f, 0.28f, 0.30f);
    rainy_drawRectangle(358, 195, 363, 268);

    // Arm
    glBegin(GL_QUADS);
    glVertex2f(360, 265);
    glVertex2f(376, 262);
    glVertex2f(376, 264);
    glVertex2f(360, 267);
    glEnd();

    // Lamp housing
    glColor3f(0.32f, 0.32f, 0.34f);
    rainy_drawRectangle(370, 258, 384, 264);

    // Lamp glow
    glColor3f(0.70f, 0.60f, 0.25f);
    rainy_drawRectangle(372, 259, 382, 263);

    // Light cone
    glBegin(GL_TRIANGLES);
        glColor3f(0.65f, 0.55f, 0.10f);
        glVertex2f(377, 263);
        glColor3f(0.10f, 0.09f, 0.02f);
        glVertex2f(350, 193);
        glColor3f(0.10f, 0.09f, 0.02f);
        glVertex2f(408, 193);
    glEnd();
}

void rainy_drawBench(void) {
    int i;
    // Seat back
    glColor3f(0.38f, 0.22f, 0.10f);
    rainy_drawRectangle(455, 196, 497, 200);

    // Seat
    glColor3f(0.42f, 0.26f, 0.12f);
    rainy_drawRectangle(455, 200, 497, 213);

    // Legs
    glColor3f(0.22f, 0.22f, 0.24f);
    rainy_drawRectangle(458, 182, 461, 196);
    rainy_drawRectangle(491, 182, 494, 196);

    // Slats
    glColor3f(0.32f, 0.20f, 0.08f);
    for (i = 0; i < 3; i++) {
        glBegin(GL_LINES);
        glVertex2f(457, 202 + i * 4);
        glVertex2f(495, 202 + i * 4);
        glEnd();
    }
}
void rainy_drawBuilding(float x, float y, float scale) {

    // Main body
    glColor3f(0.38f, 0.38f, 0.42f);
    rainy_drawRectangle(x, y, x + 80 * scale, y + 140 * scale);

    // Side shade
    glColor3f(0.28f, 0.28f, 0.32f);
    rainy_drawRectangle(x + 70 * scale, y,
                  x + 80 * scale, y + 140 * scale);

    // Roof
    glColor3f(0.20f, 0.20f, 0.22f);
    rainy_drawRectangle(x - 3 * scale, y + 140 * scale,
                  x + 83 * scale, y + 148 * scale);

    // Windows
    glColor3f(0.85f, 0.82f, 0.45f);

    for (int row = 0; row < 5; row++) {

        for (int col = 0; col < 3; col++) {

            float wx = x + 12 * scale + col * 22 * scale;
            float wy = y + 18 * scale + row * 24 * scale;

            rainy_drawRectangle(wx, wy,
                          wx + 12 * scale,
                          wy + 14 * scale);
        }
    }

    // Door
    glColor3f(0.18f, 0.18f, 0.18f);
    rainy_drawRectangle(x + 30 * scale, y,
                  x + 48 * scale, y + 24 * scale);
}

void rainy_drawBusStop(void) {
    // Roof
    glColor3f(0.32f, 0.32f, 0.38f);
    rainy_drawRectangle(556, 228, 620, 231);

    // Back pole
    glColor3f(0.28f, 0.42f, 0.32f);
    rainy_drawRectangle(612, 184, 617, 228);

    // Front pole
    glColor3f(0.32f, 0.32f, 0.34f);
    rainy_drawRectangle(560, 184, 563, 228);

    // Sign board
    glColor3f(0.68f, 0.18f, 0.12f);
    rainy_drawRectangle(608, 218, 632, 234);
    glColor3f(1.0f, 1.0f, 1.0f);
    rainy_drawRectangle(611, 221, 629, 231);

    // Seat/shelter
    glColor3f(0.48f, 0.48f, 0.48f);
    rainy_drawRectangle(570, 200, 592, 223);
}

void rainy_drawCar(void) {
    float x = rainy_carX, y = 250.0f;

    // Car body
    glColor3f(0.12f, 0.28f, 0.58f);
    rainy_drawRectangle(x, y, x + 65, y + 13);

    // Car roof
    glColor3f(0.10f, 0.22f, 0.48f);
    glBegin(GL_QUADS);
    glVertex2f(x + 14, y + 13);
    glVertex2f(x + 48, y + 13);
    glVertex2f(x + 44, y + 24);
    glVertex2f(x + 18, y + 24);
    glEnd();

    // Windows
    glColor3f(0.38f, 0.52f, 0.72f);
    rainy_drawRectangle(x + 16, y + 14, x + 22, y + 23);
    rainy_drawRectangle(x + 24, y + 14, x + 38, y + 23);
    rainy_drawRectangle(x + 40, y + 14, x + 47, y + 23);

    // Wheels
    glColor3f(0.12f, 0.12f, 0.12f);
    rainy_drawCircle(x + 14, y - 1, 6);
    rainy_drawCircle(x + 52, y - 1, 6);

    // Headlight
    glColor3f(0.88f, 0.88f, 0.45f);
    rainy_drawRectangle(x + 63, y + 2, x + 65, y + 7);

    // Headlight beam (solid triangle, no alpha)
    glColor3f(0.30f, 0.30f, 0.16f);
    glBegin(GL_TRIANGLES);
    glVertex2f(x + 65, y + 3);
    glVertex2f(x + 65, y + 8);
    glVertex2f(x + 92, y + 5);
    glEnd();
}
void rainy_drawBus() {
    float x = rainy_busX, y = 238.0f;

    // Bus body
    glColor3f(0.70f, 0.15f, 0.12f);
    rainy_drawRectangle(x+8, y, x + 130, y + 35);

    // Upper body
    glColor3f(0.82f, 0.20f, 0.15f);
    rainy_drawRectangle(x + 10, y + 35, x + 115, y + 60);

    // Windows
    glColor3f(0.55f, 0.75f, 0.90f);

    for (int i = 0; i < 5; i++) {
        rainy_drawRectangle(x + 15 + i * 20, y + 35,
                      x + 30 + i * 20, y + 50);
    }

    // Front glass

    // Door
    glColor3f(0.25f, 0.25f, 0.28f);
    rainy_drawRectangle(x + 75, y, x + 90, y + 35);

    // Wheels
    glColor3f(0.08f, 0.08f, 0.08f);
    rainy_drawCircle(x + 25, y - 2, 9);
    rainy_drawCircle(x + 100, y - 2, 9);

    // Headlight
    glColor3f(1.0f, 1.0f, 0.6f);
    rainy_drawRectangle(x + 128, y + 8, x + 130, y + 15);
}
void rainy_drawSecondCar() {

    float x = rainy_car2X, y = 212.0f;

    // Body
    glColor3f(0.72f, 0.15f, 0.18f);
    rainy_drawRectangle(x, y, x + 60, y + 12);

    // Roof
    glColor3f(0.58f, 0.10f, 0.12f);

    glBegin(GL_QUADS);
    glVertex2f(x + 12, y + 12);
    glVertex2f(x + 45, y + 12);
    glVertex2f(x + 40, y + 22);
    glVertex2f(x + 18, y + 22);
    glEnd();

    // Windows
    glColor3f(0.55f, 0.72f, 0.90f);
    rainy_drawRectangle(x + 18, y + 13, x + 25, y + 21);
    rainy_drawRectangle(x + 27, y + 13, x + 38, y + 21);

    // Wheels
    glColor3f(0.08f, 0.08f, 0.08f);
    rainy_drawCircle(x + 12, y - 1, 5);
    rainy_drawCircle(x + 48, y - 1, 5);
}

void rainy_drawRain(void) {
    int i;
    int rainCount = 220;
    float rainLength = 18.0f;

    if (rainy_rainMode == 0) {
        rainCount  = 120;
        rainLength = 12.0f;
    } else if (rainy_rainMode == 2) {
        rainCount  = 300;
        rainLength = 24.0f;
    }

    glColor3f(0.50f, 0.60f, 0.70f);
    glLineWidth(1.0f);
    glBegin(GL_LINES);
    for (i = 0; i < rainCount; i++) {
        glVertex2f(rainy_raindrops[i][0],        rainy_raindrops[i][1]);
        glVertex2f(rainy_raindrops[i][0] - 5.0f, rainy_raindrops[i][1] - rainLength);
    }
    glEnd();
    glLineWidth(1.0f);
}

// Keyboard - same pattern as userintraction_code
void rainy_handleKeypress(unsigned char key, int x, int y) {

    switch (key) {

        case 'r':
        case 'R':
            rainy_rainMode++;
            if (rainy_rainMode > 2)
                rainy_rainMode = 0;
            break;

        // Stop / Run bus
        case 'b':
        case 'B':
            rainy_busStop = !rainy_busStop;
            break;

        // Speed control
        case 's':
        case 'S':

            rainy_fastMode = !rainy_fastMode;

            if (rainy_fastMode)
                rainy_vehicleSpeed = 3.5f;
            else
                rainy_vehicleSpeed = 1.6f;

            break;
    }

    glutPostRedisplay();
}
// Timer animation - same as Lab_Animation_Timer
void rainy_update(int value) {
    int i;
    rainy_frame++;

    // Update rainy_raindrops position
    for (i = 0; i < 300; i++) {
        rainy_raindrops[i][1] -= rainy_rainSpeed[i];
        rainy_raindrops[i][0] -= 0.6f;
        if (rainy_raindrops[i][1] < 0) {
            rainy_raindrops[i][1] = 600.0f;
            rainy_raindrops[i][0] = (float)((i * 47 + rainy_frame * 3) % 800);
        }
    }

    // Update birds
    for (i = 0; i < 5; i++) {
        rainy_birdPos[i][0] += rainy_birdDir[i] * 1.1f;
        rainy_birdPos[i][1] += 0.25f * sin(rainy_frame * 0.055f + i);
        if (rainy_birdPos[i][0] >  830) rainy_birdPos[i][0] = -30;
        if (rainy_birdPos[i][0] < -30)  rainy_birdPos[i][0] =  830;
    }


  // First car
rainy_carX += rainy_vehicleSpeed;

if (rainy_carX > 830)
    rainy_carX = -100;

// Second car
rainy_car2X -= rainy_vehicleSpeed + 0.8f;

if (rainy_car2X < -120)
    rainy_car2X = 850;

// Bus
if (!rainy_busStop)
    rainy_busX += rainy_vehicleSpeed - 0.3f;

if (rainy_busX > 900)
    rainy_busX = -250;
    // Update boat (back and forth)
   rainy_boatX += rainy_boatDir * 1.0f;

if (rainy_boatX > 760)
    rainy_boatDir = -1;

if (rainy_boatX < -80)
    rainy_boatDir = 1;
    // Lightning timer
    rainy_lightningTimer++;
    if (rainy_lightningTimer > 220) {
        rainy_lightningVisible = 1;
        rainy_lightningTimer   = 0;
    }
    if (rainy_lightningVisible && rainy_lightningTimer > 5)
        rainy_lightningVisible = 0;

    glutPostRedisplay();
    /* Timer scheduling is handled by the merged update callback. */
}

void rainy_display(void) {

    glClear(GL_COLOR_BUFFER_BIT);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 800.0, 0.0, 600.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // BACKGROUND
    rainy_drawSky();
    rainy_drawSun();
   // drawRainbow();
    rainy_drawDarkClouds();
    rainy_drawLightning();
   // drawBirds();

    // RIVER AREA
    rainy_drawGrass();
    rainy_drawRiver();
     rainy_drawBoatTerminal();
    rainy_drawBoat();



    // GROUND
    rainy_drawGround();
   // Background buildings near rainbow side

rainy_drawBuilding(70, 350, 0.55f);
rainy_drawBuilding(170, 345, 0.48f);
rainy_drawBuilding(260, 352, 0.60f);
rainy_drawBuilding(360, 348, 0.50f);
    // ROAD FIRST
rainy_drawRoad();

rainy_drawCar();
rainy_drawSecondCar();

rainy_drawBus();
    // THEN OBJECTS ABOVE ROAD

    rainy_drawTree();
     rainy_drawHouse();
    rainy_drawWaterPuddle();
    rainy_drawLampPost();
    rainy_drawBench();
    rainy_drawBusStop();


    // RAIN LAST
    rainy_drawRain();

    glutSwapBuffers();
}

// rainy_reshape
void rainy_reshape(GLsizei width, GLsizei height) {
    if (height == 0) height = 1;
    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 800.0, 0.0, 600.0);
    glMatrixMode(GL_MODELVIEW);
}


/* Original standalone main removed for merged project. */

/* ========================= Winter Scene ========================= */

/////////////////////////////////////////////////////////// 3 For Winter Season :





#define MAX_SNOW 2000
#define MAX_SMOKE 10000



int winter_isDay = 1;
int winter_snowOn = 0;
int winter_carMoving = 1;
int winter_windOn = 0;
int winter_fogOn = 0;
int winter_auroraOn = 0;
int winter_lampOn = 0;
int winter_fireplaceOn = 1;



float winter_car1X = 100.0f;
float winter_car2X = 400.0f;
float winter_busX = -300.0f;
float winter_boatX = -100.0f;
float winter_boat2X = 620.0f;



float winter_cloudShift = 1.0f;
float winter_auroraPhase = 1.0f;
int winter_frame = 1;



float winter_snowflakes[MAX_SNOW][5];
float winter_smoke[MAX_SMOKE][70];



void winter_drawCircle(float x, float y, float radius) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y);
    for (int i = 0; i <= 100; i++) {
        float angle = 2.0f * PI * i / 100;
        float dx = radius * cos(angle);
        float dy = radius * sin(angle);
        glVertex2f(x + dx, y + dy);
    }
    glEnd();
}



void winter_drawRectangle(float x1, float y1, float x2, float y2) {
    glBegin(GL_QUADS);
    glVertex2f(x1, y1);
    glVertex2f(x2, y1);
    glVertex2f(x2, y2);
    glVertex2f(x1, y2);
    glEnd();
}



void winter_init(void) {
    int i;



    for (i = 0; i < MAX_SNOW; i++) {
        winter_snowflakes[i][0] = (float)((i * 37) % 800);
        winter_snowflakes[i][1] = (float)((i * 53) % 600);
        winter_snowflakes[i][2] = 1.0f + (float)(i % 5);//Snow speed
        winter_snowflakes[i][3] = 2.0f + (float)(i % 2);//Snow size
    }



    for (i = 0; i < MAX_SMOKE; i++) {
        int c = i % 3;
        if (c == 0) {
            winter_smoke[i][3] = 96.0f;
            winter_smoke[i][4] = 223.0f;
        } else if (c == 1) {
            winter_smoke[i][3] = 199.0f;
            winter_smoke[i][4] = 210.0f;
        } else {
            winter_smoke[i][3] = 330.0f;
            winter_smoke[i][4] = 211.0f;
        }
        winter_smoke[i][0] = winter_smoke[i][3] + (float)((i % 5) - 2);
        winter_smoke[i][1] = winter_smoke[i][4] + (float)((i * 13) % 60);
        winter_smoke[i][2] = (float)(i % 8);
    }



    glClearColor(0.08f, 0.10f, 0.18f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 800.0, 0.0, 600.0);//Set up 2D drawing coordinates
    glMatrixMode(GL_MODELVIEW);
}



void winter_drawSky(void) {
    if (winter_isDay) {
        glBegin(GL_QUADS);
        glColor3f(0.50f, 0.70f, 0.90f);// brighter sky
        glVertex2f(0, 600);
        glVertex2f(800, 600);
        glColor3f(0.80f, 0.90f, 1.00f);
        glVertex2f(800, 340);
        glVertex2f(0, 340);
        glEnd();
    } else {
        glBegin(GL_QUADS);
        glColor3f(0.05f, 0.05f, 0.20f);//darker sky
        glVertex2f(0, 600);
        glVertex2f(800, 600);
        glColor3f(0.10f, 0.15f, 0.35f);
        glVertex2f(800, 340);
        glVertex2f(0, 340);
        glEnd();
    }
}



void winter_drawSunOrMoon(void) {
    if (winter_isDay) {
        glColor3f(0.95f, 0.90f, 0.42f);
        winter_drawCircle(690, 495, 58);
        glColor3f(1.00f, 0.96f, 0.58f);
        winter_drawCircle(690, 495, 35);
    } else {
        glColor3f(0.18f, 0.18f, 0.30f);
        winter_drawCircle(690, 495, 72);
        glColor3f(0.96f, 0.96f, 0.84f);
        winter_drawCircle(690, 495, 50);
        glColor3f(0.84f, 0.84f, 0.70f);
        winter_drawCircle(675, 510, 8);
        winter_drawCircle(705, 485, 6);
    }
}



void winter_drawStars(void) {
    if (winter_isDay) return;



    glColor3f(1.0f, 1.0f, 1.0f);
    glPointSize(2.0f);
    glBegin(GL_POINTS);
    glVertex2f(100, 550);
    glVertex2f(200, 580);
    glVertex2f(300, 540);
    glVertex2f(400, 570);
    glVertex2f(500, 520);
    glVertex2f(600, 560);
    glVertex2f(700, 530);
    glVertex2f(150, 480);
    glVertex2f(250, 510);
    glVertex2f(350, 470);
    glVertex2f(450, 500);
    glVertex2f(550, 460);
    glVertex2f(650, 490);
    glVertex2f(750, 450);
    glEnd();
    glPointSize(1.0f);
}



void winter_drawAurora(void) {
    int s, j;



    if (!winter_auroraOn || winter_isDay) return;



    for (s = 0; s < 3; s++) {
        float xOff = 50.0f + s * 250.0f;
        float ph = winter_auroraPhase + s * 1.2f;



        if (s == 0) glColor3f(0.05f, 0.55f, 0.32f);
        if (s == 1) glColor3f(0.05f, 0.42f, 0.60f);
        if (s == 2) glColor3f(0.28f, 0.12f, 0.55f);



        glBegin(GL_TRIANGLE_STRIP);
        for (j = 0; j <= 20; j++) {
            float t = (float)j / 20.0f;
            float x = xOff + 250.0f * t;
            float yB = 400.0f + 20.0f * cos(ph + t * 4.0f);
            float yT = 550.0f + 30.0f * cos(ph * 1.3f + t * 3.0f);
            glVertex2f(x, yT);
            glVertex2f(x, yB);
        }
        glEnd();
    }
}



void winter_drawClouds(void) {
    float b = winter_isDay ? 1.0f : 0.35f;
    float x1 = 90.0f + winter_cloudShift;
    float x2 = 310.0f + winter_cloudShift;
    float x3 = 560.0f + winter_cloudShift;
    float x4 = -170.0f + winter_cloudShift;



    if (x1 > 900) x1 -= 1050;
    if (x2 > 900) x2 -= 1050;
    if (x3 > 900) x3 -= 1050;
    if (x4 > 900) x4 -= 1050;



    glColor3f(b * 0.86f, b * 0.90f, b * 1.02f);
    winter_drawCircle(x1, 515, 24);
    winter_drawCircle(x1 + 32, 528, 34);
    winter_drawCircle(x1 + 70, 518, 26);
    winter_drawRectangle(x1 - 22, 500, x1 + 92, 516);



    glColor3f(b * 0.76f, b * 0.82f, b * 0.96f);
    winter_drawCircle(x2, 485, 20);
    winter_drawCircle(x2 + 34, 498, 36);
    winter_drawCircle(x2 + 78, 490, 28);
    winter_drawCircle(x2 + 112, 482, 18);
    winter_drawRectangle(x2 - 16, 470, x2 + 125, 486);

//Clouds

    glColor3f(b * 0.90f, b * 0.92f, b);
    winter_drawCircle(x3, 530, 26);
    winter_drawCircle(x3 + 42, 542, 30);
    winter_drawCircle(x3 + 82, 532, 23);
    winter_drawRectangle(x3 - 24, 516, x3 + 102, 532);

//Clouds

    glColor3f(b * 0.70f, b * 0.78f, b * 0.94f);
    winter_drawCircle(x4, 555, 18);
    winter_drawCircle(x4 + 28, 565, 25);
    winter_drawCircle(x4 + 58, 556, 22);
    winter_drawCircle(x4 + 86, 548, 17);
    winter_drawRectangle(x4 - 14, 542, x4 + 100, 556);
}



void winter_drawMountains(void) {
    float shade = winter_isDay ? 1.0f : 0.5f;
    float sc = winter_isDay ? 1.0f : 0.7f;



    glColor3f(0.3f * shade, 0.35f * shade, 0.45f * shade);
    glBegin(GL_TRIANGLES);
    glVertex2f(0, 340);
    glVertex2f(150, 520);
    glVertex2f(300, 340);
    glVertex2f(200, 340);
    glVertex2f(400, 550);
    glVertex2f(600, 340);
    glVertex2f(500, 340);
    glVertex2f(700, 500);
    glVertex2f(800, 340);
    glEnd();



    glColor3f(0.9f * sc, 0.93f * sc, 0.98f * sc);
    glBegin(GL_TRIANGLES);
    glVertex2f(150, 520);
    glVertex2f(117, 480);
    glVertex2f(183, 480);
    glVertex2f(400, 550);
    glVertex2f(352, 500);
    glVertex2f(448, 500);
    glVertex2f(700, 500);
    glVertex2f(656, 465);
    glVertex2f(722, 465);
    glEnd();



    glColor3f(0.25f * shade, 0.30f * shade, 0.40f * shade);
    glBegin(GL_TRIANGLES);
    glVertex2f(-50, 340);
    glVertex2f(100, 460);
    glVertex2f(250, 340);
    glVertex2f(350, 340);
    glVertex2f(550, 480);
    glVertex2f(750, 340);
    glEnd();



    glColor3f(0.95f * sc, 0.97f * sc, 1.0f * sc);
    glBegin(GL_TRIANGLES);
    glVertex2f(100, 460);
    glVertex2f(63, 430);
    glVertex2f(138, 430);
    glVertex2f(550, 480);
    glVertex2f(500, 445);
    glVertex2f(600, 445);
    glEnd();
}



void winter_drawRiver(void) {
    int i;
    float shade = winter_isDay ? 1.0f : 0.6f;



    glBegin(GL_QUADS);
    glColor3f(0.65f * shade, 0.78f * shade, 0.85f * shade);
    glVertex2f(0, 280);
    glVertex2f(800, 280);
    glColor3f(0.75f * shade, 0.85f * shade, 0.90f * shade);
    glVertex2f(800, 340);
    glVertex2f(0, 340);
    glEnd();



    glColor3f(0.88f * shade, 0.93f * shade, 0.96f * shade);
    for (i = 0; i < 18; i++) {
        float x = (float)((int)(i * 50.0f + winter_frame * 0.1f) % 850) - 25.0f;
        float y = 295.0f + (i % 4) * 11.0f;
        glBegin(GL_LINES);
        glVertex2f(x, y);
        glVertex2f(x + 22, y);
        glEnd();
    }
}



void winter_drawBoat(void)
{
    int i;



  float bx[2] = { winter_boatX, winter_boat2X };
float by[2] = { 305.0f, 322.0f };
float bs[2] = { 1.0f, 0.85f };





    float shade = winter_isDay ? 1.0f : 0.6f;



    for(i = 0; i < 2; i++)
    {
        float x = bx[i];
        float y = by[i];
        float s = bs[i];



      // ================= HULL =================
glColor3f(1.0f * shade, 0.0f * shade, 1.0f * shade);//LOWER BODY



glBegin(GL_POLYGON);
    glVertex2f(x, y);
    glVertex2f(x + 120 * s, y);
    glVertex2f(x + 140 * s, y + 28 * s);
    glVertex2f(x-20, y + 28 * s);
glEnd();



        // ================= LOWER BODY =================
        glColor3f(0.85f * shade, 0.88f * shade, 0.92f * shade);



        winter_drawRectangle(
            x + 20 * s, y + 28 * s,
            x + 120 * s, y + 70 * s
        );



        // ================= TOP CABIN =================
        glColor3f(0.75f * shade, 0.78f * shade, 0.85f * shade);



        winter_drawRectangle(
            x + 45 * s, y + 70 * s,
            x + 100 * s, y + 105 * s
        );



        // ================= WINDOWS =================
        int w;



        glColor3f(0.60f * shade, 0.85f * shade, 1.0f * shade);



        for(w = 0; w < 4; w++)
        {
            winter_drawRectangle(
                x + 30 * s + w * 22 * s,
                y + 40 * s,
                x + 42 * s + w * 22 * s,
                y + 55 * s
            );
        }



        // ================= CABIN WINDOWS =================
        for(w = 0; w < 2; w++)
        {
            winter_drawRectangle(
                x + 55 * s + w * 22 * s,
                y + 80 * s,
                x + 68 * s + w * 22 * s,
                y + 92 * s
            );
        }



        // ================= SMOKE STACK =================
        glColor3f(0.35f * shade, 0.10f * shade, 0.10f * shade);



        winter_drawRectangle(
            x + 85 * s, y + 105 * s,
            x + 98 * s, y + 145 * s
        );



        // Top cap
        glColor3f(0.15f * shade, 0.15f * shade, 0.15f * shade);



        winter_drawRectangle(
            x + 82 * s, y + 145 * s,
            x + 101 * s, y + 152 * s
        );



        // ================= FRONT LIGHT =================
        glColor3f(1.0f, 0.0f, 0.70f);



        winter_drawCircle(
            x + 120 * s,
            y + 48 * s,
            4 * s
        );



        // ================= WATER TRAIL =================
        glColor3f(0.85f * shade, 0.92f * shade, 0.96f * shade);



        glBegin(GL_LINES);



            glVertex2f(x - 25 * s, y - 3 * s);
            glVertex2f(x + 35 * s, y - 3 * s);



            glVertex2f(x - 20 * s, y - 7 * s);
            glVertex2f(x + 25 * s, y - 7 * s);



        glEnd();
    }
}
void winter_drawGround(void) {
    float shade = winter_isDay ? 1.0f : 0.6f;



    glColor3f(0.90f * shade, 0.93f * shade, 0.96f * shade);
    winter_drawRectangle(0, 0, 800, 190);
    glColor3f(0.92f * shade, 0.95f * shade, 0.98f * shade);
    winter_drawRectangle(0, 338, 800, 350);
    winter_drawRectangle(0, 268, 800, 280);
}



void winter_drawRoad(void) {
    int i;
    float shade = winter_isDay ? 1.0f : 0.5f;



    glBegin(GL_QUADS);
    glColor3f(0.35f * shade, 0.38f * shade, 0.42f * shade);
    glVertex2f(0, 200);
    glVertex2f(800, 200);
    glColor3f(0.45f * shade, 0.48f * shade, 0.52f * shade);
    glVertex2f(800, 265);
    glVertex2f(0, 265);
    glEnd();



    glColor3f(0.82f, 0.82f, 0.18f);
    for (i = 0; i < 24; i++) {
        float x = i * 38.0f;
        winter_drawRectangle(x, 231, x + 20, 233);
    }
}



void winter_draw3DHouse(float x, float y, float w, float h,
                 float wr, float wg, float wb,
                 float rr, float rg, float rb,
                 int chimney, float chOffX) {
    float shade = winter_isDay ? 1.0f : 0.6f;
    float sc = winter_isDay ? 1.0f : 0.7f;
    float mid = x + w * 0.5f;
    float roofH = h * 0.45f;
    float sideX = w * 0.25f;
    float sideY = h * 0.15f;
    float overhang = w * 0.12f;
    float doorW = w * 0.12f;
    float doorH = h * 0.32f;
    float winW = w * 0.22f;
    float winH = h * 0.20f;
    float winY = y + h * 0.42f;
    float winL = x + w * 0.10f;
    float winR = x + w - w * 0.10f - winW;
    float ft = 1.5f;



    glColor3f(wr * shade, wg * shade, wb * shade);
    winter_drawRectangle(x, y, x + w, y + h);



    glColor3f(wr * 0.8f * shade, wg * 0.8f * shade, wb * 0.8f * shade);
    glBegin(GL_QUADS);
    glVertex2f(x + w, y);
    glVertex2f(x + w, y + h);
    glVertex2f(x + w + sideX, y + h - sideY);
    glVertex2f(x + w + sideX, y - sideY);
    glEnd();



    glColor3f(0.18f * shade, 0.14f * shade, 0.12f * shade);
    glBegin(GL_LINES);
    glVertex2f(x + w, y);
    glVertex2f(x + w + sideX, y - sideY);
    glVertex2f(x + w, y + h);
    glVertex2f(x + w + sideX, y + h - sideY);
    glEnd();



    glColor3f(rr * shade, rg * shade, rb * shade);
    glBegin(GL_TRIANGLES);
    glVertex2f(x - overhang, y + h);
    glVertex2f(mid, y + h + roofH);
    glVertex2f(x + w + overhang, y + h);
    glEnd();



    glColor3f(rr * 0.7f * shade, rg * 0.7f * shade, rb * 0.7f * shade);
    glBegin(GL_QUADS);
    glVertex2f(mid, y + h + roofH);
    glVertex2f(x + w + overhang, y + h);
    glVertex2f(x + w + sideX + overhang, y + h - sideY);
    glVertex2f(mid + sideX, y + h + roofH - sideY);
    glEnd();



    glColor3f(0.16f * shade, 0.10f * shade, 0.08f * shade);
    glBegin(GL_LINES);
    glVertex2f(x - overhang, y + h);
    glVertex2f(mid, y + h + roofH);
    glVertex2f(mid, y + h + roofH);
    glVertex2f(x + w + overhang, y + h);
    glVertex2f(mid, y + h + roofH);
    glVertex2f(mid + sideX, y + h + roofH - sideY);
    glEnd();



    glColor3f(0.95f * sc, 0.97f * sc, 1.0f * sc);
    glBegin(GL_TRIANGLES);
    glVertex2f(x - overhang, y + h + 5);
    glVertex2f(mid, y + h + roofH);
    glVertex2f(x + w + overhang, y + h + 5);
    glEnd();



    glBegin(GL_QUADS);
    glVertex2f(mid, y + h + roofH);
    glVertex2f(x + w + overhang, y + h + 5);
    glVertex2f(x + w + sideX + overhang, y + h - sideY + 5);
    glVertex2f(mid + sideX, y + h + roofH - sideY);
    glEnd();



    if (chimney) {
        float chimW = w * 0.15f;
        float chimH = roofH * 1.2f;
        float chimBase = y + h + roofH * 0.35f;



        glColor3f(0.40f * shade, 0.20f * shade, 0.13f * shade);
        winter_drawRectangle(x + chOffX, chimBase, x + chOffX + chimW, chimBase + chimH);
        glColor3f(0.30f * shade, 0.14f * shade, 0.09f * shade);
        winter_drawRectangle(x + chOffX - 2, chimBase + chimH - 2, x + chOffX + chimW + 2, chimBase + chimH + 2);
        glColor3f(0.95f * sc, 0.97f * sc, 1.0f * sc);
        winter_drawRectangle(x + chOffX - 2, chimBase + chimH - 8,
                      x + chOffX + chimW + 2, chimBase + chimH);
    }



    glColor3f(0.30f * shade, 0.18f * shade, 0.08f * shade);
    winter_drawRectangle(mid - doorW, y, mid + doorW, y + doorH);
    glColor3f(0.7f * shade, 0.6f * shade, 0.2f * shade);
    winter_drawCircle(mid + doorW - 3, y + doorH * 0.5f, 1.5f);
    glColor3f(0.18f * shade, 0.10f * shade, 0.05f * shade);
    glBegin(GL_LINES);
    glVertex2f(mid, y);
    glVertex2f(mid, y + doorH);
    glEnd();



    glColor3f(winter_isDay ? 0.80f : 0.95f, winter_isDay ? 0.86f : 0.82f, winter_isDay ? 0.65f : 0.28f);
    winter_drawRectangle(winL, winY, winL + winW, winY + winH);
    winter_drawRectangle(winR, winY, winR + winW, winY + winH);



    glColor3f(0.25f * shade, 0.18f * shade, 0.10f * shade);
    winter_drawRectangle(winL - ft, winY - ft, winL + winW + ft, winY);
    winter_drawRectangle(winL - ft, winY + winH, winL + winW + ft, winY + winH + ft);
    winter_drawRectangle(winL - ft, winY - ft, winL, winY + winH + ft);
    winter_drawRectangle(winL + winW, winY - ft, winL + winW + ft, winY + winH + ft);
    winter_drawRectangle(winL, winY + winH * 0.5f - ft * 0.5f, winL + winW, winY + winH * 0.5f + ft * 0.5f);
    winter_drawRectangle(winL + winW * 0.5f - ft * 0.5f, winY, winL + winW * 0.5f + ft * 0.5f, winY + winH);



    winter_drawRectangle(winR - ft, winY - ft, winR + winW + ft, winY);
    winter_drawRectangle(winR - ft, winY + winH, winR + winW + ft, winY + winH + ft);
    winter_drawRectangle(winR - ft, winY - ft, winR, winY + winH + ft);
    winter_drawRectangle(winR + winW, winY - ft, winR + winW + ft, winY + winH + ft);
    winter_drawRectangle(winR, winY + winH * 0.5f - ft * 0.5f, winR + winW, winY + winH * 0.5f + ft * 0.5f);
    winter_drawRectangle(winR + winW * 0.5f - ft * 0.5f, winY, winR + winW * 0.5f + ft * 0.5f, winY + winH);



    glColor3f(0.75f * shade, 0.80f * shade, 0.88f * shade);
    glBegin(GL_QUADS);
    glVertex2f(x + w + sideX * 0.34f, y + h * 0.42f - sideY * 0.34f);
    glVertex2f(x + w + sideX * 0.74f, y + h * 0.42f - sideY * 0.52f);
    glVertex2f(x + w + sideX * 0.74f, y + h * 0.60f - sideY * 0.52f);
    glVertex2f(x + w + sideX * 0.34f, y + h * 0.60f - sideY * 0.34f);
    glEnd();



    if (!winter_isDay && winter_lampOn) {
        glColor3f(1.0f, 0.76f, 0.18f);
        winter_drawRectangle(winL + winW * 0.18f, winY + winH * 0.18f, winL + winW * 0.82f, winY + winH * 0.82f);
        winter_drawRectangle(winR + winW * 0.18f, winY + winH * 0.18f, winR + winW * 0.82f, winY + winH * 0.82f);



        glColor3f(0.25f * shade, 0.18f * shade, 0.10f * shade);
        winter_drawRectangle(winL, winY + winH * 0.5f - ft * 0.5f, winL + winW, winY + winH * 0.5f + ft * 0.5f);
        winter_drawRectangle(winL + winW * 0.5f - ft * 0.5f, winY, winL + winW * 0.5f + ft * 0.5f, winY + winH);
        winter_drawRectangle(winR, winY + winH * 0.5f - ft * 0.5f, winR + winW, winY + winH * 0.5f + ft * 0.5f);
        winter_drawRectangle(winR + winW * 0.5f - ft * 0.5f, winY, winR + winW * 0.5f + ft * 0.5f, winY + winH);
    }



    glColor3f(0.92f * sc, 0.95f * sc, 1.0f * sc);
    winter_drawRectangle(x - 5, y - 2, x + w + sideX + 5, y + 4);
}



void winter_drawIgloo(void) {
    int i;
    float shade = winter_isDay ? 1.0f : 0.6f;
    float cx = 690.0f;
    float by = 118.0f;
    float r = 58.0f;



    glColor3f(0.90f * shade, 0.93f * shade, 0.96f * shade);
    glBegin(GL_TRIANGLE_FAN);//create the dome
    glVertex2f(cx, by);
    for (i = 0; i <= 100; i++) {
        float a = PI * i / 100.0f;
        glVertex2f(cx + r * cos(a), by + r * sin(a));
    }
    glEnd();



    glColor3f(0.62f * shade, 0.68f * shade, 0.76f * shade);
    glBegin(GL_LINES);
    glVertex2f(cx - 50, by + 18);
    glVertex2f(cx + 50, by + 18);
    glVertex2f(cx - 42, by + 36);
    glVertex2f(cx + 42, by + 36);
    glVertex2f(cx - 22, by);
    glVertex2f(cx - 22, by + 50);
    glVertex2f(cx + 18, by + 18);
    glVertex2f(cx + 18, by + 55);
    glVertex2f(cx - 48, by + 18);
    glVertex2f(cx - 34, by + 36);
    glVertex2f(cx + 44, by + 18);
    glVertex2f(cx + 32, by + 36);
    glEnd();



    glColor3f(0.20f, 0.25f, 0.35f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, by);
    for (i = 0; i <= 100; i++) {
        float a = PI * i / 100.0f;
        glVertex2f(cx + 19 * cos(a), by + 24 * sin(a));
    }
    glEnd();



    glColor3f(0.95f * shade, 0.97f * shade, 1.0f * shade);
    winter_drawRectangle(cx - r - 5, by - 3, cx + r + 5, by + 2);
}



void winter_drawPond(void) {
    float shade = winter_isDay ? 1.0f : 0.5f;
    int i;



    glColor3f(0.20f * shade, 0.48f * shade, 0.78f * shade);//Pond
    glBegin(GL_POLYGON);
    glVertex2f(180, 58);
    glVertex2f(250, 88);
    glVertex2f(490, 92);
    glVertex2f(590, 72);
    glVertex2f(620, 48);
    glVertex2f(540, 30);
    glVertex2f(275, 28);
    glEnd();



    glColor3f(0.62f * shade, 0.80f * shade, 0.92f * shade);//Pond middl
    for (i = 0; i < 8; i++) {
        float x = 230.0f + i * 42.0f;
        float y = 48.0f + (i % 3) * 11.0f;
        glBegin(GL_LINES);
        glVertex2f(x, y);
        glVertex2f(x + 28, y);
        glEnd();
    }



    glColor3f(0.92f * shade, 0.95f * shade, 1.0f * shade);
    winter_drawCircle(635, 48, 20);
    winter_drawCircle(660, 54, 16);
    winter_drawCircle(705, 52, 18);
}



void winter_drawSnowman(void) {
    float shade = winter_isDay ? 1.0f : 0.8f;
    float sx = 620.0f;
    float sy = 104.0f;



    glColor3f(0.95f * shade, 0.97f * shade, 1.0f * shade);//snowman color
    winter_drawCircle(sx, sy + 16, 20);
    winter_drawCircle(sx, sy + 41, 14);
    winter_drawCircle(sx, sy + 61, 10);



    glColor3f(0.15f, 0.15f, 0.18f);// hat color of snowman
    winter_drawRectangle(sx - 10, sy + 64, sx + 10, sy + 79);
    winter_drawRectangle(sx - 14, sy + 64, sx + 14, sy + 67);



    glColor3f(0.1f, 0.1f, 0.1f);
    winter_drawCircle(sx - 4, sy + 63, 1.5f);
    winter_drawCircle(sx + 4, sy + 63, 1.5f);



    glColor3f(1.0f, 0.5f, 0.1f);
    glBegin(GL_TRIANGLES);
    glVertex2f(sx, sy + 60);
    glVertex2f(sx + 13, sy + 58);
    glVertex2f(sx, sy + 56);
    glEnd();



    glColor3f(0.36f, 0.20f, 0.08f);
    glBegin(GL_LINES);
    glVertex2f(sx - 13, sy + 42);
    glVertex2f(sx - 35, sy + 53);
    glVertex2f(sx - 25, sy + 48);
    glVertex2f(sx - 31, sy + 59);
    glVertex2f(sx + 13, sy + 42);
    glVertex2f(sx + 32, sy + 52);
    glVertex2f(sx + 25, sy + 48);
    glVertex2f(sx + 31, sy + 59);
    glEnd();



    glColor3f(0.1f, 0.1f, 0.1f);
    winter_drawCircle(sx, sy + 39, 1.5f);
    winter_drawCircle(sx, sy + 32, 1.5f);
    winter_drawCircle(sx, sy + 24, 1.5f);
}



void winter_drawFence(void) {
    int i;
    float shade = winter_isDay ? 1.0f : 0.5f;
    float sc = winter_isDay ? 1.0f : 0.7f;



    // Leafless winter tree
    glColor3f(0.42f * shade, 0.26f * shade, 0.10f * shade);
    winter_drawRectangle(48, 186, 58, 318);
    glLineWidth(3);
    glBegin(GL_LINES);
    glVertex2f(53, 300);
    glVertex2f(24, 332);
    glVertex2f(53, 288);
    glVertex2f(85, 318);
    glVertex2f(53, 268);
    glVertex2f(22, 286);
    glVertex2f(53, 254);
    glVertex2f(86, 276);
    glVertex2f(28, 327);
    glVertex2f(15, 342);
    glVertex2f(78, 312);
    glVertex2f(96, 330);
    glVertex2f(30, 283);
    glVertex2f(14, 298);
    glVertex2f(78, 272);
    glVertex2f(100, 286);
    glEnd();
    glLineWidth(1);
    glColor3f(0.94f * sc, 0.96f * sc, 1.0f * sc);
    winter_drawRectangle(44, 186, 62, 191);
    winter_drawCircle(53, 320, 7);



// Pine tree (correct stacked structure)



// trunk
glColor3f(0.35f * shade, 0.22f * shade, 0.10f * shade);
winter_drawRectangle(444, 186, 456, 260);



// ================= BOTTOM (largest) =================
glColor3f(0.05f * shade, 0.38f * shade, 0.12f * shade);
glBegin(GL_TRIANGLES);
glVertex2f(450, 260);   // top of layer
glVertex2f(400, 200);   // left base
glVertex2f(500, 200);   // right base
glEnd();



// ================= MIDDLE =================
glColor3f(0.06f * shade, 0.45f * shade, 0.14f * shade);
glBegin(GL_TRIANGLES);
glVertex2f(450, 300);
glVertex2f(410, 240);
glVertex2f(490, 240);
glEnd();



// ================= TOP (smallest, should be highest) =================
glColor3f(0.08f * shade, 0.55f * shade, 0.16f * shade);
glBegin(GL_TRIANGLES);
glVertex2f(450, 320);   // highest point
glVertex2f(425, 280);
glVertex2f(475, 280);
glEnd();



// snow caps
glColor3f(0.94f * sc, 0.96f * sc, 1.0f * sc);
winter_drawCircle(450, 338, 5);
winter_drawCircle(430, 300, 4);
winter_drawCircle(470, 300, 4);
    // Bench
    glColor3f(0.34f * shade, 0.22f * shade, 0.12f * shade);//bench color
    winter_drawRectangle(505, 147, 590, 153);
    winter_drawRectangle(508, 128, 587, 134);
    winter_drawRectangle(508, 138, 587, 144);
    glColor3f(0.18f * shade, 0.18f * shade, 0.18f * shade);
    winter_drawRectangle(518, 112, 523, 147);
    winter_drawRectangle(572, 112, 577, 147);



    glColor3f(0.90f * sc, 0.94f * sc, 1.0f * sc);
    winter_drawRectangle(500, 153, 593, 157);



    // Gift boxes
    glColor3f(0.85f, 0.05f, 0.08f);
    winter_drawRectangle(742, 90, 780, 125);
    glColor3f(0.95f, 0.80f, 0.08f);
    winter_drawRectangle(758, 90, 764, 125);
    winter_drawRectangle(742, 105, 780, 111);
    glBegin(GL_TRIANGLES);
    glVertex2f(761, 125);
    glVertex2f(748, 140);
    glVertex2f(754, 125);
    glVertex2f(761, 125);
    glVertex2f(774, 140);
    glVertex2f(768, 125);
    glEnd();



    glColor3f(0.95f, 0.78f, 0.05f);
    winter_drawRectangle(705, 82, 735, 112);
    glColor3f(0.78f, 0.04f, 0.10f);
    winter_drawRectangle(717, 82, 723, 112);
    winter_drawRectangle(705, 94, 735, 100);
}



void winter_drawLampPost(void) {
    int i;
    float lampX[4] = { 115.0f, 285.0f, 505.0f, 675.0f };
    float shade = winter_isDay ? 1.0f : 0.6f;



    for (i = 0; i < 4; i++) {
        float x = lampX[i];



        if (winter_lampOn && !winter_isDay) {
            glBegin(GL_TRIANGLES);
            glColor3f(0.62f, 0.52f, 0.16f);
            glVertex2f(x + 19, 263);
            glColor3f(0.12f, 0.11f, 0.04f);
            glVertex2f(x - 12, 193);
            glColor3f(0.12f, 0.11f, 0.04f);
            glVertex2f(x + 50, 193);
            glEnd();



            glBegin(GL_TRIANGLES);
            glColor3f(0.90f, 0.72f, 0.18f);
            glVertex2f(x + 19, 263);
            glColor3f(0.24f, 0.20f, 0.08f);
            glVertex2f(x + 3, 198);
            glColor3f(0.24f, 0.20f, 0.08f);
            glVertex2f(x + 35, 198);
            glEnd();
        }



        glColor3f(0.35f * shade, 0.35f * shade, 0.38f * shade);
        winter_drawRectangle(x, 195, x + 5, 268);
        winter_drawRectangle(x - 7, 191, x + 12, 195);



        glBegin(GL_QUADS);
        glVertex2f(x + 2, 265);
        glVertex2f(x + 18, 262);
        glVertex2f(x + 18, 264);
        glVertex2f(x + 2, 267);
        glEnd();



        glColor3f(0.40f * shade, 0.40f * shade, 0.42f * shade);
        winter_drawRectangle(x + 12, 257, x + 26, 265);



        if (winter_lampOn) glColor3f(1.0f, 0.88f, 0.30f);
        else glColor3f(0.36f, 0.36f, 0.26f);
        winter_drawRectangle(x + 14, 259, x + 24, 263);



        glColor3f(0.20f * shade, 0.20f * shade, 0.22f * shade);
        winter_drawRectangle(x + 10, 255, x + 28, 258);
    }
}



void winter_drawCar(float cx, float cy, float scale, float r, float g, float b) {
    float shade = winter_isDay ? 1.0f : 0.7f;
    float x = cx;
    float y = cy;



    glColor3f(g * shade, r * shade, b * shade);//cars color change
    winter_drawRectangle(x, y, x + 65 * scale, y + 13 * scale);



    glBegin(GL_QUADS);
    glVertex2f(x + 14 * scale, y + 13 * scale);
    glVertex2f(x + 48 * scale, y + 13 * scale);
    glVertex2f(x + 44 * scale, y + 24 * scale);
    glVertex2f(x + 18 * scale, y + 24 * scale);
    glEnd();



    glColor3f(0.60f * shade, 0.78f * shade, 0.88f * shade);// car window
    winter_drawRectangle(x + 16 * scale, y + 14 * scale, x + 22 * scale, y + 23 * scale);
    winter_drawRectangle(x + 24 * scale, y + 14 * scale, x + 38 * scale, y + 23 * scale);



    glColor3f(0.15f, 0.15f, 0.15f);// car wheels
    winter_drawCircle(x + 14 * scale, y - 1 * scale, 6 * scale);
    winter_drawCircle(x + 52 * scale, y - 1 * scale, 6 * scale);



    glColor3f(0.95f, 0.95f, 0.60f);//car headlight
    winter_drawRectangle(x + 62 * scale, y + 2 * scale, x + 65 * scale, y + 7 * scale);



    if (!winter_isDay && winter_lampOn) {
        glColor3f(1.0f, 0.0f, 0.0f);
        glBegin(GL_TRIANGLES);
        glVertex2f(x + 65 * scale, y + 3 * scale);
        glVertex2f(x + 65 * scale, y + 8 * scale);
        glVertex2f(x + 95 * scale, y + 5 * scale);
        glEnd();
    }
}



void winter_drawBus(float bx) {
    int i;
    float shade = winter_isDay ? 1.0f : 0.7f;
    float x = bx;
    float y = 230.0f;



    glColor3f(1.0f * shade, 0.0f * shade, 0.0f * shade);// whole bus color
    winter_drawRectangle(x, y, x + 120, y + 40);
    winter_drawRectangle(x + 10, y + 40, x + 110, y + 65);



    glColor3f(0.50f * shade, 0.70f * shade, 0.90f * shade);//window color of bus
    for (i = 0; i < 4; i++) {
        winter_drawRectangle(x + 15 + i * 25, y + 42, x + 35 + i * 25, y + 62);
    }



    glColor3f(0.15f, 0.15f, 0.15f);// bus wheels
    winter_drawCircle(x + 20, y - 2, 8);
    winter_drawCircle(x + 100, y - 2, 8);



    glColor3f(0.95f, 0.95f, 0.60f);// bus headlight
    winter_drawRectangle(x + 117, y + 10, x + 120, y + 25);



    if (!winter_isDay && winter_lampOn) {
        glColor3f(0.38f, 0.34f, 0.15f);
        glBegin(GL_TRIANGLES);
        glVertex2f(x + 120, y + 10);
        glVertex2f(x + 120, y + 25);
        glVertex2f(x + 180, y + 17);
        glEnd();
    }
}



void winter_drawSnowfall(void) {
    int i;



    if (!winter_snowOn) return;



    glColor3f(1.0f, 1.0f, 1.0f);
    for (i = 0; i < MAX_SNOW; i++) {
        glPointSize(winter_snowflakes[i][3]);
        glBegin(GL_POINTS);
        glVertex2f(winter_snowflakes[i][0], winter_snowflakes[i][1]);
        glEnd();
    }
    glPointSize(1.0f);
}



void winter_drawSmoke(void) {
    int i;



    if (!winter_fireplaceOn) return;



    for (i = 0; i < MAX_SMOKE; i++) {
        float shade = 0.40f + winter_smoke[i][2] * 0.04f;
        glColor3f(shade, shade, shade + 0.05f);
        winter_drawCircle(winter_smoke[i][0], winter_smoke[i][1], 4.0f + winter_smoke[i][2]);
    }
}



void winter_drawFog(void)
{
    if (!winter_fogOn) return;



    // Enable transparency
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);



    // Upper fog layer (lighter opacity)
    glColor4f(0.52f, 0.56f, 0.62f, 0.18f);
    winter_drawRectangle(0, 0, 800, 600);



    // Lower dense fog layer
    glColor4f(0.62f, 0.66f, 0.72f, 0.25f);
    winter_drawRectangle(0, 0, 800, 300);



    glDisable(GL_BLEND);
}



void winter_display(void) {
    glClear(GL_COLOR_BUFFER_BIT);



    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 800.0, 0.0, 600.0);



    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();



    winter_drawSky();
    winter_drawSunOrMoon();
    winter_drawStars();
    winter_drawAurora();
    winter_drawClouds();
    winter_drawMountains();
    winter_drawGround();
    winter_drawRiver();
    winter_drawBoat();
    winter_drawRoad();
    winter_draw3DHouse(40, 130, 80, 55, 1.0f, 0.3f, 1.0f, 0.35f, 0.15f, 0.10f, 1, 50.0f);
    winter_draw3DHouse(175, 142, 58, 40, 1.0f, 1.0f, 0.0f, 0.15f, 0.18f, 0.42f, 1, 20.0f);
    winter_draw3DHouse(300, 136, 62, 44, 0.0f, 1.0f, 1.0f, 0.50f, 0.10f, 0.05f, 1, 25.0f);
    winter_drawIgloo();
    winter_drawPond();
    winter_drawSnowman();
     winter_drawBus(winter_busX);
    winter_drawCar(winter_car1X, 250.0f, 1.0f, 1.0f, 1.0f, 1.0f);
    winter_drawCar(winter_car2X, 210.0f, 0.8f, 0.0f, 0.55f, 0.15f);
    winter_drawFence();
    winter_drawLampPost();



    winter_drawSmoke();
    winter_drawSnowfall();
    winter_drawFog();



    glutSwapBuffers();
}



void winter_update(int value) {
    int i;
    winter_frame++;



    if (winter_snowOn) {
        for (i = 0; i < MAX_SNOW; i++) {
            winter_snowflakes[i][1] -= winter_snowflakes[i][2];
            if (winter_windOn) winter_snowflakes[i][0] += 1.5f;
            winter_snowflakes[i][0] += sin(winter_frame * 0.05f + i) * 0.25f;



            if (winter_snowflakes[i][1] < -10) {
                winter_snowflakes[i][1] = 610.0f;
                winter_snowflakes[i][0] = (float)((i * 47 + winter_frame * 3) % 800);
            }
            if (winter_snowflakes[i][0] > 810) winter_snowflakes[i][0] = -10;
            if (winter_snowflakes[i][0] < -10) winter_snowflakes[i][0] = 810;
        }
    }



    if (winter_carMoving) {
        winter_car1X += 4.6f;//car1 speed
        if (winter_car1X > 830) winter_car1X = -100;
        winter_car2X += 8.2f;//car2 speed
        if (winter_car2X > 830) winter_car2X = -100;
        winter_busX += 6.0f;//bus speed
        if (winter_busX > 950) winter_busX = -300;
    }



  winter_boatX -= 2.65f;//boat1 speed
if (winter_boatX < -90)

    winter_boatX = 850;
    winter_boat2X -= 2.99f;//boat2 speed
    if (winter_boat2X < -90) winter_boat2X = 850;





    winter_cloudShift += 1.13f; //cloud speed
    if (winter_cloudShift > 1050) winter_cloudShift = 0.0f;



    winter_auroraPhase += 0.018f;



    if (winter_fireplaceOn) {
        for (i = 0; i < MAX_SMOKE; i++) {
            winter_smoke[i][1] += 0.5f;
            winter_smoke[i][0] += sin(winter_frame * 0.05f + i) * 0.2f;
            winter_smoke[i][2] += 0.05f;



            if (winter_smoke[i][2] > 8.0f || winter_smoke[i][1] > winter_smoke[i][4] + 150.0f) {
                winter_smoke[i][0] = winter_smoke[i][3];
                winter_smoke[i][1] = winter_smoke[i][4];
                winter_smoke[i][2] = 0.0f;
            }
        }
    }



    glutPostRedisplay();
    // Timer scheduling is handled by the merged update callback
}



void winter_handleKeypress(unsigned char key, int x, int y) {
    switch (key) {
        case 'd':
        case 'D':
            winter_isDay = !winter_isDay;
            break;
        case 's':
        case 'S':
            winter_snowOn = !winter_snowOn;
            break;
        case 'c':
        case 'C':
            winter_carMoving = !winter_carMoving;
            break;
        case 'w':
        case 'W':
            winter_windOn = !winter_windOn;
            break;
        case 'f':
        case 'F':
            winter_fogOn = !winter_fogOn;
            break;
        case 'a':
        case 'A':
            winter_auroraOn = !winter_auroraOn;
            break;
        case 'l':
        case 'L':
            winter_lampOn = !winter_lampOn;
            break;
        case 'p':
        case 'P':
            winter_fireplaceOn = !winter_fireplaceOn;
            break;
    }
    glutPostRedisplay();
}



void winter_reshape(GLsizei width, GLsizei height) {
    if (height == 0) height = 1;
    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 800.0, 0.0, 600.0);
    glMatrixMode(GL_MODELVIEW);
}




/* Original standalone main removed for merged project. */


static void drawMenu(void)
{
    glClearColor(0.10f, 0.15f, 0.22f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    setupProjection();

    glBegin(GL_QUADS);
    glColor3f(0.08f, 0.18f, 0.30f);
    glVertex2f(0, 600);
    glVertex2f(800, 600);
    glColor3f(0.42f, 0.55f, 0.42f);
    glVertex2f(800, 0);
    glVertex2f(0, 0);
    glEnd();

    glColor3f(1.0f, 0.95f, 0.72f);
    drawTextCentered(455.0f, "Interactive Three Seasons Environment", GLUT_BITMAP_TIMES_ROMAN_24);

    glColor3f(0.90f, 0.96f, 1.0f);
    drawTextCentered(360.0f, "Press 1: Summer Season", GLUT_BITMAP_HELVETICA_18);
    drawTextCentered(320.0f, "Press 2: Rainy Season", GLUT_BITMAP_HELVETICA_18);
    drawTextCentered(280.0f, "Press 3: Winter Season", GLUT_BITMAP_HELVETICA_18);

    glColor3f(0.86f, 0.90f, 0.95f);
    drawTextCentered(210.0f, "Esc returns to this front page", GLUT_BITMAP_HELVETICA_12);

    glutSwapBuffers();
}

static void initAllScenes(void)
{
    summer_init();
    rainy_init();
    winter_init();
    setupProjection();
}

static void selectScene(SceneType scene)
{
    currentScene = scene;
    glutPostRedisplay();
}

void display(void)
{
    switch (currentScene) {
        case SCENE_SUMMER:
            summer_display();
            break;
        case SCENE_RAINY:
            rainy_display();
            break;
        case SCENE_WINTER:
            winter_display();
            break;
        case SCENE_MENU:
        default:
            drawMenu();
            break;
    }
}

void update(int value)
{
    switch (currentScene) {
        case SCENE_SUMMER:
            summer_update(value);
            break;
        case SCENE_RAINY:
            rainy_update(value);
            break;
        case SCENE_WINTER:
            winter_update(value);
            break;
        case SCENE_MENU:
        default:
            glutPostRedisplay();
            break;
    }
    glutTimerFunc(30, update, 0);
}

void handleKeypress(unsigned char key, int x, int y)
{
    if (key == 27) {
        selectScene(SCENE_MENU);
        return;
    }

    if (key == '1') {
        selectScene(SCENE_SUMMER);
        return;
    }
    if (key == '2') {
        selectScene(SCENE_RAINY);
        return;
    }
    if (key == '3') {
        selectScene(SCENE_WINTER);
        return;
    }

    switch (currentScene) {
        case SCENE_SUMMER:
            summer_handleKeypress(key, x, y);
            break;
        case SCENE_RAINY:
            rainy_handleKeypress(key, x, y);
            break;
        case SCENE_WINTER:
            winter_handleKeypress(key, x, y);
            break;
        case SCENE_MENU:
        default:
            break;
    }
}

void reshape(GLsizei width, GLsizei height)
{
    if (height == 0) height = 1;
    glViewport(0, 0, width, height);
    setupProjection();
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(960, 540);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Interactive Three Seasons Environment");
    initAllScenes();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(handleKeypress);
    glutTimerFunc(30, update, 0);
    glutMainLoop();
    return 0;
}
