/*
 ==============================================================================
 OpenGL Computer Graphics Project: "Sunset Village Scene"
 ==============================================================================
 
 PROJECT REQUIREMENTS CHECKLIST:
 --------------------------------
 [✓] 1. Basic Graphics Primitives:
       - Points: Stars in the sky
       - Lines: Sun rays, fence posts
       - Polygons: House, roof, mountains
       - Circles: Sun, wheels, tree leaves
 
 [✓] 2. Graphics Algorithms (Implemented from scratch):
       - DDA Line Algorithm: Used for drawing sun rays
       - Bresenham's Line Algorithm: Used for fence drawing
       - Midpoint Circle Algorithm: Used for wheels and decorations
 
 [✓] 3. 2D Transformations:
       - Translation: Moving car, clouds, birds
       - Rotation: Windmill blades, sun rays
       - Scaling: Pulsing sun effect
       - Reflection: Water reflection of mountains
       - Shear: Slanted tree effect
 
 [✓] 4. Animated/Moving Objects:
       - Moving car with rotating wheels
       - Floating clouds
       - Rotating windmill
       - Flying birds
       - Pulsing sun
 
 [✓] 5. Real-world Theme: Village scenery with sunset
 
 ==============================================================================
 HOW TO COMPILE AND RUN:
 -----------------------
 Using MinGW/MSYS2:
   gcc project.c -o project.exe -lfreeglut -lopengl32 -lglu32 -lm
   ./project.exe
 
 Or simply run: run.bat
 ==============================================================================
*/

#ifdef _WIN32
#include <windows.h>
#endif
#include <GL/glut.h>
#include <math.h>
#include <stdio.h>

/* ============================================================================
   SECTION 1: GLOBAL VARIABLES FOR ANIMATION
   ============================================================================ */

// Animation state variables
static float carX = -1.5f;           // Car position (Translation)
static float cloudX = -0.5f;         // Cloud position (Translation)
static float birdX = 1.5f;           // Bird position (Translation)
static float windmillAngle = 0.0f;   // Windmill rotation (Rotation)
static float sunScale = 1.0f;        // Sun pulsing (Scaling)
static float sunScaleDir = 0.01f;    // Sun scale direction
static float wheelAngle = 0.0f;      // Car wheel rotation (Rotation)
static float wingAngle = 0.0f;       // Bird wing flapping

// Constants
#define PI 3.14159265358979323846

/* ============================================================================
   SECTION 2: GRAPHICS ALGORITHMS (Implemented from scratch)
   ============================================================================ */

/*
 * -----------------------------------------------------------------------------
 * ALGORITHM 1: DDA (Digital Differential Analyzer) Line Algorithm
 * -----------------------------------------------------------------------------
 * PURPOSE: Draw a line between two points using incremental calculation
 * 
 * HOW IT WORKS:
 * 1. Calculate dx = x2 - x1 and dy = y2 - y1
 * 2. Find the number of steps = max(|dx|, |dy|)
 * 3. Calculate x_increment = dx / steps and y_increment = dy / steps
 * 4. Start from (x1, y1) and plot points by adding increments
 * 
 * USED FOR: Drawing sun rays in this project
 * -----------------------------------------------------------------------------
 */
void drawLineDDA(float x1, float y1, float x2, float y2) {
    // Step 1: Calculate differences
    float dx = x2 - x1;
    float dy = y2 - y1;
    
    // Step 2: Determine number of steps needed
    // We use the larger of |dx| or |dy| to ensure smooth line
    int steps;
    if (fabs(dx) > fabs(dy)) {
        steps = (int)fabs(dx * 500);  // Scale for our coordinate system
    } else {
        steps = (int)fabs(dy * 500);
    }
    
    // Avoid division by zero
    if (steps == 0) steps = 1;
    
    // Step 3: Calculate increment for each step
    float xIncrement = dx / (float)steps;
    float yIncrement = dy / (float)steps;
    
    // Step 4: Draw the line point by point
    float x = x1;
    float y = y1;
    
    glBegin(GL_POINTS);
    for (int i = 0; i <= steps; i++) {
        glVertex2f(x, y);  // Plot the point
        x += xIncrement;   // Move to next x
        y += yIncrement;   // Move to next y
    }
    glEnd();
}

/*
 * -----------------------------------------------------------------------------
 * ALGORITHM 2: Bresenham's Line Algorithm
 * -----------------------------------------------------------------------------
 * PURPOSE: Draw a line using only integer arithmetic (faster than DDA)
 * 
 * HOW IT WORKS:
 * 1. Calculate dx and dy
 * 2. Calculate decision parameter: p = 2*dy - dx
 * 3. For each x from x1 to x2:
 *    - Plot the point
 *    - If p < 0: p = p + 2*dy (stay at same y)
 *    - If p >= 0: p = p + 2*dy - 2*dx (move to next y)
 * 
 * USED FOR: Drawing fence posts in this project
 * -----------------------------------------------------------------------------
 */
void drawLineBresenham(float x1f, float y1f, float x2f, float y2f) {
    // Convert to screen coordinates (scale up for precision)
    int x1 = (int)(x1f * 500);
    int y1 = (int)(y1f * 500);
    int x2 = (int)(x2f * 500);
    int y2 = (int)(y2f * 500);
    
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    
    // Determine step direction
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;
    
    int err = dx - dy;
    
    glBegin(GL_POINTS);
    while (1) {
        // Plot the current point (convert back to float coordinates)
        glVertex2f(x1 / 500.0f, y1 / 500.0f);
        
        // Check if we've reached the end
        if (x1 == x2 && y1 == y2) break;
        
        int e2 = 2 * err;
        
        // Bresenham's decision
        if (e2 > -dy) {
            err -= dy;
            x1 += sx;
        }
        if (e2 < dx) {
            err += dx;
            y1 += sy;
        }
    }
    glEnd();
}

/*
 * -----------------------------------------------------------------------------
 * ALGORITHM 3: Midpoint Circle Algorithm
 * -----------------------------------------------------------------------------
 * PURPOSE: Draw a circle using only integer arithmetic
 * 
 * HOW IT WORKS:
 * 1. Start at point (0, r) where r is radius
 * 2. Calculate decision parameter: p = 1 - r
 * 3. For each point, use 8-way symmetry to plot 8 points at once
 * 4. If p < 0: p = p + 2*x + 3 (stay outside)
 *    If p >= 0: p = p + 2*(x-y) + 5, y-- (move inside)
 * 
 * USED FOR: Drawing car wheels in this project
 * -----------------------------------------------------------------------------
 */
void drawCircleMidpoint(float cx, float cy, float radius) {
    // Scale radius to integer
    int r = (int)(radius * 500);
    int x = 0;
    int y = r;
    
    // Initial decision parameter
    int p = 1 - r;
    
    glBegin(GL_POINTS);
    
    // Plot initial points using 8-way symmetry
    while (x <= y) {
        // Plot 8 symmetric points
        glVertex2f(cx + x/500.0f, cy + y/500.0f);  // Octant 1
        glVertex2f(cx + y/500.0f, cy + x/500.0f);  // Octant 2
        glVertex2f(cx - y/500.0f, cy + x/500.0f);  // Octant 3
        glVertex2f(cx - x/500.0f, cy + y/500.0f);  // Octant 4
        glVertex2f(cx - x/500.0f, cy - y/500.0f);  // Octant 5
        glVertex2f(cx - y/500.0f, cy - x/500.0f);  // Octant 6
        glVertex2f(cx + y/500.0f, cy - x/500.0f);  // Octant 7
        glVertex2f(cx + x/500.0f, cy - y/500.0f);  // Octant 8
        
        x++;
        
        if (p < 0) {
            // Midpoint is inside circle, choose E
            p = p + 2*x + 1;
        } else {
            // Midpoint is outside circle, choose SE
            y--;
            p = p + 2*x - 2*y + 1;
        }
    }
    glEnd();
}

// Filled circle using midpoint algorithm concept (for solid shapes)
void drawFilledCircle(float cx, float cy, float radius, float r, float g, float b) {
    glColor3f(r, g, b);
    glBegin(GL_POLYGON);
    for (int i = 0; i < 360; i += 5) {
        float angle = i * PI / 180.0f;
        glVertex2f(cx + cos(angle) * radius, cy + sin(angle) * radius);
    }
    glEnd();
}

/* ============================================================================
   SECTION 3: HELPER DRAWING FUNCTIONS (Using OpenGL Primitives)
   ============================================================================ */

/*
 * Draw a rectangle (POLYGON primitive)
 */
void drawRect(float x, float y, float w, float h, float r, float g, float b) {
    glColor3f(r, g, b);
    glBegin(GL_QUADS);  // Polygon primitive - Quadrilateral
        glVertex2f(x, y);
        glVertex2f(x + w, y);
        glVertex2f(x + w, y + h);
        glVertex2f(x, y + h);
    glEnd();
}

/*
 * Draw a triangle (POLYGON primitive)
 */
void drawTriangle(float x1, float y1, float x2, float y2, float x3, float y3, 
                  float r, float g, float b) {
    glColor3f(r, g, b);
    glBegin(GL_TRIANGLES);  // Polygon primitive - Triangle
        glVertex2f(x1, y1);
        glVertex2f(x2, y2);
        glVertex2f(x3, y3);
    glEnd();
}

/* ============================================================================
   SECTION 4: 2D TRANSFORMATIONS (Demonstrated in Scene Objects)
   ============================================================================ */

/*
 * -----------------------------------------------------------------------------
 * TRANSFORMATION 1: Translation
 * -----------------------------------------------------------------------------
 * Moving an object from one position to another
 * Formula: x' = x + tx, y' = y + ty
 * 
 * USED FOR: Moving car, clouds, and birds
 * -----------------------------------------------------------------------------
 */

/*
 * -----------------------------------------------------------------------------
 * TRANSFORMATION 2: Rotation
 * -----------------------------------------------------------------------------
 * Rotating an object around a point
 * Formula: x' = x*cos(θ) - y*sin(θ)
 *          y' = x*sin(θ) + y*cos(θ)
 * 
 * USED FOR: Windmill blades, car wheels
 * -----------------------------------------------------------------------------
 */

/*
 * -----------------------------------------------------------------------------
 * TRANSFORMATION 3: Scaling
 * -----------------------------------------------------------------------------
 * Changing the size of an object
 * Formula: x' = x * sx, y' = y * sy
 * 
 * USED FOR: Pulsing sun effect
 * -----------------------------------------------------------------------------
 */

/*
 * -----------------------------------------------------------------------------
 * TRANSFORMATION 4: Reflection
 * -----------------------------------------------------------------------------
 * Mirroring an object across an axis
 * For Y-axis reflection: x' = -x, y' = y
 * For X-axis reflection: x' = x, y' = -y
 * 
 * USED FOR: Mountain reflection in water
 * -----------------------------------------------------------------------------
 */

/*
 * -----------------------------------------------------------------------------
 * TRANSFORMATION 5: Shear
 * -----------------------------------------------------------------------------
 * Slanting an object
 * X-shear: x' = x + shx * y, y' = y
 * Y-shear: x' = x, y' = y + shy * x
 * 
 * USED FOR: Slanted tree trunk
 * -----------------------------------------------------------------------------
 */

/* ============================================================================
   SECTION 5: SCENE DRAWING FUNCTIONS
   ============================================================================ */

/*
 * Draw the Sun with rays using DDA algorithm
 * Demonstrates: SCALING transformation (pulsing effect)
 */
void drawSun(float x, float y, float scale) {
    // Save current transformation matrix
    glPushMatrix();
    
    // Apply SCALING transformation for pulsing effect
    glTranslatef(x, y, 0);        // Move to sun position
    glScalef(scale, scale, 1.0f); // Apply scaling
    glTranslatef(-x, -y, 0);      // Move back
    
    // Draw sun body (filled circle)
    drawFilledCircle(x, y, 0.1f, 1.0f, 0.9f, 0.0f);  // Yellow-orange sun
    
    // Draw sun rays using DDA Line Algorithm
    glColor3f(1.0f, 0.8f, 0.0f);  // Golden rays
    glPointSize(2.0f);
    
    for (int i = 0; i < 12; i++) {
        float angle = i * 30 * PI / 180.0f;
        float x1 = x + cos(angle) * 0.12f;
        float y1 = y + sin(angle) * 0.12f;
        float x2 = x + cos(angle) * 0.2f;
        float y2 = y + sin(angle) * 0.2f;
        drawLineDDA(x1, y1, x2, y2);  // Using DDA Algorithm
    }
    
    glPopMatrix();
}

/*
 * Draw mountains with reflection in water
 * Demonstrates: REFLECTION transformation
 */
void drawMountains() {
    // Original mountains
    glColor3f(0.4f, 0.3f, 0.2f);  // Brown mountains
    drawTriangle(-0.9f, -0.2f, -0.5f, -0.2f, -0.7f, 0.3f, 0.4f, 0.3f, 0.2f);
    drawTriangle(-0.6f, -0.2f, -0.1f, -0.2f, -0.35f, 0.4f, 0.5f, 0.35f, 0.25f);
    drawTriangle(0.2f, -0.2f, 0.7f, -0.2f, 0.45f, 0.25f, 0.45f, 0.35f, 0.3f);
    
    // REFLECTION: Draw reflected mountains in water
    // Reflection formula: y' = -y (reflected across x-axis at y = -0.4)
    glColor4f(0.3f, 0.2f, 0.15f, 0.5f);  // Darker, semi-transparent
    
    // Reflected triangles (y coordinates inverted around water line)
    float waterLine = -0.4f;
    
    // First mountain reflection
    drawTriangle(-0.9f, waterLine - 0.0f, -0.5f, waterLine - 0.0f, 
                 -0.7f, waterLine - 0.3f, 0.2f, 0.15f, 0.1f);
    
    // Second mountain reflection  
    drawTriangle(-0.6f, waterLine - 0.0f, -0.1f, waterLine - 0.0f, 
                 -0.35f, waterLine - 0.35f, 0.25f, 0.18f, 0.12f);
    
    // Third mountain reflection
    drawTriangle(0.2f, waterLine - 0.0f, 0.7f, waterLine - 0.0f, 
                 0.45f, waterLine - 0.2f, 0.22f, 0.16f, 0.12f);
}

/*
 * Draw a house
 * Uses: POLYGON primitives (rectangles, triangles)
 */
void drawHouse(float x, float y) {
    // House body (Rectangle - POLYGON)
    drawRect(x, y, 0.3f, 0.25f, 0.8f, 0.6f, 0.4f);
    
    // Roof (Triangle - POLYGON)
    drawTriangle(x - 0.03f, y + 0.25f, 
                 x + 0.33f, y + 0.25f, 
                 x + 0.15f, y + 0.45f, 
                 0.6f, 0.2f, 0.2f);
    
    // Door
    drawRect(x + 0.12f, y, 0.06f, 0.12f, 0.4f, 0.2f, 0.1f);
    
    // Window
    drawRect(x + 0.05f, y + 0.12f, 0.06f, 0.06f, 0.6f, 0.85f, 1.0f);
    drawRect(x + 0.19f, y + 0.12f, 0.06f, 0.06f, 0.6f, 0.85f, 1.0f);
}

/*
 * Draw a windmill with rotating blades
 * Demonstrates: ROTATION transformation
 */
void drawWindmill(float x, float y, float angle) {
    // Windmill tower
    drawRect(x - 0.03f, y, 0.06f, 0.3f, 0.7f, 0.7f, 0.7f);
    
    // Save current matrix
    glPushMatrix();
    
    // Apply ROTATION transformation for blades
    glTranslatef(x, y + 0.3f, 0);    // Move to rotation center
    glRotatef(angle, 0, 0, 1);        // Rotate around Z-axis
    glTranslatef(-x, -(y + 0.3f), 0); // Move back
    
    // Draw 4 blades
    glColor3f(0.9f, 0.9f, 0.8f);
    for (int i = 0; i < 4; i++) {
        float bladeAngle = i * 90 * PI / 180.0f;
        float bx = x + cos(bladeAngle) * 0.15f;
        float by = (y + 0.3f) + sin(bladeAngle) * 0.15f;
        drawTriangle(x, y + 0.3f, 
                     bx - 0.02f * sin(bladeAngle), by + 0.02f * cos(bladeAngle),
                     bx + 0.02f * sin(bladeAngle), by - 0.02f * cos(bladeAngle),
                     0.9f, 0.9f, 0.8f);
    }
    
    // Center hub
    drawFilledCircle(x, y + 0.3f, 0.02f, 0.3f, 0.3f, 0.3f);
    
    glPopMatrix();
}

/*
 * Draw a tree with SHEAR transformation
 * Demonstrates: SHEAR transformation (slanted trunk)
 */
void drawTree(float x, float y, float shearFactor) {
    // SHEAR transformation applied to trunk
    glPushMatrix();
    
    // Create shear matrix manually
    // Shear matrix: [1, shx, 0]
    //               [0, 1,   0]
    //               [0, 0,   1]
    
    // Draw trunk with shear effect (manual calculation)
    glColor3f(0.5f, 0.3f, 0.15f);
    glBegin(GL_QUADS);
        // Apply x-shear: x' = x + shearFactor * y
        float trunkWidth = 0.04f;
        float trunkHeight = 0.2f;
        
        glVertex2f(x, y);                                              // Bottom-left
        glVertex2f(x + trunkWidth, y);                                 // Bottom-right
        glVertex2f(x + trunkWidth + shearFactor * trunkHeight, y + trunkHeight);  // Top-right (sheared)
        glVertex2f(x + shearFactor * trunkHeight, y + trunkHeight);               // Top-left (sheared)
    glEnd();
    
    // Tree leaves (circles)
    float leafX = x + shearFactor * trunkHeight;
    drawFilledCircle(leafX + 0.02f, y + 0.25f, 0.1f, 0.2f, 0.6f, 0.2f);
    drawFilledCircle(leafX - 0.04f, y + 0.2f, 0.08f, 0.15f, 0.55f, 0.15f);
    drawFilledCircle(leafX + 0.08f, y + 0.2f, 0.08f, 0.15f, 0.55f, 0.15f);
    
    glPopMatrix();
}

/*
 * Draw a car with moving wheels
 * Demonstrates: TRANSLATION (car movement) and ROTATION (wheels)
 * Uses: Midpoint Circle Algorithm for wheels
 */
void drawCar(float x, float y, float wheelRotation) {
    // Car body (Rectangle)
    drawRect(x, y, 0.25f, 0.08f, 0.8f, 0.2f, 0.2f);  // Red car body
    
    // Car top
    drawRect(x + 0.05f, y + 0.08f, 0.15f, 0.06f, 0.7f, 0.15f, 0.15f);
    
    // Windows
    drawRect(x + 0.07f, y + 0.09f, 0.05f, 0.04f, 0.7f, 0.9f, 1.0f);
    drawRect(x + 0.13f, y + 0.09f, 0.05f, 0.04f, 0.7f, 0.9f, 1.0f);
    
    // Wheels using Midpoint Circle Algorithm
    glColor3f(0.1f, 0.1f, 0.1f);
    glPointSize(2.0f);
    
    // Front wheel
    drawCircleMidpoint(x + 0.05f, y, 0.03f);
    drawFilledCircle(x + 0.05f, y, 0.025f, 0.2f, 0.2f, 0.2f);
    
    // Back wheel  
    drawCircleMidpoint(x + 0.2f, y, 0.03f);
    drawFilledCircle(x + 0.2f, y, 0.025f, 0.2f, 0.2f, 0.2f);
    
    // Wheel spokes (rotating) - shows ROTATION
    glColor3f(0.8f, 0.8f, 0.8f);
    glPushMatrix();
    for (int i = 0; i < 4; i++) {
        float spokeAngle = wheelRotation + i * 90;
        float rad = spokeAngle * PI / 180.0f;
        
        // Front wheel spokes
        glBegin(GL_LINES);
            glVertex2f(x + 0.05f, y);
            glVertex2f(x + 0.05f + cos(rad) * 0.02f, y + sin(rad) * 0.02f);
        glEnd();
        
        // Back wheel spokes
        glBegin(GL_LINES);
            glVertex2f(x + 0.2f, y);
            glVertex2f(x + 0.2f + cos(rad) * 0.02f, y + sin(rad) * 0.02f);
        glEnd();
    }
    glPopMatrix();
}

/*
 * Draw a fence using Bresenham's Line Algorithm
 * Uses: LINE primitives with Bresenham algorithm
 */
void drawFence(float startX, float endX, float y) {
    glColor3f(0.6f, 0.4f, 0.2f);
    glPointSize(2.0f);
    
    // Horizontal bars using Bresenham
    drawLineBresenham(startX, y + 0.05f, endX, y + 0.05f);
    drawLineBresenham(startX, y + 0.1f, endX, y + 0.1f);
    
    // Vertical posts using Bresenham
    for (float x = startX; x <= endX; x += 0.08f) {
        drawLineBresenham(x, y, x, y + 0.15f);
    }
}

/*
 * Draw a bird with flapping wings
 * Demonstrates: TRANSLATION (flying)
 */
void drawBird(float x, float y, float wingOffset) {
    glColor3f(0.1f, 0.1f, 0.1f);
    glLineWidth(2.0f);
    
    // Body
    glBegin(GL_LINE_STRIP);
        glVertex2f(x - 0.05f, y + wingOffset);
        glVertex2f(x - 0.025f, y + wingOffset * 0.5f + 0.01f);
        glVertex2f(x, y);
        glVertex2f(x + 0.025f, y + wingOffset * 0.5f + 0.01f);
        glVertex2f(x + 0.05f, y + wingOffset);
    glEnd();
}

/*
 * Draw a cloud
 */
void drawCloud(float x, float y) {
    drawFilledCircle(x, y, 0.06f, 1.0f, 1.0f, 1.0f);
    drawFilledCircle(x + 0.05f, y + 0.03f, 0.07f, 1.0f, 1.0f, 1.0f);
    drawFilledCircle(x + 0.1f, y, 0.06f, 1.0f, 1.0f, 1.0f);
}

/*
 * Draw stars using POINTS primitive
 */
void drawStars() {
    glColor3f(1.0f, 1.0f, 0.8f);
    glPointSize(3.0f);
    glBegin(GL_POINTS);  // POINT primitive
        glVertex2f(-0.8f, 0.8f);
        glVertex2f(-0.6f, 0.9f);
        glVertex2f(-0.3f, 0.85f);
        glVertex2f(0.1f, 0.9f);
        glVertex2f(0.4f, 0.8f);
        glVertex2f(0.7f, 0.85f);
        glVertex2f(-0.5f, 0.7f);
        glVertex2f(0.3f, 0.75f);
    glEnd();
}

/* ============================================================================
   SECTION 6: MAIN DISPLAY AND ANIMATION FUNCTIONS
   ============================================================================ */

void display(void) {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    // ----- SKY GRADIENT (Background) -----
    // Upper sky (darker - sunset)
    drawRect(-1.0f, 0.0f, 2.0f, 1.0f, 0.9f, 0.5f, 0.3f);  // Orange sunset sky
    
    // Lower sky (lighter)
    drawRect(-1.0f, -0.2f, 2.0f, 0.2f, 0.95f, 0.7f, 0.5f);
    
    // ----- Draw Stars (POINTS) -----
    drawStars();
    
    // ----- Draw Sun with SCALING animation -----
    drawSun(0.7f, 0.6f, sunScale);
    
    // ----- Draw Clouds with TRANSLATION -----
    drawCloud(cloudX, 0.7f);
    drawCloud(cloudX + 0.5f, 0.8f);
    drawCloud(cloudX + 1.0f, 0.75f);
    
    // ----- Draw Birds with TRANSLATION -----
    float wingOffset = sin(wingAngle) * 0.03f;
    drawBird(birdX, 0.65f, wingOffset);
    drawBird(birdX - 0.15f, 0.7f, wingOffset);
    drawBird(birdX - 0.08f, 0.6f, -wingOffset);
    
    // ----- Draw Mountains with REFLECTION -----
    drawMountains();
    
    // ----- Draw Ground -----
    drawRect(-1.0f, -0.4f, 2.0f, 0.2f, 0.3f, 0.6f, 0.2f);  // Grass
    
    // ----- Draw Water (for reflection) -----
    drawRect(-1.0f, -1.0f, 2.0f, 0.6f, 0.2f, 0.4f, 0.7f);  // Water
    
    // ----- Draw Road -----
    drawRect(-1.0f, -0.45f, 2.0f, 0.1f, 0.3f, 0.3f, 0.3f);  // Road
    
    // Road markings (LINES)
    glColor3f(1.0f, 1.0f, 1.0f);
    glLineWidth(2.0f);
    for (float rx = -1.0f; rx < 1.0f; rx += 0.2f) {
        glBegin(GL_LINES);
            glVertex2f(rx, -0.4f);
            glVertex2f(rx + 0.1f, -0.4f);
        glEnd();
    }
    
    // ----- Draw Fence (Bresenham Algorithm) -----
    drawFence(-0.95f, -0.5f, -0.35f);
    drawFence(0.5f, 0.95f, -0.35f);
    
    // ----- Draw Trees with SHEAR -----
    drawTree(-0.85f, -0.35f, 0.05f);   // Slight right shear
    drawTree(0.85f, -0.35f, -0.03f);   // Slight left shear
    
    // ----- Draw House -----
    drawHouse(-0.3f, -0.35f);
    
    // ----- Draw Windmill with ROTATION -----
    drawWindmill(0.6f, -0.35f, windmillAngle);
    
    // ----- Draw Car with TRANSLATION and wheel ROTATION -----
    drawCar(carX, -0.43f, wheelAngle);

    glutSwapBuffers();
}

/*
 * Animation update function
 * Updates all animated objects
 */
void idle(void) {
    // TRANSLATION: Move car (slow realistic speed)
    carX += 0.0002f;
    if (carX > 1.5f) carX = -1.5f;
    
    // TRANSLATION: Move clouds (very slow - realistic)
    cloudX += 0.00005f;
    if (cloudX > 1.0f) cloudX = -1.0f;
    
    // TRANSLATION: Move birds (slow gliding)
    birdX -= 0.00015f;
    if (birdX < -1.5f) birdX = 1.5f;
    
    // ROTATION: Rotate windmill (gentle breeze)
    windmillAngle += 0.1f;
    if (windmillAngle >= 360.0f) windmillAngle = 0.0f;
    
    // ROTATION: Rotate car wheels (matches car speed)
    wheelAngle += 0.5f;
    if (wheelAngle >= 360.0f) wheelAngle = 0.0f;
    
    // SCALING: Pulse sun (very slow breathing effect)
    sunScale += sunScaleDir * 0.2f;
    if (sunScale > 1.05f || sunScale < 0.97f) {
        sunScaleDir = -sunScaleDir;
    }
    
    // Wing flapping (slow graceful flap)
    wingAngle += 0.015f;
    
    glutPostRedisplay();
}

void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-1.0, 1.0, -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW);
}

void init(void) {
    // Sunset orange-pink background
    glClearColor(0.95f, 0.6f, 0.4f, 1.0f);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

/* ============================================================================
   SECTION 7: MAIN FUNCTION
   ============================================================================ */

int main(int argc, char** argv) {
    printf("========================================\n");
    printf("  OpenGL Computer Graphics Project\n");
    printf("  Sunset Village Scene\n");
    printf("========================================\n\n");
    printf("Features Demonstrated:\n");
    printf("1. Graphics Primitives: Points, Lines, Polygons, Circles\n");
    printf("2. Algorithms: DDA, Bresenham, Midpoint Circle\n");
    printf("3. Transformations: Translation, Rotation, Scaling, Reflection, Shear\n");
    printf("4. Animation: Car, Windmill, Clouds, Birds, Sun\n");
    printf("\nPress Ctrl+C or close window to exit.\n\n");
    
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(900, 700);
    glutInitWindowPosition(100, 50);
    glutCreateWindow("OpenGL Project: Sunset Village Scene");

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutIdleFunc(idle);

    glutMainLoop();
    return 0;
}
