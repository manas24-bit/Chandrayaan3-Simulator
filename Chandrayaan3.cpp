#include <iostream>
#include <windows.h>
#include <cmath>
#include <vector>
#include <ctime>

using namespace std;

// Windows Console Graphics using Windows API
HANDLE hConsole;
COORD coord;
const int WIDTH = 120;
const int HEIGHT = 35;

void gotoxy(int x, int y) {
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(hConsole, coord);
}

void setColor(int color) {
    SetConsoleTextAttribute(hConsole, color);
}

void drawPixel(int x, int y, char ch, int color) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        gotoxy(x, y);
        setColor(color);
        cout << ch;
    }
}

void drawLine(int x1, int y1, int x2, int y2, char ch, int color) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;
    int err = dx - dy;

    int x = x1, y = y1;
    while (true) {
        drawPixel(x, y, ch, color);
        if (x == x2 && y == y2) break;
        int e2 = 2 * err;
        if (e2 > -dy) {
            err -= dy;
            x += sx;
        }
        if (e2 < dx) {
            err += dx;
            y += sy;
        }
    }
}

void drawStars() {
    srand(42); // Fixed seed for consistent stars
    setColor(15); // White
    for (int i = 0; i < 80; i++) {
        int x = rand() % WIDTH;
        int y = rand() % (HEIGHT - 5);
        char starChar = (rand() % 3 == 0) ? '*' : '.';
        int starColor = (rand() % 2 == 0) ? 15 : 7; // White or gray
        drawPixel(x, y, starChar, starColor);
    }
}

void drawEarth(int x, int y) {
    // Draw small Earth at bottom corner
    setColor(11); // Light cyan for Earth
    drawPixel(x, y, 'O', 11);
    drawPixel(x-1, y, '(', 9);
    drawPixel(x+1, y, ')', 9);
    setColor(10); // Green continents
    drawPixel(x, y, 'o', 10);
}

void drawRocket(int startY, int color) {
    // Rocket nose cone (silver/white)
    setColor(15);
    drawLine(60, startY, 55, startY + 4, '/', 15);
    drawLine(60, startY, 65, startY + 4, '\\', 15);
    drawLine(55, startY + 4, 65, startY + 4, '_', 15);
    drawPixel(60, startY + 1, '^', 15);
    drawPixel(59, startY + 2, '/', 7);
    drawPixel(61, startY + 2, '\\', 7);

    // Upper rocket body with ISRO text (white section)
    setColor(15);
    for (int i = 4; i <= 8; i++) {
        drawLine(56, startY + i, 56, startY + i, '|', 8);
        drawLine(64, startY + i, 64, startY + i, '|', 8);
        for (int j = 57; j < 64; j++) {
            drawPixel(j, startY + i, 219, 15); // Solid block - white
        }
    }
    
    // "ISRO" text in blue on white background
    setColor(9);
    gotoxy(58, startY + 6);
    cout << "ISRO";

    // Orange fuel tank section
    setColor(12); // Red/Orange for fuel tank
    for (int i = 9; i <= 18; i++) {
        drawLine(56, startY + i, 56, startY + i, '|', 8);
        drawLine(64, startY + i, 64, startY + i, '|', 8);
        for (int j = 57; j < 64; j++) {
            drawPixel(j, startY + i, 219, 12); // Orange section
        }
    }

    // "CHANDRAYAAN-3" text vertically in white on orange
    setColor(15);
    string chandrayaan = "CHANDRAYAAN-3";
    for (int i = 0; i < chandrayaan.length() && i < 10; i++) {
        gotoxy(60, startY + 9 + i);
        cout << chandrayaan[i];
    }

    // Booster stripes (white bands)
    setColor(15);
    for (int j = 57; j < 64; j++) {
        drawPixel(j, startY + 12, 176, 15);
        drawPixel(j, startY + 16, 176, 15);
    }

    // Rocket fins (metallic gray)
    setColor(8);
    drawLine(56, startY + 16, 48, startY + 23, '/', 8);
    drawLine(64, startY + 16, 72, startY + 23, '\\', 8);
    
    // Fill fins
    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < i; j++) {
            drawPixel(48 + j, startY + 23 - i, 177, 8);
            drawPixel(72 - j, startY + 23 - i, 177, 8);
        }
    }

    // Rocket fire/exhaust (animated flame colors)
    int fireY = startY + 19;
    // Bright yellow/white core
    setColor(14);
    for (int j = 58; j < 63; j++) {
        drawPixel(j, fireY, '^', 14);
    }
    
    // Orange flame
    setColor(12);
    for (int j = 57; j < 64; j++) {
        drawPixel(j, fireY + 1, 'v', 12);
    }
    
    // Red outer flame
    setColor(4);
    for (int j = 56; j < 65; j++) {
        drawPixel(j, fireY + 2, 'v', 4);
    }
    
    // Smoke/exhaust trail
    setColor(8);
    for (int i = 3; i < 6; i++) {
        int smokeWidth = 3 + i;
        for (int j = -smokeWidth/2; j <= smokeWidth/2; j++) {
            drawPixel(60 + j, fireY + i, '.', 8);
        }
    }
}

void drawIndianFlag(int x, int y) {
    // Flag pole
    setColor(8);
    for (int i = 0; i < 8; i++) {
        drawPixel(x, y + i, '|', 8);
    }

    // Saffron band
    setColor(12); // Light red/saffron
    for (int i = 0; i < 2; i++) {
        for (int j = 1; j < 8; j++) {
            drawPixel(x + j, y + i, 219, 12);
        }
    }

    // White band with Ashoka Chakra
    setColor(15);
    for (int i = 2; i < 4; i++) {
        for (int j = 1; j < 8; j++) {
            drawPixel(x + j, y + i, 219, 15);
        }
    }
    // Chakra in blue
    setColor(9);
    drawPixel(x + 4, y + 3, '*', 9);

    // Green band
    setColor(10);
    for (int i = 4; i < 6; i++) {
        for (int j = 1; j < 8; j++) {
            drawPixel(x + j, y + i, 219, 10);
        }
    }
}

void drawLander(int x, int y, int color) {
    // Main body (golden/yellow for thermal protection)
    setColor(14);
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 18; j++) {
            drawPixel(x + j, y + i, 219, 14); // Yellow/gold body
        }
    }
    
    // Outline
    setColor(8);
    drawLine(x, y, x + 17, y, '=', 8);
    drawLine(x, y, x, y + 9, '|', 8);
    drawLine(x + 17, y, x + 17, y + 9, '|', 8);
    drawLine(x, y + 9, x + 17, y + 9, '=', 8);

    // Windows (blue reflecting)
    setColor(11);
    drawPixel(x + 5, y + 3, 'O', 11);
    drawPixel(x + 12, y + 3, 'O', 11);
    
    // Equipment panels
    setColor(7);
    for (int i = 5; i < 8; i++) {
        for (int j = 3; j < 7; j++) {
            drawPixel(x + j, y + i, 177, 7);
        }
        for (int j = 11; j < 15; j++) {
            drawPixel(x + j, y + i, 177, 7);
        }
    }

    // Landing legs (silver/gray)
    setColor(8);
    drawLine(x + 3, y + 9, x - 3, y + 16, '/', 8);
    drawLine(x + 14, y + 9, x + 20, y + 16, '\\', 8);
    
    // Landing pads
    setColor(7);
    drawLine(x - 5, y + 16, x - 1, y + 16, '=', 7);
    drawLine(x + 19, y + 16, x + 23, y + 16, '=', 7);

    // Solar panels (blue-black)
    setColor(9);
    for (int i = 0; i < 4; i++) {
        for (int j = -6; j < 0; j++) {
            drawPixel(x + j, y + 2 + i, 177, 9);
        }
        for (int j = 18; j < 24; j++) {
            drawPixel(x + j, y + 2 + i, 177, 9);
        }
    }

    // Antenna (silver)
    setColor(15);
    for (int i = 0; i < 6; i++) {
        drawPixel(x + 8, y - 1 - i, '|', 15);
    }
    drawPixel(x + 8, y - 7, '+', 15);
    drawLine(x + 6, y - 6, x + 10, y - 6, '-', 15);

    // ISRO logo indication
    setColor(9);
    gotoxy(x + 7, y + 2);
    cout << "IS";
}

void drawRover(int x, int y, int color) {
    // Main body (silver/gray chassis)
    setColor(7);
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 24; j++) {
            drawPixel(x + j, y + i, 219, 7); // Gray body
        }
    }
    
    // Body outline
    setColor(8);
    drawLine(x, y, x + 23, y, '=', 8);
    drawLine(x, y, x, y + 7, '|', 8);
    drawLine(x + 23, y, x + 23, y + 7, '|', 8);
    drawLine(x, y + 7, x + 23, y + 7, '=', 8);

    // Solar panel on top (blue)
    setColor(9);
    for (int i = -6; i < -1; i++) {
        for (int j = 2; j < 22; j++) {
            drawPixel(x + j, y + i, 177, 9);
        }
    }
    
    // Solar panel frame
    setColor(15);
    drawLine(x + 2, y - 1, x + 21, y - 1, '=', 15);
    drawLine(x + 2, y - 6, x + 21, y - 6, '=', 15);
    drawLine(x + 2, y - 6, x + 2, y - 1, '|', 15);
    drawLine(x + 21, y - 6, x + 21, y - 1, '|', 15);

    // Wheels (large black with yellow rims)
    setColor(14);
    drawPixel(x + 4, y + 8, '(', 14);
    drawPixel(x + 6, y + 8, ')', 14);
    drawPixel(x + 5, y + 8, 'O', 0);
    
    drawPixel(x + 11, y + 8, '(', 14);
    drawPixel(x + 13, y + 8, ')', 14);
    drawPixel(x + 12, y + 8, 'O', 0);
    
    drawPixel(x + 18, y + 8, '(', 14);
    drawPixel(x + 20, y + 8, ')', 14);
    drawPixel(x + 19, y + 8, 'O', 0);

    // Wheel base/suspension
    setColor(8);
    for (int i = 0; i < 24; i++) {
        drawPixel(x + i, y + 7, '=', 8);
    }

    // Camera and sensors (cyan/blue)
    setColor(11);
    drawPixel(x + 12, y + 3, '*', 11);
    drawPixel(x + 8, y + 4, 'o', 11);
    drawPixel(x + 16, y + 4, 'o', 11);

    // Equipment bays
    setColor(15);
    for (int i = 2; i < 6; i++) {
        for (int j = 4; j < 8; j++) {
            drawPixel(x + j, y + i, 176, 8);
        }
        for (int j = 16; j < 20; j++) {
            drawPixel(x + j, y + i, 176, 8);
        }
    }

    // Indian flag on rover
    drawIndianFlag(x + 10, y - 14);

    // "PRAGYAN" label
    setColor(14);
    gotoxy(x + 8, y + 1);
    cout << "PRAGYAN";
}

void drawMoonSurface() {
    // Moon surface (gray/white)
    setColor(7);
    for (int i = 0; i < WIDTH; i++) {
        drawPixel(i, HEIGHT - 1, 219, 7);
        drawPixel(i, HEIGHT - 2, 178, 7);
    }
    
    // Craters on moon surface
    setColor(8);
    // Crater 1
    drawPixel(15, HEIGHT - 2, '(', 8);
    drawPixel(16, HEIGHT - 2, '_', 8);
    drawPixel(17, HEIGHT - 2, ')', 8);
    
    // Crater 2
    drawPixel(35, HEIGHT - 2, '(', 8);
    drawPixel(36, HEIGHT - 2, '_', 8);
    drawPixel(37, HEIGHT - 2, ')', 8);
    drawPixel(38, HEIGHT - 2, '_', 8);
    drawPixel(39, HEIGHT - 2, ')', 8);
    
    // Crater 3
    drawPixel(70, HEIGHT - 3, '(', 8);
    drawPixel(71, HEIGHT - 3, '_', 8);
    drawPixel(72, HEIGHT - 3, ')', 8);
    
    // Crater 4
    drawPixel(95, HEIGHT - 2, '(', 8);
    drawPixel(96, HEIGHT - 2, '_', 8);
    drawPixel(97, HEIGHT - 2, ')', 8);
    
    // Small rocks and details
    setColor(8);
    drawPixel(25, HEIGHT - 2, '^', 8);
    drawPixel(50, HEIGHT - 2, '^', 8);
    drawPixel(60, HEIGHT - 2, '*', 8);
    drawPixel(85, HEIGHT - 2, '^', 8);
}

void clearScreen() {
    system("cls");
}

void setBlackBackground() {
    system("color 0F"); // Black background, white text
}

void animateRocket() {
    setBlackBackground();
    clearScreen();
    
    gotoxy(40, 2);
    setColor(14);
    cout << "===== ROCKET LAUNCH SEQUENCE =====";
    
    gotoxy(35, 4);
    setColor(15);
    cout << "Launching from Satish Dhawan Space Centre";
    
    for (int frame = 0; frame < 22; frame++) {
        clearScreen();
        
        // Draw stars background
        drawStars();
        
        // Draw Earth at bottom left
        drawEarth(10, HEIGHT - 3);
        
        // Launch pad
        if (frame < 5) {
            setColor(8);
            for (int i = 0; i < 30; i++) {
                drawPixel(45 + i, HEIGHT - 1, '=', 8);
            }
            setColor(7);
            drawPixel(55, HEIGHT - 2, '|', 7);
            drawPixel(56, HEIGHT - 2, '|', 7);
            drawPixel(57, HEIGHT - 2, '|', 7);
            drawPixel(63, HEIGHT - 2, '|', 7);
            drawPixel(64, HEIGHT - 2, '|', 7);
            drawPixel(65, HEIGHT - 2, '|', 7);
        }
        
        // Draw rocket moving upward
        int rocketY = HEIGHT - 25 - frame;
        drawRocket(rocketY, 12);
        
        // Status text
        gotoxy(35, HEIGHT - 5);
        setColor(14);
        if (frame < 5) {
            cout << "Status: T-" << (5 - frame) << " seconds to liftoff...";
        } else if (frame < 10) {
            cout << "Status: Liftoff! Main engines firing!  ";
        } else if (frame < 15) {
            cout << "Status: Ascending through atmosphere... ";
        } else {
            cout << "Status: Entering space trajectory!     ";
        }
        
        gotoxy(0, HEIGHT - 1);
        Sleep(300);
    }
    
    gotoxy(30, HEIGHT - 3);
    setColor(10);
    cout << "ROCKET SUCCESSFULLY LAUNCHED INTO ORBIT!";
    Sleep(2500);
}

void showLander() {
    setBlackBackground();
    clearScreen();
    
    gotoxy(35, 2);
    setColor(14);
    cout << "===== VIKRAM LANDER DESCENT =====";
    
    gotoxy(30, 4);
    setColor(15);
    cout << "Landing near South Pole of the Moon";
    
    for (int frame = 0; frame < 12; frame++) {
        clearScreen();
        
        // Space background
        drawStars();
        drawMoonSurface();
        
        // Lander descending
        int landerY = 6 + frame;
        drawLander(50, landerY, 14);
        
        // Thrust indicators
        if (frame > 5) {
            setColor(12);
            drawPixel(53, landerY + 17, 'v', 12);
            drawPixel(64, landerY + 17, 'v', 12);
            setColor(14);
            drawPixel(53, landerY + 18, '.', 14);
            drawPixel(64, landerY + 18, '.', 14);
        }
        
        // Status
        gotoxy(25, HEIGHT - 6);
        setColor(11);
        if (frame < 4) {
            cout << "Altitude: " << (10000 - frame * 1000) << " meters   ";
        } else if (frame < 8) {
            cout << "Altitude: " << (6000 - (frame - 4) * 1000) << " meters | Thrusters active";
        } else {
            cout << "Altitude: " << (2000 - (frame - 8) * 500) << " meters | Final approach  ";
        }
        
        Sleep(400);
    }
    
    gotoxy(30, HEIGHT - 4);
    setColor(10);
    cout << "VIKRAM LANDER TOUCHDOWN SUCCESSFUL!";
    gotoxy(30, HEIGHT - 3);
    setColor(15);
    cout << "Location: 69.37 S, 32.35 E";
    Sleep(3000);
}

void showRover() {
    setBlackBackground();
    clearScreen();
    
    gotoxy(35, 2);
    setColor(14);
    cout << "===== PRAGYAN ROVER DEPLOYMENT =====";
    
    gotoxy(30, 4);
    setColor(15);
    cout << "Rover exploring the lunar surface";
    
    for (int frame = 0; frame < 18; frame++) {
        clearScreen();
        
        // Space background
        drawStars();
        drawMoonSurface();
        
        // Rover moving across surface
        int roverX = 20 + frame * 3;
        drawRover(roverX, HEIGHT - 12, 7);
        
        // Lander in background
        drawLander(15, HEIGHT - 18, 14);
        
        // Track marks
        setColor(8);
        for (int i = 0; i < frame * 3; i++) {
            if (i % 3 == 0) {
                drawPixel(20 + i, HEIGHT - 3, '.', 8);
            }
        }
        
        // Status
        gotoxy(20, HEIGHT - 6);
        setColor(11);
        cout << "Distance traveled: " << (frame * 5) << " meters | Speed: 1 cm/sec";
        
        gotoxy(20, HEIGHT - 5);
        setColor(10);
        if (frame < 6) {
            cout << "Status: Analyzing surface composition...    ";
        } else if (frame < 12) {
            cout << "Status: Capturing images and data...        ";
        } else {
            cout << "Status: Transmitting data to Earth...       ";
        }
        
        Sleep(350);
    }
    
    gotoxy(25, HEIGHT - 4);
    setColor(10);
    cout << "PRAGYAN ROVER MISSION SUCCESSFUL!";
    gotoxy(25, HEIGHT - 3);
    setColor(15);
    cout << "Scientific data transmitted to ISRO";
    Sleep(3000);
}

void menu() {
    bool running = true;
    
    while (running) {
        setBlackBackground();
        clearScreen();
        
        // Draw decorative stars in menu
        for (int i = 0; i < 30; i++) {
            int x = rand() % WIDTH;
            int y = rand() % HEIGHT;
            drawPixel(x, y, '.', 8);
        }
        
        setColor(14);
        gotoxy(30, 5);
        cout << "============================================";
        gotoxy(30, 6);
        setColor(15);
        cout << "   CHANDRAYAAN-3 MISSION SIMULATOR 2023";
        gotoxy(30, 7);
        setColor(14);
        cout << "============================================";
        
        setColor(9);
        gotoxy(35, 10);
        cout << "Indian Space Research Organisation";
        
        setColor(12);
        gotoxy(40, 13);
        cout << "1. LAUNCH ROCKET (LVM3)";
        
        setColor(14);
        gotoxy(40, 15);
        cout << "2. VIKRAM LANDER DESCENT";
        
        setColor(10);
        gotoxy(40, 17);
        cout << "3. PRAGYAN ROVER DEPLOYMENT";
        
        setColor(11);
        gotoxy(40, 19);
        cout << "4. COMPLETE MISSION SEQUENCE";
        
        setColor(15);
        gotoxy(40, 22);
        cout << "5. EXIT SIMULATOR";
        
        gotoxy(35, 26);
        setColor(15);
        cout << "Enter your choice (1-5): ";
        
        char choice;
        cin >> choice;
        
        switch (choice) {
            case '1':
                animateRocket();
                break;
            case '2':
                showLander();
                break;
            case '3':
                showRover();
                break;
            case '4':
                animateRocket();
                Sleep(1000);
                showLander();
                Sleep(1000);
                showRover();
                break;
            case '5':
                running = false;
                break;
            default:
                gotoxy(30, 28);
                setColor(12);
                cout << "Invalid choice! Press Enter to continue...";
                cin.ignore();
                cin.get();
        }
    }
}

int main() {
    hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    
    // Hide cursor
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(hConsole, &info);
    
    // Set console size
    system("mode con: cols=120 lines=35");
    
    menu();
    
    clearScreen();
    setColor(10);
    gotoxy(25, 15);
    cout << "Thank you for using Chandrayaan-3 Mission Simulator!";
    gotoxy(30, 17);
    setColor(15);
    cout << "Jai Hind! Jai Vigyan!";
    gotoxy(0, 30);
    
    Sleep(2000);
    return 0;
}