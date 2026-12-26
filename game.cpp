// ============================================================
//  game.cpp  –  Rush Hour Game
//  Department of Computing
//  Student Name: Muhammad Ahmad
//  Student ID: 260201068
//  Student Name: Muhammad Abdullah
//  Student ID: 260201021
//  HOW TO BUILD AND RUN:
//    1. bash install-libraries.sh   (only needed once)
//    2. make
//    3. ./game
//
//  This is the main file you will edit to build your game.
//  Read the comments carefully – every section is explained.
// ============================================================

#include "util.h"    // drawing helpers (DrawCircle, DrawSquare, etc.)
#include <iostream>  // for cout / cin
#include <string>    // for string
#include <cmath>     // for cos, sin, sqrt, etc.

using namespace std;


// ============================================================
//  GLOBAL VARIABLES
//  Variables declared here are accessible from every function.
//  Think of them as the "memory" of your game.
// ============================================================

// Position of the player's car (x = horizontal, y = vertical).
// (0, 0) is the bottom-left corner of the window.
int carX = 400;
int carY = 400;

// The player's score (increases as the game progresses).
int score = 0;

// Controls which direction the demo car is moving.
// true  -> moving left
// false -> moving right
bool movingLeft = true;


// ============================================================
//  SetCanvasSize
//
//  Sets up the coordinate system for the game window.
//  After this call, positions go from (0,0) at the
//  bottom-left to (width-1, height-1) at the top-right.
//
//  You do NOT need to change this function.
// ============================================================
void SetCanvasSize(int width, int height) {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, width, 0, height, -1, 1);  // map pixels to screen coordinates
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}


// ============================================================
//  drawCar
//
//  Draws the player's car as a white square at (carX, carY).
//  To change the car's appearance, modify what's inside here.
// ============================================================
void drawCar() {
    DrawSquare(carX, carY, 20, colors[WHITE]);
}


// ============================================================
//  moveDemoCar
//
//  Automatically bounces the car left and right across the
//  screen to demonstrate the Timer function.
//  This is just an example – you can replace it with your
//  own movement logic.
// ============================================================
void moveDemoCar() {
    if (movingLeft) {
        carX -= 10;             // move left by 10 pixels
        if (carX < 100) {
            movingLeft = false; // reverse direction at the left edge
        }
    } else {
        carX += 10;             // move right by 10 pixels
        if (carX > 900) {
            movingLeft = true;  // reverse direction at the right edge
        }
    }
}


// ============================================================
//  GameDisplay
//
//  This function is called automatically every frame to draw
//  everything on screen.
//
//  ORDER MATTERS: things drawn later appear on top of things
//  drawn earlier (like layers of paper).
//
//  To add new objects, call drawing functions from util.h here.
// ============================================================
void GameDisplay() {

    // --- Set background color (Red, Green, Blue, Alpha) ---
    // All values are between 0.0 (dark) and 1.0 (bright).
    // Currently set to solid black.
    glClearColor(0.0, 0.0, 0.0, 1.0);
    glClear(GL_COLOR_BUFFER_BIT);   // apply the background color

    // --- Draw game objects ---

    // A red square near the bottom center (x=400, y=20, size=40)
    DrawSquare(400, 20, 40, colors[RED]);

    // A green square in the middle area
    DrawSquare(250, 250, 20, colors[GREEN]);

    // Display the player's score in the top-left area
    DrawString(50, 800, "Score = " + Num2Str(score), colors[MISTY_ROSE]);

    // A triangle: three corner points, then a color
    DrawTriangle(300, 450,   // vertex 1 (x1, y1)
                 340, 450,   // vertex 2 (x2, y2)
                 320, 490,   // vertex 3 (x3, y3)
                 colors[MISTY_ROSE]);

    // A vertical line from (550, 50) to (550, 480) with thickness 10
    DrawLine(550, 50, 550, 480, 10, colors[MISTY_ROSE]);

    // Three red circles in a row (like traffic lights or lives)
    DrawCircle(50, 670, 10, colors[RED]);
    DrawCircle(70, 670, 10, colors[RED]);
    DrawCircle(90, 670, 10, colors[RED]);

    // Some rounded rectangles – (x, y, width, height, color, corner_radius)
    DrawRoundRect(500, 200,  50, 100, colors[DARK_SEA_GREEN],   70);
    DrawRoundRect(100, 200, 100,  50, colors[DARK_OLIVE_GREEN],  20);
    DrawRoundRect(100, 100,  50, 100, colors[DARK_OLIVE_GREEN],  30);
    DrawRoundRect(200, 100, 100,  50, colors[LIME_GREEN],        40);
    DrawRoundRect(350, 100, 100,  50, colors[LIME_GREEN],        20);

    // Draw the player's car
    drawCar();

    // Show everything on screen (do not remove this line)
    glutSwapBuffers();
}


// ============================================================
//  NonPrintableKeys
//
//  Called automatically when an arrow key (or similar
//  non-letter key) is pressed.
//
//  key  -> which key was pressed (e.g. GLUT_KEY_LEFT)
//  x, y -> mouse position when the key was pressed (pixels)
// ============================================================
void NonPrintableKeys(int key, int x, int y) {

    if (key == GLUT_KEY_LEFT) {
        carX -= 10;         // move car left
    }
    else if (key == GLUT_KEY_RIGHT) {
        carX += 10;         // move car right
    }
    else if (key == GLUT_KEY_UP) {
        carY += 10;         // move car up
    }
    else if (key == GLUT_KEY_DOWN) {
        carY -= 10;         // move car down
    }

    glutPostRedisplay();    // redraw the screen after the key press
}


// ============================================================
//  PrintableKeys
//
//  Called automatically when a regular key (a letter, number,
//  Enter, Escape, etc.) is pressed.
//
//  key  -> ASCII code of the key pressed
//  x, y -> mouse position when the key was pressed (pixels)
// ============================================================
void PrintableKeys(unsigned char key, int x, int y) {

    // Press Escape (ASCII 27) to close the game
    if (key == 27) {
        exit(0);
    }

    // Press 'b' or 'B' to place a bomb (placeholder – add your logic here)
    if (key == 'b' || key == 'B') {
        cout << "Bomb placed at (" << carX << ", " << carY << ")" << endl;
    }

    glutPostRedisplay();    // redraw the screen after the key press
}


// ============================================================
//  Timer
//
//  Called automatically at a regular interval (every 100 ms
//  by default, which is about 10 times per second).
//
//  Use this function to:
//    - Move objects automatically
//    - Check for collisions
//    - Update the score
//    - Spawn enemies
//
//  Do NOT remove the glutTimerFunc call at the bottom –
//  it schedules the next Timer call.
// ============================================================
void Timer(int unused) {

    // Move the demo car back and forth automatically
    moveDemoCar();

    // Schedule the next Timer call (100 ms = 0.1 seconds from now)
    glutTimerFunc(100, Timer, 0);

    glutPostRedisplay();    // redraw the screen after each timer tick
}


// ============================================================
//  MouseMoved
//
//  Called automatically when the mouse moves inside the window
//  WITHOUT any button being held down.
//
//  x, y -> current mouse position in window pixels
//  Note: y = 0 is the TOP of the window (opposite of drawing coords)
// ============================================================
void MouseMoved(int x, int y) {
    // Uncomment the line below to print mouse position to the terminal:
    // cout << "Mouse at (" << x << ", " << y << ")" << endl;
    glutPostRedisplay();
}


// ============================================================
//  MousePressedAndMoved
//
//  Called automatically when the mouse moves inside the window
//  WITH a button held down (i.e. click-and-drag).
//
//  x, y -> current mouse position in window pixels
// ============================================================
void MousePressedAndMoved(int x, int y) {
    // Uncomment the line below to print mouse position to the terminal:
    // cout << "Dragging at (" << x << ", " << y << ")" << endl;
    glutPostRedisplay();
}


// ============================================================
//  MouseClicked
//
//  Called automatically when a mouse button is pressed or
//  released inside the game window.
//
//  button -> which button: GLUT_LEFT_BUTTON or GLUT_RIGHT_BUTTON
//  state  -> GLUT_DOWN (pressed) or GLUT_UP (released)
//  x, y   -> mouse position when the click happened (pixels)
// ============================================================
void MouseClicked(int button, int state, int x, int y) {

    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        cout << "Left click at (" << x << ", " << y << ")" << endl;
    }
    else if (button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN) {
        cout << "Right click at (" << x << ", " << y << ")" << endl;
    }

    glutPostRedisplay();
}


// ============================================================
//  main
//
//  This is where the program starts.
//  It sets up the window and registers all the callback
//  functions above so the library knows which function to call
//  for drawing, key presses, mouse events, and the timer.
//
//  You generally do NOT need to change this function.
// ============================================================
int main(int argc, char* argv[]) {

    int windowWidth  = 1020;
    int windowHeight = 840;

    InitRandomizer();                              // seed the random number generator

    glutInit(&argc, argv);                         // initialize the graphics library
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);  // use double-buffering for smooth animation
    glutInitWindowPosition(50, 50);                // position of the window on screen
    glutInitWindowSize(windowWidth, windowHeight); // size of the window in pixels
    glutCreateWindow("Rush Hour - Department of Computing"); // window title bar text
    SetCanvasSize(windowWidth, windowHeight);      // set up the coordinate system

    // Tell the library which functions to call for each event:
    glutDisplayFunc(GameDisplay);           // draw the scene
    glutSpecialFunc(NonPrintableKeys);      // arrow keys, F-keys, etc.
    glutKeyboardFunc(PrintableKeys);        // letters, numbers, Escape, etc.
    glutMouseFunc(MouseClicked);            // mouse button clicks
    glutPassiveMotionFunc(MouseMoved);      // mouse movement (no button held)
    glutMotionFunc(MousePressedAndMoved);   // mouse movement (button held down)
    glutTimerFunc(100, Timer, 0);           // start the timer (fires every 100 ms)

    // Hand control to the library – it will call our functions as needed.
    // This line never returns.
    glutMainLoop();

    return 0;
}
// Added by: Muhammad Ahmad 
// title: windows and game settings
#include "util.h"
#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

// Window and game settings
const int WIDTH = 1020, HEIGHT = 840;
const int ROWS = 20, COLS = 20, CELL = 32;
const int LEFT = 32, BOTTOM = 48;
const int PASSENGERS = 5, CARS = 10;
const int TARGET = 100, SHIFT_TIME = 180;

// Simple numbers are used.
const int MENU = 0, PLAYING = 1, PAUSED = 2, HELP = 3, RESULTS = 4;
const int ROAD = 0, BUILDING = 1, PARK = 2, HOSPITAL = 3, STATION = 4;
const int UP = 0, DOWN = 1, LEFT_MOVE = 2, RIGHT_MOVE = 3;

// Step note 1: The following code continues this part of the taxi game.
int screen = MENU;
// Step note 2: The following code continues this part of the taxi game.
// Step note 3: The following code continues this part of the taxi game.
int city[ROWS][COLS];

// Passenger information is stored in simple parallel arrays.
// Step note 4: The following code continues this part of the taxi game.
int pickupX[PASSENGERS], pickupY[PASSENGERS];
// Step note 5: The following code continues this part of the taxi game.
// Step note 6: The following code continues this part of the taxi game.
int destinationX[PASSENGERS], destinationY[PASSENGERS];
// Step note 7: The following code continues this part of the taxi game.
int passengerActive[PASSENGERS], passengerWaiting[PASSENGERS];
// Step note 8: The following code continues this part of the taxi game.
// Step note 9: The following code continues this part of the taxi game.
int passengerOnboard[PASSENGERS], patience[PASSENGERS], reward[PASSENGERS];


// Added By Abdullah 
// Title: Global Game State, Leaderboard Arrays & Helper Functions
// Traffic information is also stored in arrays.

// Step note 10: The following code continues this part of the taxi game.

int carX[CARS], carY[CARS], carDirection[CARS];

// Step note 11: The following code continues this part of the taxi game.

// Step note 12: The following code continues this part of the taxi game.

int carColor[CARS], carDelay[CARS];



// Step note 13: The following code continues this part of the taxi game.

string playerName = "", typedName = "";

// Step note 14: The following code continues this part of the taxi game.

// Step note 15: The following code continues this part of the taxi game.

string message = "Enter your name and choose a taxi.";

// Step note 16: The following code continues this part of the taxi game.

int taxiX = 5, taxiY = 0, taxiChoice = 0;

// Step note 17: The following code continues this part of the taxi game.

// Step note 18: The following code continues this part of the taxi game.

int points = 0, lives = 3, timeLeft = SHIFT_TIME;

// Step note 19: The following code continues this part of the taxi game.

int delivered = 0, missed = 0, carried = -1;

// Step note 20: The following code continues this part of the taxi game.

// Step note 21: The following code continues this part of the taxi game.

int tick = 0, trafficClock = 0, passengerClock = 0;

// Step note 22: The following code continues this part of the taxi game.

int collisionLock = 0, messageClock = 0;

// Step note 23: The following code continues this part of the taxi game.

// Step note 24: The following code continues this part of the taxi game.

bool gridVisible = false, autoDrive = false, scoreSaved = false;



// Step note 25: The following code continues this part of the taxi game.

string scoreNames[6];

// Step note 26: The following code continues this part of the taxi game.

// Step note 27: The following code continues this part of the taxi game.

int scorePoints[6], scoreCount = 0;



// Step note 28: The following code continues this part of the taxi game.

int randomBetween(int low, int high) {

return low + rand() % (high - low + 1);

}


// Step note 29: The following code continues this part of the taxi game.

// Step note 30: The following code continues this part of the taxi game.

bool inside(int x, int y) {

return x >= 0 && x < COLS && y >= 0 && y < ROWS;

}

// Added By: Muhammad Ahmad 
// Title: UTILITY FUNCTIONS AND HELPER FUNCTIONS

// Step note 31: The following code continues this part of the taxi game.

bool samePlace(int x1, int y1, int x2, int y2) {

return x1 == x2 && y1 == y2;

}

// Step note 32: The following code continues this part of the taxi game.
// Step note 33: The following code continues this part of the taxi game.
int distanceBetween(int x1, int y1, int x2, int y2) {
return abs(x1 - x2) + abs(y1 - y2);
}

// Step note 34: The following code continues this part of the taxi game.
int pixelX(int x) { return LEFT + x * CELL;
}
// Step note 35: The following code continues this part of the taxi game.
// Step note 36: The following code continues this part of the taxi game.
int pixelY(int y) { return BOTTOM + y * CELL;
}

// Step note 37: The following code continues this part of the taxi game.
void say(string text) {
message = text;
messageClock = 40;
}

// Step note 38: The following code continues this part of the taxi game.
// Step note 39: The following code continues this part of the taxi game.
void textAt(int x, int y, string text, int color) {
DrawString(x, y, text, colors[color]);
}

// Step note 40: The following code continues this part of the taxi game.
void centered(int x, int y, string text, int color) {
DrawString(x - (int)text.length() * 4, y, text, colors[color]);
}

// Step note 41: The following code continues this part of the taxi game.
void panel(int x, int y, int w, int h, int color) {
DrawRoundRect(x, y, w, h, colors[color], 10);
}

// Step note 42: The following code continues this part of the taxi game.
// Step note 43: The following code continues this part of the taxi game.
void button(int x, int y, int w, int h, string title, int color) {
panel(x, y, w, h, color);
centered(x + w / 2, y + h / 2 - 5, title, BLACK);
}

// Step note 44: The following code continues this part of the taxi game.
// -------------------- CITY --------------------

// Step note 45: The following code continues this part of the taxi game.


// Added By Abdullah
// Title: City Map Generation and Road Navigation System
// Step note 46: The following code continues this part of the taxi game.
void clearCity() {
for (int y = 0; y < ROWS; y++)
for (int x = 0; x < COLS; x++)
city[y][x] = ROAD;
}

// Step note 47: The following code continues this part of the taxi game.
void roadRow(int row) {
for (int x = 0; x < COLS; x++) city[row][x] = ROAD;
}

// Step note 48: The following code continues this part of the taxi game.
// Step note 49: The following code continues this part of the taxi game.
void roadColumn(int column) {
for (int y = 0; y < ROWS; y++) city[y][column] = ROAD;
}

// Step note 50: The following code continues this part of the taxi game.
void buildingBlock(int x, int y) {
for (int row = y; row < y + 3; row++)
for (int column = x; column < x + 3; column++)
if (inside(column, row)) city[row][column] = BUILDING;
}

// Step note 51: The following code continues this part of the taxi game.
// Step note 52: The following code continues this part of the taxi game.
void createCity() {
clearCity();

for (int i = 0; i < ROWS; i++) {
if (i % 5 != 0) {
roadRow(i);
roadColumn(i);
}
}

for (int y = 1; y < ROWS; y += 5)
for (int x = 1; x < COLS; x += 5)
buildingBlock(x, y);

roadRow(0);
roadRow(5);
roadRow(10);
roadRow(15);
roadColumn(0);
roadColumn(5);
roadColumn(10);
roadColumn(15);
roadColumn(19);

city[2][2] = PARK;
city[7][12] = HOSPITAL;
city[12][7] = STATION;
city[17][17] = PARK;
}

// Step note 53: The following code continues this part of the taxi game.
bool isRoad(int x, int y) {
return inside(x, y) && city[y][x] != BUILDING;
}

// Step note 54: The following code continues this part of the taxi game.
// Step note 55: The following code continues this part of the taxi game.
void nextPosition(int x, int y, int direction, int &newX, int &newY) {
newX = x;
newY = y;

if (direction == UP) newY++;
else if (direction == DOWN) newY--;
else if (direction == LEFT_MOVE) newX--;
else if (direction == RIGHT_MOVE) newX++;
}


// Added By Ahmad
// Title: PASSENGER MANAGEMENT, TRAFFIC SYSTEM & SCORE MANAGEMENT

// Step note 56: The following code continues this part of the taxi game.
// -------------------- PASSENGERS --------------------

// Step note 57: The following code continues this part of the taxi game.
// Step note 58: The following code continues this part of the taxi game.
void resetPassenger(int i) {
pickupX[i] = pickupY[i] = +1;
destinationX[i] = destinationY[i] = +1;
passengerActive[i] = 0;
passengerWaiting[i] = 0;
passengerOnboard[i] = 0;
patience[i] = 0;
reward[i] = 20;
}

// Step note 59: The following code continues this part of the taxi game.
bool passengerUses(int x, int y) {
for (int i = 0; i < PASSENGERS; i++) {
if (passengerActive[i] && passengerWaiting[i] &&
samePlace(pickupX[i], pickupY[i], x, y)) return true;

if (passengerActive[i] && passengerOnboard[i] &&
samePlace(destinationX[i], destinationY[i], x, y)) return true;
}
return false;
}

// Step note 60: The following code continues this part of the taxi game.
// Step note 61: The following code continues this part of the taxi game.
bool carUses(int x, int y) {
for (int i = 0; i < CARS; i++)
if (samePlace(carX[i], carY[i], x, y)) return true;
return false;
}

// Step note 62: The following code continues this part of the taxi game.
void randomRoad(int &x, int &y) {
for (int tries = 0; tries < 500; tries++) {
x = randomBetween(0, COLS - 1);
y = randomBetween(0, ROWS - 1);

if (isRoad(x, y) && !samePlace(x, y, taxiX, taxiY) &&
!passengerUses(x, y) && !carUses(x, y)) return;
}

x = 5;
y = 0;
}

// Step note 63: The following code continues this part of the taxi game.
// Step note 64: The following code continues this part of the taxi game.
void spawnPassenger(int i) {
randomRoad(pickupX[i], pickupY[i]);
randomRoad(destinationX[i], destinationY[i]);

// Step note 65: The following code continues this part of the taxi game.
int tries = 0;
while (distanceBetween(pickupX[i], pickupY[i],
destinationX[i], destinationY[i]) < 4 && tries < 100) {
randomRoad(destinationX[i], destinationY[i]);
tries++;
}

passengerActive[i] = 1;
passengerWaiting[i] = 1;
passengerOnboard[i] = 0;
patience[i] = randomBetween(90, 160);
reward[i] = randomBetween(18, 30);
}

// Step note 66: The following code continues this part of the taxi game.
// Step note 67: The following code continues this part of the taxi game.
int waitingCount() {
// Step note 68: The following code continues this part of the taxi game.
int total = 0;
for (int i = 0; i < PASSENGERS; i++)
if (passengerActive[i] && passengerWaiting[i]) total++;
return total;
}

// Step note 69: The following code continues this part of the taxi game.
// Step note 70: The following code continues this part of the taxi game.
void replenishPassengers() {
if (waitingCount() >= 3) return;

for (int i = 0; i < PASSENGERS; i++) {
if (!passengerActive[i]) {
spawnPassenger(i);
return;
}
}
}

// Step note 71: The following code continues this part of the taxi game.
void resetPassengers() {
for (int i = 0; i < PASSENGERS; i++) resetPassenger(i);
carried = -1;
}

// Step note 72: The following code continues this part of the taxi game.
// Step note 73: The following code continues this part of the taxi game.
// -------------------- TRAFFIC --------------------

// Step note 74: The following code continues this part of the taxi game.
void resetCar(int i) {
if (i % 2 == 0) {
carX[i] = randomBetween(0, 19);
carY[i] = (i % 4) * 5;
carDirection[i] = LEFT_MOVE;
}
else {
carX[i] = (i % 4) * 5;
carY[i] = randomBetween(0, 19);
carDirection[i] = UP;
}

if (!isRoad(carX[i], carY[i])) {
carX[i] = 5;
carY[i] = 0;
}

carColor[i] = i % 3;
carDelay[i] = randomBetween(0, 3);
}

// Step note 75: The following code continues this part of the taxi game.
// Step note 76: The following code continues this part of the taxi game.
void createTraffic() {
for (int i = 0; i < CARS; i++) resetCar(i);
}

// Step note 77: The following code continues this part of the taxi game.
// -------------------- SCORES AND RESET --------------------

// Step note 78: The following code continues this part of the taxi game.
// Step note 79: The following code continues this part of the taxi game.
void sortScores() {
for (int i = 0; i < scoreCount - 1; i++) {
for (int j = 0; j < scoreCount - i - 1; j++) {
if (scorePoints[j] < scorePoints[j + 1]) {
// Step note 80: The following code continues this part of the taxi game.
int tempPoints = scorePoints[j];
scorePoints[j] = scorePoints[j + 1];
scorePoints[j + 1] = tempPoints;

// Step note 81: The following code continues this part of the taxi game.
// Step note 82: The following code continues this part of the taxi game.
string tempName = scoreNames[j];
scoreNames[j] = scoreNames[j + 1];
scoreNames[j + 1] = tempName;
}
}
}
}

// Step note 83: The following code continues this part of the taxi game.
void addScore() {
if (scoreSaved) return;

if (scoreCount < 6) scoreCount++;
scoreNames[scoreCount - 1] = playerName;
scorePoints[scoreCount - 1] = points;
sortScores();

if (scoreCount > 5) scoreCount = 5;
scoreSaved = true;
}

// GAME CONTROL, PLAYER ACTIONS AND PASSENGER MANAGEMENT

// Step note 84: The following code continues this part of the taxi game.
// Step note 85: The following code continues this part of the taxi game.
void finishGame() {
screen = RESULTS;
autoDrive = false;
addScore();
}

// Step note 86: The following code continues this part of the taxi game.
void resetGame() {
points = 0;
lives = 3;
timeLeft = SHIFT_TIME;
delivered = 0;
missed = 0;
carried = -1;
tick = trafficClock = passengerClock = collisionLock = messageClock = 0;
autoDrive = false;
scoreSaved = false;
taxiX = 5;
taxiY = 0;

createCity();
resetPassengers();
createTraffic();

for (int i = 0; i < 3; i++) replenishPassengers();
}

// Step note 87: The following code continues this part of the taxi game.
// Step note 88: The following code continues this part of the taxi game.
// -------------------- GAME ACTIONS --------------------

// Step note 89: The following code continues this part of the taxi game.
void collision() {
if (collisionLock > 0) return;

lives--;
points -= 5;
collisionLock = 25;
say("Traffic collision! -5 points and one life.");

if (lives <= 0) finishGame();
}

// Step note 90: The following code continues this part of the taxi game.
// Step note 91: The following code continues this part of the taxi game.
void checkCollision() {
for (int i = 0; i < CARS; i++) {
if (samePlace(carX[i], carY[i], taxiX, taxiY)) {
collision();
return;
}
}
}

// Step note 92: The following code continues this part of the taxi game.
void checkPickup() {
if (carried != -1) return;

for (int i = 0; i < PASSENGERS; i++) {
if (passengerActive[i] && passengerWaiting[i] &&
samePlace(pickupX[i], pickupY[i], taxiX, taxiY)) {
say("Passenger is here. Press SPACE to pick up.");
return;
}
}
}

// Step note 93: The following code continues this part of the taxi game.
// Step note 94: The following code continues this part of the taxi game.
void pickupPassenger() {
if (carried != -1) {
say("You already have a passenger.");
return;
}

for (int i = 0; i < PASSENGERS; i++) {
if (passengerActive[i] && passengerWaiting[i] &&
samePlace(pickupX[i], pickupY[i], taxiX, taxiY)) {
passengerWaiting[i] = 0;
passengerOnboard[i] = 1;
carried = i;
points += 5;
say("Passenger picked up. Drive to the green marker.");
return;
}
}

points -= 2;
say("There is no passenger on this tile. -2 points.");
}

// Step note 95: The following code continues this part of the taxi game.
void dropPassenger() {
if (carried == -1) {
say("You are not carrying a passenger.");
return;
}

// Step note 96: The following code continues this part of the taxi game.
// Step note 97: The following code continues this part of the taxi game.
int i = carried;
if (!samePlace(destinationX[i], destinationY[i], taxiX, taxiY)) {
points -= 3;
say("Wrong drop-off location. -3 points.");
return;
}

points += reward[i];
delivered++;
passengerActive[i] = 0;
passengerWaiting[i] = 0;
passengerOnboard[i] = 0;
carried = -1;

say("Passenger delivered! +" + to_string(reward[i]) + " points.");
if (points >= TARGET) finishGame();
}

// Step note 98: The following code continues this part of the taxi game.
void passengerAction() {
if (carried == -1) pickupPassenger();
else dropPassenger();
}

// Step note 99: The following code continues this part of the taxi game.
// Step note 100: The following code continues this part of the taxi game.
void moveTaxi(int direction) {
if (screen != PLAYING) return;
//added by muhammad abdullah 
// title :Taxi Movement, Traffic Management and Passenger Handling System

    // Step note 101: The following code continues this part of the taxi game.
int newX, newY;
nextPosition(taxiX, taxiY, direction, newX, newY);

if (!isRoad(newX, newY)) {
points--;
say("Buildings and boundaries block the taxi. -1 point.");
return;
}

taxiX = newX;
taxiY = newY;
checkCollision();
checkPickup();

if (carried != -1 &&
samePlace(destinationX[carried], destinationY[carried], taxiX, taxiY))
say("Destination reached. Press SPACE to deliver.");

if (points >= TARGET) finishGame();
}

// Step note 102: The following code continues this part of the taxi game.
// Step note 103: The following code continues this part of the taxi game.
void moveCar(int i) {
// Step note 104: The following code continues this part of the taxi game.
int newX, newY;
nextPosition(carX[i], carY[i], carDirection[i], newX, newY);

if (!isRoad(newX, newY)) {
if (carDirection[i] == LEFT_MOVE) carDirection[i] = RIGHT_MOVE;
else if (carDirection[i] == RIGHT_MOVE) carDirection[i] = LEFT_MOVE;
else if (carDirection[i] == UP) carDirection[i] = DOWN;
else carDirection[i] = UP;

nextPosition(carX[i], carY[i], carDirection[i], newX, newY);
}

if (isRoad(newX, newY)) {
carX[i] = newX;
carY[i] = newY;
}
}

// Step note 105: The following code continues this part of the taxi game.
// Step note 106: The following code continues this part of the taxi game.
void updateTraffic() {
trafficClock++;
if (trafficClock < 5) return;
trafficClock = 0;

for (int i = 0; i < CARS; i++) {
carDelay[i]++;
if (carDelay[i] >= 2) {
carDelay[i] = 0;
moveCar(i);
}
}
checkCollision();
}

// Step note 107: The following code continues this part of the taxi game.
void updatePassengers() {
passengerClock++;
if (passengerClock >= 30) {
passengerClock = 0;
replenishPassengers();
}

if (tick % 10 == 0) {
for (int i = 0; i < PASSENGERS; i++) {
if (passengerActive[i] && passengerWaiting[i]) {
patience[i]--;

if (patience[i] <= 0) {
passengerActive[i] = 0;
passengerWaiting[i] = 0;
missed++;
points -= 5;
say("A passenger left. -5 points.");
}
}
}
}
}


// Added By Ahmad
// Title: GAME UPDATE AND DRAWING FUNCTIONS

// Step note 108: The following code continues this part of the taxi game.
// Step note 109: The following code continues this part of the taxi game.
void updateGame() {
if (screen != PLAYING) return;

tick++;
if (tick >= 10) {
tick = 0;
timeLeft--;
if (timeLeft <= 0) {
timeLeft = 0;
finishGame();
return;
}
}

updateTraffic();
updatePassengers();

if (collisionLock > 0) collisionLock--;
if (messageClock > 0) messageClock--;

if (points >= TARGET || lives <= 0 || timeLeft <= 0) finishGame();
}

// Step note 110: The following code continues this part of the taxi game.
// -------------------- DRAWING --------------------

// Step note 111: The following code continues this part of the taxi game.
// Step note 112: The following code continues this part of the taxi game.
void drawRoad(int x, int y) {
DrawSquare(pixelX(x), pixelY(y), CELL, colors[WHITE]);
}

// Step note 113: The following code continues this part of the taxi game.
void drawTile(int x, int y) {
// Step note 114: The following code continues this part of the taxi game.
// Step note 115: The following code continues this part of the taxi game.
int sx = pixelX(x), sy = pixelY(y);

if (city[y][x] == ROAD) {
drawRoad(x, y);
}
else if (city[y][x] == BUILDING) {
DrawSquare(sx, sy, CELL, colors[BLACK]);
DrawRoundRect(sx + 3, sy + 3, 26, 26, colors[GRAY], 4);
}
else if (city[y][x] == PARK) {
DrawSquare(sx, sy, CELL, colors[DARK_SEA_GREEN]);
}
else if (city[y][x] == HOSPITAL) {
DrawSquare(sx, sy, CELL, colors[MISTY_ROSE]);
DrawSquare(sx + 12, sy + 5, 8, colors[RED]);
DrawSquare(sx + 5, sy + 12, 22, 8, colors[RED]);
}
else if (city[y][x] == STATION) {
DrawSquare(sx, sy, CELL, colors[LIGHT_SKY_BLUE]);
DrawRoundRect(sx + 5, sy + 6, 22, 20, colors[BLUE], 4);
}
}
//added by muhammad abdullah 
// title: game graphics rendering and visual display system


// Step note 116: The following code continues this part of the taxi game.
void drawCity() {
for (int y = 0; y < ROWS; y++)
for (int x = 0; x < COLS; x++)
drawTile(x, y);
}

// Step note 117: The following code continues this part of the taxi game.
// Step note 118: The following code continues this part of the taxi game.
void drawGrid() {
if (!gridVisible) return;

for (int i = 0; i <= ROWS; i++) {
DrawLine(LEFT, BOTTOM + i * CELL, LEFT + COLS * CELL,
BOTTOM + i * CELL, 1, colors[GRAY]);
DrawLine(LEFT + i * CELL, BOTTOM, LEFT + i * CELL,
BOTTOM + ROWS * CELL, 1, colors[GRAY]);
}
}

// Step note 119: The following code continues this part of the taxi game.
void drawPassengers() {
for (int i = 0; i < PASSENGERS; i++) {
if (passengerActive[i] && passengerWaiting[i]) {
DrawCircle(pixelX(pickupX[i]) + CELL / 2,
pixelY(pickupY[i]) + CELL / 2, 10, colors[ORANGE]);
}

if (passengerActive[i] && passengerOnboard[i]) {
// Step note 120: The following code continues this part of the taxi game.
int x = pixelX(destinationX[i]) + CELL / 2;
// Step note 121: The following code continues this part of the taxi game.
// Step note 122: The following code continues this part of the taxi game.
int y = pixelY(destinationY[i]) + CELL / 2;
DrawCircle(x, y, 12, colors[GREEN]);
DrawCircle(x, y, 7, colors[WHITE]);
}
}
}

// Step note 123: The following code continues this part of the taxi game.
void drawTraffic() {
for (int i = 0; i < CARS; i++) {
// Step note 124: The following code continues this part of the taxi game.
// Step note 125: The following code continues this part of the taxi game.
int color = RED;
if (carColor[i] == 1) color = BLUE;
if (carColor[i] == 2) color = ORANGE;

DrawRoundRect(pixelX(carX[i]) + 4, pixelY(carY[i]) + 6,
24, 20, colors[color], 5);
}
}
// Step note 126: The following code continues this part of the taxi game.
void drawTaxi() {


// Added By Ahmad
// Title: Game Interface and Display Functions


// Step note 127: The following code continues this part of the taxi game.
// Step note 128: The following code continues this part of the taxi game.
int color = YELLOW;
if (taxiChoice == 1) color = RED;
if (taxiChoice == 2) color = BLUE;

DrawRoundRect(pixelX(taxiX) + 3, pixelY(taxiY) + 4,
26, 24, colors[color], 6);
}

// Step note 129: The following code continues this part of the taxi game.
void drawPlaying() {
glClearColor(0.82, 0.88, 0.82, 1.0);
glClear(GL_COLOR_BUFFER_BIT);

drawCity();
drawGrid();
drawPassengers();
drawTraffic();
drawTaxi();

panel(700, 38, 290, 760, DARK_OLIVE_GREEN);
panel(710, 650, 270, 130, WHITE);
panel(710, 485, 270, 150, WHITE);
panel(710, 55, 270, 410, WHITE);

textAt(725, 740, "RUSH HOUR TAXI CITY", BLACK);
textAt(725, 700, "SCORE: " + to_string(points), BLUE);
textAt(725, 670, "LIVES: " + to_string(lives), RED);
textAt(725, 610, "TIME LEFT", BLACK);
textAt(725, 575, to_string(timeLeft) + " seconds", BLUE);
textAt(725, 445, "PASSENGER STATUS", BLACK);

if (carried == -1) {
textAt(725, 415, "No passenger onboard", BLACK);
textAt(725, 385, "Find an orange marker", BLACK);
}
else {
textAt(725, 415, "Passenger onboard", GREEN);
textAt(725, 385, "Destination: " +
to_string(destinationX[carried]) + "," +
to_string(destinationY[carried]), BLACK);
}

textAt(LEFT, 18, message, messageClock > 0 ? RED : BLACK);
glutSwapBuffers();
}

// Step note 130: The following code continues this part of the taxi game.
// Step note 131: The following code continues this part of the taxi game.
void drawTaxiPreview(int x, int y, int color) {
DrawRoundRect(x, y, 70, 34, colors[color], 7);
}

// Step note 132: The following code continues this part of the taxi game.
void drawMenu() {
glClearColor(0.12, 0.18, 0.16, 1.0);
glClear(GL_COLOR_BUFFER_BIT);

panel(170, 110, 680, 620, DARK_OLIVE_GREEN);
centered(510, 660, "RUSH HOUR TAXI CITY", WHITE);
panel(270, 485, 480, 85, WHITE);
centered(510, 535, "PLAYER NAME", BLACK);
centered(510, 500, typedName.empty() ? "Type your name..." : typedName, BLUE);

drawTaxiPreview(325, 365, YELLOW);
drawTaxiPreview(475, 365, RED);
drawTaxiPreview(625, 365, BLUE);
centered(360, 345, "YELLOW", WHITE);
centered(510, 345, "RED", WHITE);
centered(660, 345, "BLUE", WHITE);

button(360, 250, 300, 60, "START GAME", GREEN);
button(360, 170, 300, 55, "HOW TO PLAY", ORANGE);
glutSwapBuffers();
}

// Step note 133: The following code continues this part of the taxi game.
// Step note 134: The following code continues this part of the taxi game.
void drawHelp() {
glClearColor(0.12, 0.18, 0.16, 1.0);
glClear(GL_COLOR_BUFFER_BIT);

panel(120, 90, 780, 670, DARK_OLIVE_GREEN);
textAt(220, 630, "1. Enter your name and select a taxi.", WHITE);
textAt(220, 585, "2. Drive only on the white roads.", WHITE);
textAt(220, 540, "3. Orange circles are waiting passengers.", WHITE);
textAt(220, 495, "4. Stand on a passenger and press SPACE.", WHITE);
textAt(220, 450, "5. Reach the green destination marker.", WHITE);
textAt(220, 405, "6. Press SPACE again to deliver the passenger.", WHITE);
textAt(220, 360, "7. Avoid traffic cars and save your lives.", WHITE);
textAt(220, 315, "8. Waiting passengers leave when patience runs out.", WHITE);
textAt(220, 270, "9. Press G to show or hide the grid.", WHITE);
textAt(220, 225, "10. Reach 100 points before time runs out.", WHITE);
button(390, 130, 240, 55, "BACK TO MENU", GREEN);
glutSwapBuffers();
}

// Step note 135: The following code continues this part of the taxi game.
void drawResults() {
glClearColor(0.10, 0.12, 0.10, 1.0);
glClear(GL_COLOR_BUFFER_BIT);

panel(190, 100, 640, 650, DARK_OLIVE_GREEN);
centered(510, 680, points >= TARGET ? "YOU WIN!" : "SHIFT FINISHED", WHITE);
centered(510, 390, "TOP FIVE DRIVERS", YELLOW);

for (int i = 0; i < 5; i++) {
// Step note 136: The following code continues this part of the taxi game.
// Step note 137: The following code continues this part of the taxi game.
string line = to_string(i + 1) + ". ";
if (i < scoreCount)
line += scoreNames[i] + " - " + to_string(scorePoints[i]);
else
line += "---";
centered(510, 350 - i * 30, line, WHITE);
}

button(370, 125, 280, 55, "MAIN MENU", GREEN);
glutSwapBuffers();
}
// Added by muhammad Abdullah
// title:Game Screen Management, User Input and Keyboard Controls
// Step note 138: The following code continues this part of the taxi game.
void drawPaused() {
drawPlaying();
panel(300, 300, 420, 180, BLACK);
centered(510, 430, "GAME PAUSED", WHITE);
centered(510, 385, "Press P to continue", WHITE);
centered(510, 340, "Press H for instructions", WHITE);
glutSwapBuffers();
}

// Step note 139: The following code continues this part of the taxi game.
// Step note 140: The following code continues this part of the taxi game.
void display() {
if (screen == MENU) drawMenu();
else if (screen == PLAYING) drawPlaying();
else if (screen == PAUSED) drawPaused();
else if (screen == HELP) drawHelp();
else if (screen == RESULTS) drawResults();
}

// Step note 141: The following code continues this part of the taxi game.
// -------------------- INPUT --------------------

// Step note 142: The following code continues this part of the taxi game.
// Step note 143: The following code continues this part of the taxi game.
void startGame() {
playerName = typedName.empty() ? "Driver" : typedName;
resetGame();
screen = PLAYING;
say("Your shift has started. Find a passenger!");
}

// Step note 144: The following code continues this part of the taxi game.
void togglePause() {
if (screen == PLAYING) screen = PAUSED;
else if (screen == PAUSED) screen = PLAYING;
}

// Step note 145: The following code continues this part of the taxi game.
// Step note 146: The following code continues this part of the taxi game.
void keyboard(unsigned char key, int x, int y) {
if (key == 27) exit(0);

if (screen == MENU) {
if (key == 8 || key == 127) {
if (!typedName.empty()) typedName.pop_back();
}
else if (key >= 32 && key <= 126 && typedName.length() < 16) {
typedName += (char)key;
}
}
else if (screen == HELP) {
if (key == 13) screen = MENU;
}
else if (screen == RESULTS) {
if (key == 'r' || key == 'R') startGame();
}
else {
if (key == ' ') passengerAction();
if (key == 'p' || key == 'P') togglePause();
if (key == 'g' || key == 'G') gridVisible = !gridVisible;
if (key == 'h' || key == 'H') screen = HELP;
}

glutPostRedisplay();
}


// Added By Ahmad
// Title: Game Controls, User Input and Timer Management.


// Step note 147: The following code continues this part of the taxi game.
void specialKeys(int key, int x, int y) {
if (screen != PLAYING) return;

if (key == GLUT_KEY_UP) moveTaxi(UP);
else if (key == GLUT_KEY_DOWN) moveTaxi(DOWN);
else if (key == GLUT_KEY_LEFT) moveTaxi(LEFT_MOVE);
else if (key == GLUT_KEY_RIGHT) moveTaxi(RIGHT_MOVE);

glutPostRedisplay();
}

// Step note 148: The following code continues this part of the taxi game.
// Step note 149: The following code continues this part of the taxi game.
void menuClick(int x, int y) {
// Step note 150: The following code continues this part of the taxi game.
int drawY = HEIGHT - y;

if (drawY >= 350 && drawY <= 410) {
if (x >= 300 && x <= 425) taxiChoice = 0;
else if (x >= 450 && x <= 575) taxiChoice = 1;
else if (x >= 600 && x <= 725) taxiChoice = 2;
}

if (drawY >= 250 && drawY <= 310 && x >= 360 && x <= 660)
startGame();

if (drawY >= 170 && drawY <= 225 && x >= 360 && x <= 660)
screen = HELP;
}

// Step note 151: The following code continues this part of the taxi game.
// Step note 152: The following code continues this part of the taxi game.
void mouseClick(int buttonCode, int state, int x, int y) {
if (buttonCode != GLUT_LEFT_BUTTON || state != GLUT_DOWN) return;

if (screen == MENU) menuClick(x, y);
else if (screen == RESULTS) {
// Step note 153: The following code continues this part of the taxi game.
int drawY = HEIGHT - y;
if (drawY >= 125 && drawY <= 180 && x >= 370 && x <= 650) {
screen = MENU;
typedName = playerName;
}
}
else if (screen == HELP) screen = MENU;

glutPostRedisplay();
}

// Step note 154: The following code continues this part of the taxi game.
// Step note 155: The following code continues this part of the taxi game.
void timer(int value) {
updateGame();
glutPostRedisplay();
glutTimerFunc(100, timer, 0);
}
// added by muhammad abbdullah
//title:Game Initialization, Graphics Setup and Main Program Execution
// Step note 156: The following code continues this part of the taxi game.
void setCanvas(int width, int height) {
glMatrixMode(GL_PROJECTION);
glLoadIdentity();
glOrtho(0, width, 0, height, -1, 1);
glMatrixMode(GL_MODELVIEW);
glLoadIdentity();
}

// Step note 157: The following code continues this part of the taxi game.
// Step note 158: The following code continues this part of the taxi game.
void initialize() {
createCity();
resetPassengers();
taxiX = 5;
taxiY = 0;
taxiChoice = 0;
points = 0;
lives = 3;
timeLeft = SHIFT_TIME;
screen = MENU;
}

// Step note 159: The following code continues this part of the taxi game.
int main(int argc, char *argv[]) {
glutInit(&argc, argv);
InitRandomizer();
glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
glutInitWindowPosition(50, 50);
glutInitWindowSize(WIDTH, HEIGHT);
glutCreateWindow("Rush Hour Taxi City");

setCanvas(WIDTH, HEIGHT);
initialize();

glutDisplayFunc(display);
glutKeyboardFunc(keyboard);
glutSpecialFunc(specialKeys);
glutMouseFunc(mouseClick);
glutTimerFunc(100, timer, 0);
glutMainLoop();

return 0;
}





    
