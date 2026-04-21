#include <GL/glut.h>
#include <GL/glu.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

// --- Camera Variables ---
float yaw = 0.0f;   
float pitch = 0.0f; 
float lx = 0.0f, ly = 0.0f, lz = -1.0f;
float x = 0.0f, y = 2.0f, z = 40.0f; 

void updateCamera() {
    if (pitch > 1.5f) pitch = 1.5f;
    if (pitch < -1.5f) pitch = -1.5f;
    lx = sin(yaw) * cos(pitch);
    ly = sin(pitch);
    lz = -cos(yaw) * cos(pitch);
}

// --- Lighting Setup ---
void initLighting() {
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_COLOR_MATERIAL);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);

    GLfloat light_pos[] = { -20.0f, 30.0f, 20.0f, 1.0f };
    GLfloat light_ambient[] = { 0.5f, 0.5f, 0.5f, 1.0f };
    GLfloat light_diffuse[] = { 0.8f, 0.8f, 0.8f, 1.0f };

    glLightfv(GL_LIGHT0, GL_POSITION, light_pos);
    glLightfv(GL_LIGHT0, GL_AMBIENT, light_ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, light_diffuse);
    
    glClearColor(0.5f, 0.8f, 1.0f, 1.0f); // Sky blue
}

// --- Custom Geometry: Trees ---
void drawTree(float tx, float tz) {
    glPushMatrix();
    glTranslatef(tx, 0.0f, tz);

    // 1. Trunk (Brown Cylinder)
    glColor3f(0.4f, 0.2f, 0.1f); 
    GLUquadric* quad = gluNewQuadric();
    glPushMatrix();
        glRotatef(-90.0f, 1.0f, 0.0f, 0.0f); // Stand upright
        gluCylinder(quad, 0.6f, 0.4f, 5.0f, 12, 12); 
    glPopMatrix();

    // 2. Leaves (Green Sphere)
    glColor3f(0.1f, 0.5f, 0.1f); 
    glPushMatrix();
        glTranslatef(0.0f, 6.0f, 0.0f); // Move up to top of trunk
        glutSolidSphere(3.0f, 16, 16);
    glPopMatrix();
    
    gluDeleteQuadric(quad);
    glPopMatrix();
}

// --- Custom Geometry: 3D Text ---
void drawText(const char* text, float tx, float ty, float tz) {
    glDisable(GL_LIGHTING); // Disable lighting temporarily so text is solid black
    glColor3f(0.1f, 0.1f, 0.1f); // Dark Grey/Black text
    
    glPushMatrix();
    glTranslatef(tx, ty, tz);
    glScalef(0.015f, 0.015f, 0.015f); // Stroke fonts are huge, scale them down
    glLineWidth(3.0f); // Make the text bold
    
    for (int i = 0; i < strlen(text); i++) {
        glutStrokeCharacter(GLUT_STROKE_ROMAN, text[i]);
    }
    glPopMatrix();
    
    glEnable(GL_LIGHTING); // Re-enable lighting for the rest of the scene
}

// --- Custom Geometry: Hollow Building ---
void drawHollowWing(float w, float h, float d) {
    float hw = w / 2.0f; 
    float hd = d / 2.0f; 

    glColor3f(0.9f, 0.9f, 0.9f); 

    glBegin(GL_QUADS);
    // FRONT WALL
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(-hw, 0.0f, hd); glVertex3f(-2.0f, 0.0f, hd); glVertex3f(-2.0f, h, hd); glVertex3f(-hw, h, hd);
    glVertex3f(2.0f, 0.0f, hd); glVertex3f(hw, 0.0f, hd); glVertex3f(hw, h, hd); glVertex3f(2.0f, h, hd);
    glVertex3f(-2.0f, 6.0f, hd); glVertex3f(2.0f, 6.0f, hd); glVertex3f(2.0f, h, hd); glVertex3f(-2.0f, h, hd);
    // BACK WALL
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(-hw, 0.0f, -hd); glVertex3f(hw, 0.0f, -hd); glVertex3f(hw, h, -hd); glVertex3f(-hw, h, -hd);
    // LEFT WALL
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glVertex3f(-hw, 0.0f, -hd); glVertex3f(-hw, 0.0f, hd); glVertex3f(-hw, h, hd); glVertex3f(-hw, h, -hd);
    // RIGHT WALL
    glNormal3f(1.0f, 0.0f, 0.0f);
    glVertex3f(hw, 0.0f, -hd); glVertex3f(hw, 0.0f, hd); glVertex3f(hw, h, hd); glVertex3f(hw, h, -hd);
    // ROOF
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(-hw, h, -hd); glVertex3f(-hw, h, hd); glVertex3f(hw, h, hd); glVertex3f(hw, h, -hd);
    glEnd();

    // INTERIOR FLOOR 
    glColor3f(0.6f, 0.6f, 0.6f); 
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(-hw, 0.1f, -hd); glVertex3f(-hw, 0.1f, hd); glVertex3f(hw, 0.1f, hd); glVertex3f(hw, 0.1f, -hd);
    glEnd();
}

void drawWindows(float w, float h, float d) {
    glColor3f(0.1f, 0.3f, 0.5f); 
    float hw = w / 2.0f;
    float hd = d / 2.0f + 0.01f; 

    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);
    for(float winY = 8.0f; winY < h - 2.0f; winY += 3.0f) {
        for(float winX = -hw + 1.5f; winX < hw - 1.5f; winX += 2.5f) {
            glVertex3f(winX, winY, hd);
            glVertex3f(winX + 1.5f, winY, hd);
            glVertex3f(winX + 1.5f, winY + 2.0f, hd);
            glVertex3f(winX, winY + 2.0f, hd);
        }
    }
    glEnd();
}

void drawBoundary(float halfW, float zFront, float zBack) {
    float h = 3.2f;
    float t = 0.35f;

    // Front boundary walls with a central opening for the main gate.
    glColor3f(0.86f, 0.86f, 0.86f);
    glBegin(GL_QUADS);
    // Left segment
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(-halfW, 0.0f, zFront + t); glVertex3f(-8.0f, 0.0f, zFront + t); glVertex3f(-8.0f, h, zFront + t); glVertex3f(-halfW, h, zFront + t);
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(-halfW, 0.0f, zFront - t); glVertex3f(-halfW, h, zFront - t); glVertex3f(-8.0f, h, zFront - t); glVertex3f(-8.0f, 0.0f, zFront - t);

    // Right segment
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(8.0f, 0.0f, zFront + t); glVertex3f(halfW, 0.0f, zFront + t); glVertex3f(halfW, h, zFront + t); glVertex3f(8.0f, h, zFront + t);
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(8.0f, 0.0f, zFront - t); glVertex3f(8.0f, h, zFront - t); glVertex3f(halfW, h, zFront - t); glVertex3f(halfW, 0.0f, zFront - t);

    // Front top caps
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(-halfW, h, zFront - t); glVertex3f(-halfW, h, zFront + t); glVertex3f(-8.0f, h, zFront + t); glVertex3f(-8.0f, h, zFront - t);
    glVertex3f(8.0f, h, zFront - t); glVertex3f(8.0f, h, zFront + t); glVertex3f(halfW, h, zFront + t); glVertex3f(halfW, h, zFront - t);

    // Left side wall (full depth).
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glVertex3f(-halfW - t, 0.0f, zBack);   glVertex3f(-halfW - t, 0.0f, zFront);
    glVertex3f(-halfW - t, h, zFront);     glVertex3f(-halfW - t, h, zBack);
    glNormal3f(1.0f, 0.0f, 0.0f);
    glVertex3f(-halfW + t, 0.0f, zBack);   glVertex3f(-halfW + t, h, zBack);
    glVertex3f(-halfW + t, h, zFront);     glVertex3f(-halfW + t, 0.0f, zFront);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(-halfW - t, h, zBack);      glVertex3f(-halfW - t, h, zFront);
    glVertex3f(-halfW + t, h, zFront);     glVertex3f(-halfW + t, h, zBack);

    // Right side wall (full depth).
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glVertex3f(halfW - t, 0.0f, zBack);    glVertex3f(halfW - t, 0.0f, zFront);
    glVertex3f(halfW - t, h, zFront);      glVertex3f(halfW - t, h, zBack);
    glNormal3f(1.0f, 0.0f, 0.0f);
    glVertex3f(halfW + t, 0.0f, zBack);    glVertex3f(halfW + t, h, zBack);
    glVertex3f(halfW + t, h, zFront);      glVertex3f(halfW + t, 0.0f, zFront);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(halfW - t, h, zBack);       glVertex3f(halfW - t, h, zFront);
    glVertex3f(halfW + t, h, zFront);      glVertex3f(halfW + t, h, zBack);

    // Back wall (no gate opening).
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(-halfW, 0.0f, zBack - t);   glVertex3f(-halfW, h, zBack - t);
    glVertex3f(halfW, h, zBack - t);       glVertex3f(halfW, 0.0f, zBack - t);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(-halfW, 0.0f, zBack + t);   glVertex3f(halfW, 0.0f, zBack + t);
    glVertex3f(halfW, h, zBack + t);       glVertex3f(-halfW, h, zBack + t);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(-halfW, h, zBack - t);      glVertex3f(-halfW, h, zBack + t);
    glVertex3f(halfW, h, zBack + t);       glVertex3f(halfW, h, zBack - t);
    glEnd();
}

void drawRoad(float roadW, float zStart, float zEnd) {
    // Main entrance road from the gate to the central campus entrance.
    glColor3f(0.36f, 0.39f, 0.42f);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(-roadW, 0.02f, zStart); glVertex3f(-roadW, 0.02f, zEnd);
    glVertex3f( roadW, 0.02f, zEnd);  glVertex3f( roadW, 0.02f, zStart);
    glEnd();

    // Side strips similar to concrete shoulders.
    glColor3f(0.76f, 0.76f, 0.76f);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(-roadW - 1.2f, 0.021f, zStart); glVertex3f(-roadW - 1.2f, 0.021f, zEnd);
    glVertex3f(-roadW, 0.021f, zEnd);          glVertex3f(-roadW, 0.021f, zStart);
    glVertex3f(roadW, 0.021f, zStart);         glVertex3f(roadW, 0.021f, zEnd);
    glVertex3f(roadW + 1.2f, 0.021f, zEnd);    glVertex3f(roadW + 1.2f, 0.021f, zStart);
    glEnd();

    // Center guideline.
    glColor3f(0.92f, 0.92f, 0.86f);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(-0.20f, 0.03f, zStart + 1.5f); glVertex3f(-0.20f, 0.03f, zEnd - 1.5f);
    glVertex3f( 0.20f, 0.03f, zEnd - 1.5f);   glVertex3f( 0.20f, 0.03f, zStart + 1.5f);
    glEnd();
}

void drawGateLeaf(float side) {
    // side: -1 for left leaf, +1 for right leaf
    float center = side * 4.0f;
    float zGate = 29.25f;
    float baseH = 3.1f;

    // Main blue frame bars.
    glColor3f(0.35f, 0.75f, 0.82f);
    glBegin(GL_QUADS);
    // Side outer frame
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(center - side * 4.0f, 0.0f, zGate); glVertex3f(center - side * 3.6f, 0.0f, zGate);
    glVertex3f(center - side * 3.6f, baseH + 1.4f, zGate); glVertex3f(center - side * 4.0f, baseH + 1.4f, zGate);

    // Inner frame near the middle seam
    glVertex3f(center - side * 0.4f, 0.0f, zGate); glVertex3f(center, 0.0f, zGate);
    glVertex3f(center, baseH + 1.2f, zGate);       glVertex3f(center - side * 0.4f, baseH + 1.2f, zGate);

    // Bottom and middle rails
    glVertex3f(center - side * 4.0f, 0.0f, zGate);     glVertex3f(center, 0.0f, zGate);
    glVertex3f(center, 0.35f, zGate);                  glVertex3f(center - side * 4.0f, 0.35f, zGate);
    glVertex3f(center - side * 4.0f, 1.65f, zGate);    glVertex3f(center, 1.65f, zGate);
    glVertex3f(center, 1.95f, zGate);                  glVertex3f(center - side * 4.0f, 1.95f, zGate);
    glEnd();

    // Curved top rail of each leaf to mimic the photo gate profile.
    glDisable(GL_LIGHTING);
    glColor3f(0.35f, 0.75f, 0.82f);
    glLineWidth(4.0f);
    glBegin(GL_LINE_STRIP);
    for (int i = 0; i <= 24; i++) {
        float t = i / 24.0f;
        float xx = center - side * (4.0f - 4.0f * t);
        float local = (t - 0.5f) * 2.0f;
        float yy = 3.15f + 0.7f * (1.0f - local * local);
        glVertex3f(xx, yy, zGate + 0.02f);
    }
    glEnd();

    // Vertical rods.
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    for (int i = 0; i <= 9; i++) {
        float t = i / 9.0f;
        float xx = center - side * (3.65f - 3.25f * t);
        float local = (t - 0.5f) * 2.0f;
        float topY = 3.1f + 0.55f * (1.0f - local * local);
        glVertex3f(xx, 0.35f, zGate + 0.01f);
        glVertex3f(xx, topY, zGate + 0.01f);
    }
    glEnd();

    // Gold ornamental strip near the center seam.
    glColor3f(0.86f, 0.72f, 0.36f);
    glLineWidth(3.0f);
    glBegin(GL_LINE_STRIP);
    for (int i = 0; i <= 30; i++) {
        float t = i / 30.0f;
        float xx = center - side * (0.95f + 0.9f * t);
        float yy = 0.55f + 1.45f * t + 0.16f * sinf(t * 12.0f);
        glVertex3f(xx, yy, zGate + 0.03f);
    }
    glEnd();
    glEnable(GL_LIGHTING);
}

void drawMainGate() {
    float zGate = 29.25f;

    // Replace gate with one large main door at the boundary opening.
    // Outer portal frame
    glColor3f(0.82f, 0.82f, 0.82f);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);
    // Left pillar
    glVertex3f(-8.0f, 0.0f, zGate + 0.25f); glVertex3f(-6.3f, 0.0f, zGate + 0.25f); glVertex3f(-6.3f, 9.5f, zGate + 0.25f); glVertex3f(-8.0f, 9.5f, zGate + 0.25f);
    // Right pillar
    glVertex3f(6.3f, 0.0f, zGate + 0.25f);  glVertex3f(8.0f, 0.0f, zGate + 0.25f);  glVertex3f(8.0f, 9.5f, zGate + 0.25f);  glVertex3f(6.3f, 9.5f, zGate + 0.25f);
    // Top beam
    glVertex3f(-8.0f, 8.2f, zGate + 0.25f); glVertex3f(8.0f, 8.2f, zGate + 0.25f); glVertex3f(8.0f, 10.0f, zGate + 0.25f); glVertex3f(-8.0f, 10.0f, zGate + 0.25f);
    glEnd();

    // Big double door panels (white)
    glColor3f(0.95f, 0.95f, 0.95f);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(-6.1f, 0.0f, zGate + 0.08f); glVertex3f(-0.2f, 0.0f, zGate + 0.08f); glVertex3f(-0.2f, 8.0f, zGate + 0.08f); glVertex3f(-6.1f, 8.0f, zGate + 0.08f);
    glVertex3f(0.2f, 0.0f, zGate + 0.08f);  glVertex3f(6.1f, 0.0f, zGate + 0.08f);  glVertex3f(6.1f, 8.0f, zGate + 0.08f);  glVertex3f(0.2f, 8.0f, zGate + 0.08f);
    glEnd();

    // Door frame trim
    glColor3f(0.66f, 0.55f, 0.34f);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(-6.2f, 8.0f, zGate + 0.12f); glVertex3f(6.2f, 8.0f, zGate + 0.12f); glVertex3f(6.2f, 8.35f, zGate + 0.12f); glVertex3f(-6.2f, 8.35f, zGate + 0.12f);
    glVertex3f(-0.16f, 0.0f, zGate + 0.12f); glVertex3f(0.16f, 0.0f, zGate + 0.12f); glVertex3f(0.16f, 8.0f, zGate + 0.12f); glVertex3f(-0.16f, 8.0f, zGate + 0.12f);
    glEnd();

    // Door handles
    glColor3f(0.86f, 0.72f, 0.36f);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(-0.65f, 3.9f, zGate + 0.13f); glVertex3f(-0.45f, 3.9f, zGate + 0.13f); glVertex3f(-0.45f, 4.8f, zGate + 0.13f); glVertex3f(-0.65f, 4.8f, zGate + 0.13f);
    glVertex3f(0.45f, 3.9f, zGate + 0.13f);  glVertex3f(0.65f, 3.9f, zGate + 0.13f);  glVertex3f(0.65f, 4.8f, zGate + 0.13f);  glVertex3f(0.45f, 4.8f, zGate + 0.13f);
    glEnd();
}

void drawPathSegment(float x1, float z1, float x2, float z2, float width) {
    float dx = x2 - x1;
    float dz = z2 - z1;
    float len = sqrtf(dx * dx + dz * dz);
    if (len < 0.001f) return;

    float nx = -dz / len;
    float nz = dx / len;
    float w = width * 0.5f;

    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(x1 + nx * w, 0.032f, z1 + nz * w);
    glVertex3f(x1 - nx * w, 0.032f, z1 - nz * w);
    glVertex3f(x2 - nx * w, 0.032f, z2 - nz * w);
    glVertex3f(x2 + nx * w, 0.032f, z2 + nz * w);
    glEnd();
}

void drawGroundMotif(float cx, float cz, float r) {
    GLUquadric* q = gluNewQuadric();
    if (!q) return;

    glPushMatrix();
    glTranslatef(cx, 0.036f, cz);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);

    glColor3f(0.21f, 0.78f, 0.74f);
    gluDisk(q, 0.0f, r, 40, 2);
    glColor3f(0.92f, 0.90f, 0.52f);
    gluDisk(q, 0.0f, r * 0.72f, 40, 2);
    glColor3f(0.95f, 0.52f, 0.34f);
    gluDisk(q, 0.0f, r * 0.34f, 40, 2);

    glPopMatrix();
    gluDeleteQuadric(q);
}

void drawGoalPost(float x0, float z0, float scale) {
    float w = 3.0f * scale;
    float h = 1.9f * scale;
    float d = 1.5f * scale;

    glDisable(GL_LIGHTING);
    glColor3f(0.95f, 0.95f, 0.95f);
    glLineWidth(2.0f);

    glBegin(GL_LINE_LOOP);
    glVertex3f(x0 - w, 0.08f, z0);
    glVertex3f(x0 + w, 0.08f, z0);
    glVertex3f(x0 + w, h, z0);
    glVertex3f(x0 - w, h, z0);
    glEnd();

    glBegin(GL_LINES);
    glVertex3f(x0 - w, 0.08f, z0); glVertex3f(x0 - w, 0.08f, z0 - d);
    glVertex3f(x0 + w, 0.08f, z0); glVertex3f(x0 + w, 0.08f, z0 - d);
    glVertex3f(x0 - w, h, z0);     glVertex3f(x0 - w, 0.08f, z0 - d);
    glVertex3f(x0 + w, h, z0);     glVertex3f(x0 + w, 0.08f, z0 - d);
    glEnd();

    glEnable(GL_LIGHTING);
}

void drawFieldHedgeRing(float minX, float maxX, float minZ, float maxZ) {
    glColor3f(0.18f, 0.50f, 0.20f);

    for (float xx = minX; xx <= maxX; xx += 4.5f) {
        glPushMatrix();
        glTranslatef(xx, 0.35f, minZ);
        glutSolidSphere(0.55f, 10, 10);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(xx, 0.35f, maxZ);
        glutSolidSphere(0.55f, 10, 10);
        glPopMatrix();
    }

    for (float zz = minZ + 4.5f; zz <= maxZ - 4.5f; zz += 4.5f) {
        glPushMatrix();
        glTranslatef(minX, 0.35f, zz);
        glutSolidSphere(0.55f, 10, 10);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(maxX, 0.35f, zz);
        glutSolidSphere(0.55f, 10, 10);
        glPopMatrix();
    }
}

void drawLowFrontBlock(float cx, float zFront, float w, float h, float d) {
    float hw = w * 0.5f;
    float zBack = zFront - d;

    // White body
    glColor3f(0.84f, 0.88f, 0.90f);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(cx - hw, 0.0f, zFront); glVertex3f(cx + hw, 0.0f, zFront); glVertex3f(cx + hw, h, zFront); glVertex3f(cx - hw, h, zFront);
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(cx - hw, 0.0f, zBack); glVertex3f(cx - hw, h, zBack); glVertex3f(cx + hw, h, zBack); glVertex3f(cx + hw, 0.0f, zBack);
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glVertex3f(cx - hw, 0.0f, zBack); glVertex3f(cx - hw, 0.0f, zFront); glVertex3f(cx - hw, h, zFront); glVertex3f(cx - hw, h, zBack);
    glNormal3f(1.0f, 0.0f, 0.0f);
    glVertex3f(cx + hw, 0.0f, zBack); glVertex3f(cx + hw, h, zBack); glVertex3f(cx + hw, h, zFront); glVertex3f(cx + hw, 0.0f, zFront);
    glEnd();

    // Blue roof band like the reference image front blocks.
    glColor3f(0.34f, 0.72f, 0.84f);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(cx - hw - 0.2f, h, zBack - 0.2f); glVertex3f(cx - hw - 0.2f, h, zFront + 0.2f);
    glVertex3f(cx + hw + 0.2f, h, zFront + 0.2f); glVertex3f(cx + hw + 0.2f, h, zBack - 0.2f);
    glEnd();
}

void drawModernTower(float cx, float cz, float w, float d, float h, float floorStep) {
    float hw = w * 0.5f;
    float hd = d * 0.5f;
    float doorW = w < 16.0f ? 2.4f : 3.4f;
    float doorH = 4.0f;
    float dzFront = cz + hd;

    // Main white concrete tower body.
    glColor3f(0.92f, 0.93f, 0.95f);
    glBegin(GL_QUADS);
    // Front face with a central entrance opening.
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(cx - hw, 0.0f, dzFront);          glVertex3f(cx - doorW, 0.0f, dzFront);
    glVertex3f(cx - doorW, h, dzFront);          glVertex3f(cx - hw, h, dzFront);
    glVertex3f(cx + doorW, 0.0f, dzFront);       glVertex3f(cx + hw, 0.0f, dzFront);
    glVertex3f(cx + hw, h, dzFront);             glVertex3f(cx + doorW, h, dzFront);
    glVertex3f(cx - doorW, doorH, dzFront);      glVertex3f(cx + doorW, doorH, dzFront);
    glVertex3f(cx + doorW, h, dzFront);          glVertex3f(cx - doorW, h, dzFront);
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(cx - hw, 0.0f, cz - hd); glVertex3f(cx - hw, h, cz - hd); glVertex3f(cx + hw, h, cz - hd); glVertex3f(cx + hw, 0.0f, cz - hd);
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glVertex3f(cx - hw, 0.0f, cz - hd); glVertex3f(cx - hw, 0.0f, cz + hd); glVertex3f(cx - hw, h, cz + hd); glVertex3f(cx - hw, h, cz - hd);
    glNormal3f(1.0f, 0.0f, 0.0f);
    glVertex3f(cx + hw, 0.0f, cz - hd); glVertex3f(cx + hw, h, cz - hd); glVertex3f(cx + hw, h, cz + hd); glVertex3f(cx + hw, 0.0f, cz + hd);
    glEnd();

    // Roof slab edge.
    glColor3f(0.75f, 0.77f, 0.80f);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(cx - hw - 0.3f, h, cz - hd - 0.3f); glVertex3f(cx - hw - 0.3f, h, cz + hd + 0.3f);
    glVertex3f(cx + hw + 0.3f, h, cz + hd + 0.3f); glVertex3f(cx + hw + 0.3f, h, cz - hd - 0.3f);
    glEnd();

    // Simple entrance frame and dark doorway void.
    glColor3f(0.34f, 0.72f, 0.84f);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(cx - doorW - 0.25f, 0.0f, dzFront + 0.03f); glVertex3f(cx + doorW + 0.25f, 0.0f, dzFront + 0.03f);
    glVertex3f(cx + doorW + 0.25f, 0.35f, dzFront + 0.03f); glVertex3f(cx - doorW - 0.25f, 0.35f, dzFront + 0.03f);
    glVertex3f(cx - doorW - 0.25f, doorH, dzFront + 0.03f); glVertex3f(cx + doorW + 0.25f, doorH, dzFront + 0.03f);
    glVertex3f(cx + doorW + 0.25f, doorH + 0.35f, dzFront + 0.03f); glVertex3f(cx - doorW - 0.25f, doorH + 0.35f, dzFront + 0.03f);
    glVertex3f(cx - doorW - 0.25f, 0.0f, dzFront + 0.03f); glVertex3f(cx - doorW + 0.10f, 0.0f, dzFront + 0.03f);
    glVertex3f(cx - doorW + 0.10f, doorH + 0.35f, dzFront + 0.03f); glVertex3f(cx - doorW - 0.25f, doorH + 0.35f, dzFront + 0.03f);
    glVertex3f(cx + doorW - 0.10f, 0.0f, dzFront + 0.03f); glVertex3f(cx + doorW + 0.25f, 0.0f, dzFront + 0.03f);
    glVertex3f(cx + doorW + 0.25f, doorH + 0.35f, dzFront + 0.03f); glVertex3f(cx + doorW - 0.10f, doorH + 0.35f, dzFront + 0.03f);
    glEnd();

    // White vertically rectangular double doors.
    glColor3f(0.96f, 0.96f, 0.97f);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(cx - doorW + 0.16f, 0.0f, dzFront + 0.02f); glVertex3f(cx - 0.08f, 0.0f, dzFront + 0.02f);
    glVertex3f(cx - 0.08f, doorH - 0.16f, dzFront + 0.02f); glVertex3f(cx - doorW + 0.16f, doorH - 0.16f, dzFront + 0.02f);
    glVertex3f(cx + 0.08f, 0.0f, dzFront + 0.02f); glVertex3f(cx + doorW - 0.16f, 0.0f, dzFront + 0.02f);
    glVertex3f(cx + doorW - 0.16f, doorH - 0.16f, dzFront + 0.02f); glVertex3f(cx + 0.08f, doorH - 0.16f, dzFront + 0.02f);
    glEnd();

    // Subtle panel grooves and handles for a more realistic look.
    glDisable(GL_LIGHTING);
    glColor3f(0.80f, 0.80f, 0.82f);
    glLineWidth(1.0f);
    glBegin(GL_LINES);
    glVertex3f(cx - doorW + 0.34f, 0.45f, dzFront + 0.025f); glVertex3f(cx - doorW + 0.34f, doorH - 0.55f, dzFront + 0.025f);
    glVertex3f(cx - 0.34f, 0.45f, dzFront + 0.025f);         glVertex3f(cx - 0.34f, doorH - 0.55f, dzFront + 0.025f);
    glVertex3f(cx + 0.34f, 0.45f, dzFront + 0.025f);         glVertex3f(cx + 0.34f, doorH - 0.55f, dzFront + 0.025f);
    glVertex3f(cx + doorW - 0.34f, 0.45f, dzFront + 0.025f); glVertex3f(cx + doorW - 0.34f, doorH - 0.55f, dzFront + 0.025f);
    glEnd();

    glColor3f(0.86f, 0.72f, 0.36f);
    glPointSize(4.0f);
    glBegin(GL_POINTS);
    glVertex3f(cx - 0.28f, 1.85f, dzFront + 0.03f);
    glVertex3f(cx + 0.28f, 1.85f, dzFront + 0.03f);
    glEnd();
    glEnable(GL_LIGHTING);

    // Front window bands per floor.
    glColor3f(0.42f, 0.60f, 0.78f);
    for (float fy = doorH + 0.45f; fy < h - 1.4f; fy += floorStep) {
        glBegin(GL_QUADS);
        glNormal3f(0.0f, 0.0f, 1.0f);
        for (float wx = cx - hw + 1.0f; wx < cx + hw - 1.8f; wx += 2.4f) {
            glVertex3f(wx, fy, cz + hd + 0.03f);
            glVertex3f(wx + 1.4f, fy, cz + hd + 0.03f);
            glVertex3f(wx + 1.4f, fy + 1.6f, cz + hd + 0.03f);
            glVertex3f(wx, fy + 1.6f, cz + hd + 0.03f);
        }
        glEnd();
    }

    // Horizontal slab lines for a realistic multi-floor facade rhythm.
    glDisable(GL_LIGHTING);
    glColor3f(0.85f, 0.86f, 0.88f);
    glLineWidth(1.0f);
    glBegin(GL_LINES);
    for (float fy = 2.0f; fy < h - 1.0f; fy += floorStep) {
        glVertex3f(cx - hw, fy, cz + hd + 0.04f);
        glVertex3f(cx + hw, fy, cz + hd + 0.04f);
    }
    glEnd();
    glEnable(GL_LIGHTING);
}

void drawMainAcademicComplex() {
    // Photo-inspired composition: two tall wings, one long rear academic block,
    // and a central front cylindrical atrium block.
    drawModernTower(-24.0f, -34.0f, 14.0f, 12.0f, 34.0f, 2.8f);
    drawModernTower(22.0f, -36.0f, 12.0f, 11.0f, 30.0f, 2.8f);
    drawModernTower(0.0f, -45.0f, 48.0f, 11.0f, 24.0f, 2.8f);

    // Front cylindrical block.
    GLUquadric* q = gluNewQuadric();
    if (q) {
        float cylR = 9.0f;
        float cylH = 18.0f;
        float cylZ = -29.0f;
        float cylDoorH = 4.2f;
        float cylDoorHalfAng = 12.0f;

        glColor3f(0.90f, 0.91f, 0.94f);
        for (float ang = -180.0f; ang < 180.0f; ang += 4.0f) {
            float a1 = ang * 3.1415926f / 180.0f;
            float a2 = (ang + 4.0f) * 3.1415926f / 180.0f;
            float amid = (ang + 2.0f);
            float x1 = cylR * sinf(a1);
            float z1 = cylZ + cylR * cosf(a1);
            float x2 = cylR * sinf(a2);
            float z2 = cylZ + cylR * cosf(a2);
            float nx = sinf((a1 + a2) * 0.5f);
            float nz = cosf((a1 + a2) * 0.5f);
            int inDoorArc = fabsf(amid) <= cylDoorHalfAng;

            // Upper side band (always present).
            glBegin(GL_QUADS);
            glNormal3f(nx, 0.0f, nz);
            glVertex3f(x1, cylDoorH, z1);
            glVertex3f(x2, cylDoorH, z2);
            glVertex3f(x2, cylH, z2);
            glVertex3f(x1, cylH, z1);
            glEnd();

            // Lower side band with an opening at the front door.
            if (!inDoorArc) {
                glBegin(GL_QUADS);
                glNormal3f(nx, 0.0f, nz);
                glVertex3f(x1, 0.0f, z1);
                glVertex3f(x2, 0.0f, z2);
                glVertex3f(x2, cylDoorH, z2);
                glVertex3f(x1, cylDoorH, z1);
                glEnd();
            }
        }

        // Top cap of cylindrical block.
        glColor3f(0.74f, 0.76f, 0.80f);
        glPushMatrix();
            glTranslatef(0.0f, cylH, cylZ);
            glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
            gluDisk(q, 0.0f, cylR, 40, 1);
        glPopMatrix();

        // Simple front entrance frame for cylindrical block.
        glColor3f(0.34f, 0.72f, 0.84f);
        glBegin(GL_QUADS);
        glNormal3f(0.0f, 0.0f, 1.0f);
        glVertex3f(-2.3f, 0.0f, cylZ + cylR + 0.05f); glVertex3f(2.3f, 0.0f, cylZ + cylR + 0.05f);
        glVertex3f(2.3f, 0.35f, cylZ + cylR + 0.05f); glVertex3f(-2.3f, 0.35f, cylZ + cylR + 0.05f);
        glVertex3f(-2.3f, cylDoorH, cylZ + cylR + 0.05f); glVertex3f(2.3f, cylDoorH, cylZ + cylR + 0.05f);
        glVertex3f(2.3f, cylDoorH + 0.35f, cylZ + cylR + 0.05f); glVertex3f(-2.3f, cylDoorH + 0.35f, cylZ + cylR + 0.05f);
        glVertex3f(-2.3f, 0.0f, cylZ + cylR + 0.05f); glVertex3f(-1.95f, 0.0f, cylZ + cylR + 0.05f);
        glVertex3f(-1.95f, cylDoorH + 0.35f, cylZ + cylR + 0.05f); glVertex3f(-2.3f, cylDoorH + 0.35f, cylZ + cylR + 0.05f);
        glVertex3f(1.95f, 0.0f, cylZ + cylR + 0.05f); glVertex3f(2.3f, 0.0f, cylZ + cylR + 0.05f);
        glVertex3f(2.3f, cylDoorH + 0.35f, cylZ + cylR + 0.05f); glVertex3f(1.95f, cylDoorH + 0.35f, cylZ + cylR + 0.05f);
        glEnd();

        // White vertically rectangular double doors for the atrium block.
        glColor3f(0.96f, 0.96f, 0.97f);
        glBegin(GL_QUADS);
        glNormal3f(0.0f, 0.0f, 1.0f);
        glVertex3f(-1.90f, 0.0f, cylZ + cylR + 0.04f); glVertex3f(-0.10f, 0.0f, cylZ + cylR + 0.04f);
        glVertex3f(-0.10f, cylDoorH - 0.15f, cylZ + cylR + 0.04f); glVertex3f(-1.90f, cylDoorH - 0.15f, cylZ + cylR + 0.04f);
        glVertex3f(0.10f, 0.0f, cylZ + cylR + 0.04f);  glVertex3f(1.90f, 0.0f, cylZ + cylR + 0.04f);
        glVertex3f(1.90f, cylDoorH - 0.15f, cylZ + cylR + 0.04f);  glVertex3f(0.10f, cylDoorH - 0.15f, cylZ + cylR + 0.04f);
        glEnd();

        glDisable(GL_LIGHTING);
        glColor3f(0.80f, 0.80f, 0.82f);
        glLineWidth(1.0f);
        glBegin(GL_LINES);
        glVertex3f(-1.58f, 0.45f, cylZ + cylR + 0.045f); glVertex3f(-1.58f, cylDoorH - 0.65f, cylZ + cylR + 0.045f);
        glVertex3f(-0.42f, 0.45f, cylZ + cylR + 0.045f); glVertex3f(-0.42f, cylDoorH - 0.65f, cylZ + cylR + 0.045f);
        glVertex3f(0.42f, 0.45f, cylZ + cylR + 0.045f);  glVertex3f(0.42f, cylDoorH - 0.65f, cylZ + cylR + 0.045f);
        glVertex3f(1.58f, 0.45f, cylZ + cylR + 0.045f);  glVertex3f(1.58f, cylDoorH - 0.65f, cylZ + cylR + 0.045f);
        glEnd();

        glColor3f(0.86f, 0.72f, 0.36f);
        glPointSize(4.0f);
        glBegin(GL_POINTS);
        glVertex3f(-0.28f, 1.95f, cylZ + cylR + 0.05f);
        glVertex3f(0.28f, 1.95f, cylZ + cylR + 0.05f);
        glEnd();
        glEnable(GL_LIGHTING);

        // Window panels around the cylindrical facade, floor by floor.
        glColor3f(0.42f, 0.60f, 0.78f);
        for (float wy = 2.0f; wy < 16.2f; wy += 2.8f) {
            for (float ang = -172.0f; ang <= 172.0f; ang += 11.0f) {
                float a1 = ang * 3.1415926f / 180.0f;
                float a2 = (ang + 7.5f) * 3.1415926f / 180.0f;
                float amid = (a1 + a2) * 0.5f;
                float r = 9.03f;
                float x1 = r * sinf(a1);
                float z1 = -29.0f + r * cosf(a1);
                float x2 = r * sinf(a2);
                float z2 = -29.0f + r * cosf(a2);

                glBegin(GL_QUADS);
                glNormal3f(sinf(amid), 0.0f, cosf(amid));
                glVertex3f(x1, wy, z1);
                glVertex3f(x2, wy, z2);
                glVertex3f(x2, wy + 1.65f, z2);
                glVertex3f(x1, wy + 1.65f, z1);
                glEnd();
            }
        }

        // Horizontal floor lines around the cylindrical block.
        glDisable(GL_LIGHTING);
        glColor3f(0.85f, 0.86f, 0.88f);
        glLineWidth(1.0f);
        for (float fy = 2.0f; fy < 16.8f; fy += 2.8f) {
            glBegin(GL_LINE_LOOP);
            for (float ang = 0.0f; ang < 360.0f; ang += 6.0f) {
                float a = ang * 3.1415926f / 180.0f;
                float rr = 9.12f;
                glVertex3f(rr * sinf(a), fy, -29.0f + rr * cosf(a));
            }
            glEnd();
        }
        glEnable(GL_LIGHTING);
        gluDeleteQuadric(q);
    }
}

void drawSmartCityFieldZone() {
    float minX = -31.0f;
    float maxX = 31.0f;
    float minZ = -16.0f;
    float maxZ = 16.0f;

    // Perimeter path around the field, similar to the pale ring roads in the reference.
    glColor3f(0.86f, 0.82f, 0.70f);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(minX - 4.0f, 0.027f, minZ - 4.0f); glVertex3f(minX - 4.0f, 0.027f, maxZ + 4.0f);
    glVertex3f(maxX + 4.0f, 0.027f, maxZ + 4.0f); glVertex3f(maxX + 4.0f, 0.027f, minZ - 4.0f);
    glEnd();

    // Main rectangular field.
    glColor3f(0.33f, 0.73f, 0.24f);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(minX, 0.028f, minZ); glVertex3f(minX, 0.028f, maxZ);
    glVertex3f(maxX, 0.028f, maxZ); glVertex3f(maxX, 0.028f, minZ);
    glEnd();

    // Horizontal turf striping like aerial field mowing pattern.
    for (int i = 0; i < 10; i++) {
        float zA = minZ + (maxZ - minZ) * (i / 10.0f);
        float zB = minZ + (maxZ - minZ) * ((i + 1) / 10.0f);
        if (i % 2 == 0) glColor3f(0.31f, 0.70f, 0.22f);
        else glColor3f(0.35f, 0.76f, 0.25f);

        glBegin(GL_QUADS);
        glNormal3f(0.0f, 1.0f, 0.0f);
        glVertex3f(minX, 0.029f, zA); glVertex3f(minX, 0.029f, zB);
        glVertex3f(maxX, 0.029f, zB); glVertex3f(maxX, 0.029f, zA);
        glEnd();
    }

    // Sparse field markings (cleaner than previous version).
    glDisable(GL_LIGHTING);
    glColor3f(0.92f, 0.95f, 0.88f);
    glLineWidth(1.5f);
    glBegin(GL_LINES);
    glVertex3f(0.0f, 0.031f, minZ + 1.5f); glVertex3f(0.0f, 0.031f, maxZ - 1.5f);
    glEnd();
    glEnable(GL_LIGHTING);

    // Small goal structures.
    drawGoalPost(0.0f, 11.0f, 0.65f);
    drawGoalPost(12.0f, -2.0f, 0.55f);

    // Low shrub belts (big trees removed).
    glColor3f(0.12f, 0.42f, 0.16f);
    for (float zc = minZ - 3.0f; zc <= maxZ + 3.0f; zc += 2.8f) {
        glPushMatrix(); glTranslatef(minX - 5.8f, 0.45f, zc); glutSolidSphere(0.55f, 10, 10); glPopMatrix();
        glPushMatrix(); glTranslatef(maxX + 5.8f, 0.45f, zc); glutSolidSphere(0.55f, 10, 10); glPopMatrix();
    }
    for (float xc = minX - 4.0f; xc <= maxX + 4.0f; xc += 3.0f) {
        // Keep main gate road clean: leave center gap with no shrubs.
        if (fabsf(xc) > 7.5f) {
            glPushMatrix(); glTranslatef(xc, 0.50f, maxZ + 6.0f); glutSolidSphere(0.60f, 10, 10); glPopMatrix();
        }
    }

    // Back approach path toward campus interior.
    glColor3f(0.86f, 0.82f, 0.70f);
    drawPathSegment(-6.0f, minZ - 4.0f, -6.0f, -30.0f, 5.5f);

}

// --- Drawing the Campus ---
void drawCampus() {
    // 1. Grass
    glColor3f(0.3f, 0.7f, 0.3f); 
    glBegin(GL_QUADS);
        glNormal3f(0.0f, 1.0f, 0.0f);
        glVertex3f(-100.0f, 0.0f, -100.0f); glVertex3f(-100.0f, 0.0f,  100.0f);
        glVertex3f( 100.0f, 0.0f,  100.0f); glVertex3f( 100.0f, 0.0f, -100.0f);
    glEnd();

    // 1.1 Main boundary and entry-zone elements.
    drawBoundary(45.0f, 29.0f, -72.0f);
    drawRoad(5.2f, 29.0f, 10.0f);
    drawMainGate();

    // 1.2 Smart city central field and pedestrian road network.
    drawSmartCityFieldZone();

    // 2. Main academic building complex (photo-inspired replacement)
    drawMainAcademicComplex();

    // Intentionally no campus name text in this version.
}

// --- Render Loop ---
void renderScene(void) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    gluLookAt(x, y, z, 
              x + lx, y + ly, z + lz,
              0.0f, 1.0f, 0.0f);

    drawCampus();

    glutSwapBuffers();
}

// --- Window Resize Handling ---
void changeSize(int w, int h) {
    if (h == 0) h = 1; 
    float ratio = w * 1.0 / h;
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glViewport(0, 0, w, h);
    gluPerspective(45.0f, ratio, 0.1f, 100.0f);
    glMatrixMode(GL_MODELVIEW);
}

// --- Keyboard Input ---
void processNormalKeys(unsigned char key, int xx, int yy) {
    float fraction = 1.0f; 
    switch (key) {
        case 'w': x += lx * fraction; y += ly * fraction; z += lz * fraction; break;
        case 's': x -= lx * fraction; y -= ly * fraction; z -= lz * fraction; break;
        case 'a': yaw -= 0.05f; updateCamera(); break;
        case 'd': yaw += 0.05f; updateCamera(); break;
        case 'q': y += fraction; break; 
        case 'e': y -= fraction; break; 
        case 'r': pitch += 0.05f; updateCamera(); break; 
        case 'f': pitch -= 0.05f; updateCamera(); break; 
        case 27: exit(0);
    }
    glutPostRedisplay(); 
}

int main(int argc, char **argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DEPTH | GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowPosition(100, 100);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Daffodil International University - 3D Campus");

    initLighting();

    glutDisplayFunc(renderScene);
    glutReshapeFunc(changeSize);
    glutKeyboardFunc(processNormalKeys);

    updateCamera(); 

    glutMainLoop();
    return 1;
}
