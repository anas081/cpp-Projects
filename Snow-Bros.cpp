#include <cmath>
#include <conio.h>
#include <iostream>
#include <string>
#include <time.h>
#include <windows.h>

using namespace std;


// SCREEN AND GAME CONSTANTS


// Screen dimensions
const int SCREEN_WIDTH = 120;
const int SCREEN_HEIGHT = 37;

// Maximum game entities
const int MAX_ENEMIES = 10;
const int MAX_SNOWBALLS = 50;

// Character representations
const char CHAR_PLAYER = 'P';
const char CHAR_ENEMY = 'E';
const char CHAR_BOSS = 'B';
const char CHAR_SNOWBALL = 'o';
const char CHAR_WALL = '|';
const char CHAR_PLATFORM = '=';
const char CHAR_EMPTY = ' ';
const char CHAR_PASS_PLATFORM = '_';

// Game speed constants
const int GRAVITY_DELAY = 2;           // Controls falling speed
const int ENEMY_MOVE_DELAY = 3;        // Controls enemy movement speed
const int BOSS_MOVE_DELAY = 3;         // Controls boss movement speed
const int SNOWBALL_SPEED = 2;          // Snowball travel speed

// Keyboard key codes
#define KEY_UP 72
#define KEY_DOWN 80
#define KEY_LEFT 75
#define KEY_RIGHT 77
#define KEY_SPACE 32

// ENUMERATIONS


// Types of enemies in the game
enum EnemyType 
{ 
    NORMAL,    // Regular enemy
    BOSS       // Boss enemy (harder to defeat)
};


// STRUCTURES (DATA TYPES)


// Map structure - represents the game level
struct Map 
{
    char grid[SCREEN_HEIGHT][SCREEN_WIDTH];    // 2D grid for level layout
    int level;                                  // Current level number
};

// Snowball structure - projectile thrown by player
struct Snowball 
{
    float x, y;        // Position coordinates
    int dir;           // Direction (-1 for left, 1 for right)
    bool active;       // Whether snowball is currently in play
};

// Enemy structure - represents game enemies
struct Enemy 
{
    float x, y;              // Current position
    float fy;                // Floor y-coordinate
    int dir;                 // Movement direction
    int freezeLevel;         // How many times enemy has been hit (0-3)
    int patrolDir;           // Patrol direction for movement
    int moveTimer;           // Timer for movement speed control
    int verticalDir;         // Vertical movement direction
    bool active;             // Whether enemy is alive
    bool isFrozen;           // Whether enemy is completely frozen
    EnemyType type;          // NORMAL or BOSS
    int hp;                  // Health points (mainly for boss)
    int jumpTimer;           // Timer for jump behavior
};

// Player structure - represents the game player
struct Player 
{
    float x, y;              // Current position
    float fy;                // Floor y-coordinate
    float velocityY;         // Vertical velocity (for jumping/falling)
    int lives;               // Number of lives remaining
    int score;               // Player's current score
    int facing;              // Direction player is facing (-1 or 1)
    bool onGround;           // Whether player is standing on ground
    int gravityTimer;        // Timer for gravity application
};

// Game structure - main game state container
struct Game 
{
    Map map;                                         // Current level map
    Player player;                                   // Player data
    Enemy enemies[MAX_ENEMIES];                      // Array of enemies
    int enemyCount;                                  // Number of active enemies
    Snowball snowballs[MAX_SNOWBALLS];              // Array of snowballs
    int snowballCount;                              // Number of active snowballs
    bool running;                                    // Whether game is running
    bool win;                                        // Whether player won
    char buffer[SCREEN_HEIGHT][SCREEN_WIDTH];       // Screen buffer for drawing
    int difficulty;                                  // Current difficulty level
};

// ========================================
// FUNCTION DECLARATIONS
// ========================================

// Console manipulation functions
void gotoxy(int x, int y);
void hideCursor();
void setConsoleColor(int color);

// Menu and UI functions
void printLogo();
void mainMenuLogo();
string mainMenu();
void instructions();
void instructionsLogo();
void gameOver(int score);
void winGame(int score);
void nextLevel(int level, int score);
void pauseGame();
void pauseLogo();
void erasePauseLogo();
void printMainMaze();
void printInfo(Player &p, Map &m, Enemy enemies[], int enemyCount, bool bossActive, int snowballCount);

// Map functions
void clearMap(Map &map);
void initMap(Map &map);
void loadLevel(Map &map, int lvl);
bool isSolid(Map &map, int x, int y);
bool isJumpablePlatform(Map &map, int x, int y);
char getMapChar(Map &map, int x, int y);

// Snowball functions
Snowball createSnowball(int startX, int startY, int direction);
void updateSnowball(Snowball &s, Map &map);

// Enemy functions
Enemy createEnemy(int startX, int startY, EnemyType t);
void hitEnemy(Enemy &e, Player &p);
void updateEnemy(Enemy &e, Map &map, Player &p, int difficulty);

// Player functions
Player createPlayer(int startX, int startY);
void jumpPlayer(Player &p);
void updatePlayer(Player &p, Map &map);
void movePlayerX(Player &p, float dx, Map &map);

// Game management functions
void initGame(Game &game);
void spawnEnemies(Game &game);
void handleInput(Game &game);
void updateGame(Game &game);
void drawGame(Game &game);
void runGame(Game &game);
void resetGame(Game &game);

// Rendering functions
void printPlayer(int x, int y);
void printEnemy(int x, int y, int freezeLevel, int enemyNum);
void printBoss(int x, int y);


// CONSOLE UTILITY FUNCTIONS


// Move cursor to specific position on screen
void gotoxy(int x, int y) 
{
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

// Hide the blinking cursor
void hideCursor() 
{
    CONSOLE_CURSOR_INFO cursorInfo;
    cursorInfo.dwSize = 1;
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
}

// Set text color in console
void setConsoleColor(int color) 
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}


// LOGO AND MENU DISPLAY FUNCTIONS


// Print the main "SNOW BROS" logo
void printLogo() 
{
    setConsoleColor(11);    // Cyan color
    cout << endl;
    cout << "                          _____ _   _  _____          __  ____  _____   ____   _____ " << endl;
    cout << "                         / ____| \\ | |/ _ \\ \\        / / |  _ \\|  __ \\ / __ \\ / ____|" << endl;
    cout << "                        | (___ |  \\| | | | \\ \\  /\\  / /  | |_) | |__) | |  | | (___  " << endl;
    cout << "                         \\___ \\| . ` | | | |\\ \\/  \\/ /   |  _ <|  _  /| |  | |\\___ \\ " << endl;
    cout << "                         ____) | |\\  | |_| | \\  /\\  /    | |_) | | \\ \\| |__| |____) |" << endl;
    cout << "                        |_____/|_| \\_|\\___/   \\/  \\/     |____/|_|  \\_\\\\____/|_____/ " << endl;
    cout << endl;
}

// Display main menu header with logo
void mainMenuLogo() 
{
    system("cls");
    printLogo();
    setConsoleColor(10);    // Light green color
    cout << endl;
    cout << "                             __  __    _    ___ _   _   __  __ _____ _   _ _   _ " << endl;
    cout << "                            |  \\/  |  / \\  |_ _| \\ | | |  \\/  | ____| \\ | | | | |" << endl;
    cout << "                            | |\\/| | / _ \\  | ||  \\| | | |\\/| |  _| |  \\| | | | |" << endl;
    cout << "                            | |  | |/ ___ \\ | || |\\  | | |  | | |___| |\\  | |_| |" << endl;
    cout << "                            |_|  |_/_/   \\_\\___|_| \\_| |_|  |_|_____|_| \\_|\\___/ " << endl;
    cout << endl;
}

// Display main menu and get user choice
string mainMenu() 
{
    mainMenuLogo();
    string option;
    cout << endl;
    setConsoleColor(14);    // Yellow color
    cout << "                                      ============================================" << endl;
    cout << "                                      |                                          |" << endl;
    cout << "                                      |          1. Start Game                   |" << endl;
    cout << "                                      |                                          |" << endl;
    cout << "                                      |          2. Instructions                 |" << endl;
    cout << "                                      |                                          |" << endl;
    cout << "                                      |          3. Exit                         |" << endl;
    cout << "                                      |                                          |" << endl;
    cout << "                                      ============================================" << endl;
    cout << endl;
    setConsoleColor(11);    // Cyan color
    cout << "                                                Enter your option: ";
    setConsoleColor(15);    // White color
    cin >> option;
    return option;
}

// Display instructions header logo
void instructionsLogo() 
{
    setConsoleColor(11);    // Cyan color
    cout << endl;
    cout << "                        ___ _   _ ____ _____ ____  _   _  ____ _____ ___ ___  _   _ ____  " << endl;
    cout << "                       |_ _| \\ | / ___|_   _|  _ \\| | | |/ ___|_   _|_ _/ _ \\| \\ | / ___| " << endl;
    cout << "                        | ||  \\| \\___ \\ | | | |_) | | | | |     | |  | | | | |  \\| \\___ \\ " << endl;
    cout << "                        | || |\\  |___) || | |  _ <| |_| | |___  | |  | | |_| | |\\  |___) |" << endl;
    cout << "                       |___|_| \\_|____/ |_| |_| \\_\\\\___/ \\____| |_| |___\\___/|_| \\_|____/ " << endl;
    cout << endl;
}

// Display game instructions
void instructions() 
{
    printLogo();
    instructionsLogo();
    setConsoleColor(14);    // Yellow color
    cout << endl;
    cout << "                                 ================================================" << endl;
    cout << "                                 |                                              |" << endl;
    cout << "                                 |   1. Use Arrow Keys to move the player       |" << endl;
    cout << "                                 |                                              |" << endl;
    cout << "                                 |   2. Press SPACE to throw snowballs          |" << endl;
    cout << "                                 |                                              |" << endl;
    cout << "                                 |   3. Freeze enemies 3 times to defeat them   |" << endl;
    cout << "                                 |                                              |" << endl;
    cout << "                                 |   4. Avoid touching enemies - lose a life!   |" << endl;
    cout << "                                 |                                              |" << endl;
    cout << "                                 |   5. Complete 3 levels + defeat the BOSS!    |" << endl;
    cout << "                                 |                                              |" << endl;
    cout << "                                 |   6. Press ESC to pause/resume game          |" << endl;
    cout << "                                 |                                              |" << endl;
    cout << "                                 |   7. Enemies get faster each level!          |" << endl;
    cout << "                                 |                                              |" << endl;
    cout << "                                 |   8. Boss chases you and jumps aggressively! |" << endl;
    cout << "                                 |                                              |" << endl;
    cout << "                                 ================================================" << endl;
    cout << endl;
    setConsoleColor(10);    // Light green color
    cout << "                                        Press any key to return to menu...";
}

// Handle pause game functionality
void pauseGame() 
{
    // Display pause menu
    pauseLogo();
    
    // Wait for ESC key to be released
    while (GetAsyncKeyState(VK_ESCAPE)) 
    {
        Sleep(10);
    }
    
    // Wait for ESC key to be pressed again to resume
    while (true) 
    {
        Sleep(10);
        if (GetAsyncKeyState(VK_ESCAPE)) 
        {
            // Wait for key release
            while (GetAsyncKeyState(VK_ESCAPE)) 
            {
                Sleep(10);
            }
            break;
        }
    }
    
    // Erase pause menu from screen
    erasePauseLogo();
}

// Display pause menu overlay
void pauseLogo() 
{
    gotoxy(48, 18);
    setConsoleColor(14);    // Yellow color
    cout << "========================";
    gotoxy(48, 19);
    cout << "|                      |";
    gotoxy(48, 20);
    cout << "|    GAME PAUSED       |";
    gotoxy(48, 21);
    cout << "|                      |";
    gotoxy(48, 22);
    cout << "| Press ESC to Resume  |";
    gotoxy(48, 23);
    cout << "|                      |";
    gotoxy(48, 24);
    cout << "========================";
}

// Clear pause menu from screen
void erasePauseLogo() 
{
    for (int i = 18; i <= 24; i++) 
    {
        gotoxy(48, i);
        cout << "                        ";
    }
}

// Display game over screen with final score
void gameOver(int score) 
{
    system("cls");
    printLogo();
    setConsoleColor(12);    // Red color
    cout << endl;
    cout << "                             ____    _    __  __ _____    _____     _______ ____  " << endl;
    cout << "                            / ___|  / \\  |  \\/  | ____|  / _ \\ \\   / / ____|  _ \\ " << endl;
    cout << "                           | |  _  / _ \\ | |\\/| |  _|   | | | \\ \\ / /|  _| | |_) |" << endl;
    cout << "                           | |_| |/ ___ \\| |  | | |___  | |_| |\\ V / | |___|  _ < " << endl;
    cout << "                            \\____/_/   \\_\\_|  |_|_____|  \\___/  \\_/  |_____|_| \\_\\" << endl;
    cout << endl << endl;
    setConsoleColor(14);    // Yellow color
    cout << "                                           ============================" << endl;
    cout << "                                           |                          |" << endl;
    setConsoleColor(10);    // Green color
    cout << "                                           |    YOUR SCORE: " << score << "       |" << endl;
    setConsoleColor(14);    // Yellow color
    cout << "                                           |                          |" << endl;
    cout << "                                           ============================" << endl;
    cout << endl << endl;
    setConsoleColor(11);    // Cyan color
    cout << "                                          Enter 'y' to return to menu: ";
    setConsoleColor(15);    // White color
    
    // Get user input to return to menu
    char response;
    cin >> response;
    
    // Validate input
    while (response != 'y' && response != 'Y') 
    {
        setConsoleColor(12);    // Red color
        gotoxy(35, 22);
        cout << "Invalid input! Please enter 'y' or 'Y'";
        gotoxy(58, 20);
        cout << "  ";
        gotoxy(58, 20);
        setConsoleColor(15);    // White color
        cin >> response;
    }
}

// Display victory screen with final score
void winGame(int score) 
{
    system("cls");
    printLogo();
    setConsoleColor(10);    // Green color
    cout << endl;
    cout << "                               __   _____  _   _  __        _____ _   _ _ " << endl;
    cout << "                               \\ \\ / / _ \\| | | | \\ \\      / /_ _| \\ | | |" << endl;
    cout << "                                \\ V / | | | | | |  \\ \\ /\\ / / | ||  \\| | |" << endl;
    cout << "                                 | || |_| | |_| |   \\ V  V /  | || |\\  |_|" << endl;
    cout << "                                 |_| \\___/ \\___/     \\_/\\_/  |___|_| \\_(_)" << endl;
    cout << endl << endl;
    setConsoleColor(14);    // Yellow color
    cout << "                                  ====================================" << endl;
    cout << "                                  |                                  |" << endl;
    cout << "                                  |  CONGRATULATIONS!                |" << endl;
    cout << "                                  |  YOU DEFEATED THE BOSS!          |" << endl;
    cout << "                                  |                                  |" << endl;
    setConsoleColor(11);    // Cyan color
    cout << "                                  |  YOUR FINAL SCORE: " << score << "          |" << endl;
    setConsoleColor(14);    // Yellow color
    cout << "                                  |                                  |" << endl;
    cout << "                                  ====================================" << endl;
    cout << endl << endl;
    setConsoleColor(11);    // Cyan color
    cout << "                                        Enter 'y' to return to menu: ";
    setConsoleColor(15);    // White color
    
    // Get user input to return to menu
    char response;
    cin >> response;
    
    // Validate input
    while (response != 'y' && response != 'Y') 
    {
        setConsoleColor(12);    // Red color
        gotoxy(35, 25);
        cout << "Invalid input! Please enter 'y' or 'Y'";
        gotoxy(64, 23);
        cout << "  ";
        gotoxy(64, 23);
        setConsoleColor(15);    // White color
        cin >> response;
    }
}

// Display next level transition screen
void nextLevel(int level, int score) 
{
    system("cls");
    printLogo();
    setConsoleColor(11);    // Cyan color
    cout << endl << endl;
    cout << "                             _   _           _     _                    _ " << endl;
    cout << "                            | \\ | | _____  _| |_  | |    _____   _____| |" << endl;
    cout << "                            |  \\| |/ _ \\ \\/ / __| | |   / _ \\ \\ / / _ \\ |" << endl;
    cout << "                            | |\\  |  __/>  <| |_  | |__|  __/\\ V /  __/ |" << endl;
    cout << "                            |_| \\_|\\___/_/\\_\\\\__| |_____\\___| \\_/ \\___|_|" << endl;
    cout << endl << endl;
    setConsoleColor(14);    // Yellow color
    cout << "                                       ==============================" << endl;
    cout << "                                       |                            |" << endl;
    setConsoleColor(10);    // Green color
    cout << "                                       |       LEVEL " << level << "              |" << endl;
    setConsoleColor(14);    // Yellow color
    cout << "                                       |                            |" << endl;
    setConsoleColor(11);    // Cyan color
    cout << "                                       |       SCORE: " << score << "           |" << endl;
    setConsoleColor(14);    // Yellow color
    cout << "                                       |                            |" << endl;
    cout << "                                       ==============================" << endl;
    cout << endl;
    setConsoleColor(12);    // Red color
    cout << "                                      Enemies are getting faster!" << endl;
    cout << endl;
    setConsoleColor(10);    // Green color
    cout << "                                      Press any key to continue...";
}

// Print the game border/maze frame
void printMainMaze() 
{
    setConsoleColor(13);    // Pink/Magenta color
    
    // Top border
    for (int i = 0; i < 120; i++) 
    {
        cout << "=";
    }
    cout << endl;
    
    // Side borders
    for (int row = 0; row < 35; row++) 
    {
        setConsoleColor(13);    // Pink/Magenta for borders
        cout << "||";
        setConsoleColor(7);     // Gray for empty space
        for (int col = 0; col < 116; col++) 
        {
            cout << " ";
        }
        setConsoleColor(13);    // Pink/Magenta for borders
        cout << "||" << endl;
    }
    
    // Bottom border
    setConsoleColor(13);    // Pink/Magenta color
    for (int i = 0; i < 120; i++) 
    {
        cout << "=";
    }
    cout << endl;
}

// Display game information (HUD) at top of screen
void printInfo(Player &p, Map &m, Enemy enemies[], int enemyCount, bool bossActive, int snowballCount) 
{
    // Display current level
    gotoxy(3, 1);
    setConsoleColor(0);       // Black text
    setConsoleColor(240);     // White background
    cout << " LEVEL: " << m.level << " ";
    
    // Display current score
    gotoxy(18, 1);
    cout << " SCORE: " << p.score << "   ";
    
    // Display remaining lives
    gotoxy(36, 1);
    cout << " LIVES: " << p.lives << " ";
    
    // Display remaining snowballs
    gotoxy(50, 1);
    cout << " SNOWBALLS: " << (MAX_SNOWBALLS - snowballCount) << "   ";
    
    // Display boss HP if boss is active
    if (bossActive) 
    {
        gotoxy(72, 1);
        setConsoleColor(79);    // Special color for boss
        for (int i = 0; i < enemyCount; i++) 
        {
            if (enemies[i].type == BOSS && enemies[i].active) 
            {
                cout << " BOSS HP: " << enemies[i].hp << "  ";
                break;
            }
        }
    } 
    else 
    {
        // Display number of remaining enemies
        gotoxy(72, 1);
        setConsoleColor(207);   // Purple color
        int activeCount = 0;
        for (int i = 0; i < enemyCount; i++) 
        {
            if (enemies[i].active) 
            {
                activeCount++;
            }
        }
        cout << " ENEMIES: " << activeCount << " ";
    }
    
    setConsoleColor(7);    // Reset to gray color
}


// RENDERING FUNCTIONS

// Draw player character on screen
void printPlayer(int x, int y) 
{
    setConsoleColor(11);    // Cyan color
    
    // Head
    gotoxy(x, y);
    cout << "  O  ";
    
    // Body and arms
    gotoxy(x, y + 1);
    cout << " /|\\ ";
    
    // Legs
    gotoxy(x, y + 2);
    cout << " / \\ ";
    
    setConsoleColor(7);    // Reset color
}

// Draw enemy character on screen
void printEnemy(int x, int y, int freezeLevel, int enemyNum) 
{
    // Check if enemy is frozen
    if (freezeLevel > 0) 
    {
        // Draw frozen enemy (ice block)
        setConsoleColor(159);    // Light blue color
        gotoxy(x, y);
        cout << "  *  ";
        gotoxy(x, y + 1);
        cout << " *** ";
        gotoxy(x, y + 2);
        cout << " *** ";
    } 
    else 
    {
        // Draw different colored enemies based on enemy number
        if (enemyNum == 0) 
        {
            setConsoleColor(12);    // Red enemy
            gotoxy(x, y);
            cout << "  @  ";
            gotoxy(x, y + 1);
            cout << " <+> ";
            gotoxy(x, y + 2);
            cout << " / \\ ";
        } 
        else if (enemyNum == 1) 
        {
            setConsoleColor(14);    // Yellow enemy
            gotoxy(x, y);
            cout << "  #  ";
            gotoxy(x, y + 1);
            cout << " <O> ";
            gotoxy(x, y + 2);
            cout << " / \\ ";
        } 
        else 
        {
            setConsoleColor(10);    // Green enemy
            gotoxy(x, y);
            cout << "  $  ";
            gotoxy(x, y + 1);
            cout << " <X> ";
            gotoxy(x, y + 2);
            cout << " / \\ ";
        }
    }
    
    setConsoleColor(7);    // Reset color
}

// Draw boss character on screen
void printBoss(int x, int y) 
{
    setConsoleColor(207);    // Purple/Pink color
    
    // Boss is larger than normal enemies
    gotoxy(x, y);
    cout << "  #######  ";
    gotoxy(x, y + 1);
    cout << " ##BOSS## ";
    gotoxy(x, y + 2);
    cout << "  #######  ";
    
    setConsoleColor(7);    // Reset color
}


// MAP MANAGEMENT FUNCTIONS


// Clear all tiles from the map
void clearMap(Map &map) 
{
    for (int y = 0; y < SCREEN_HEIGHT; y++) 
    {
        for (int x = 0; x < SCREEN_WIDTH; x++) 
        {
            map.grid[y][x] = CHAR_EMPTY;
        }
    }
}

// Initialize map with default values
void initMap(Map &map) 
{
    map.level = 1;
    clearMap(map);
}

// Load a specific level layout
void loadLevel(Map &map, int lvl) 
{
    map.level = lvl;
    clearMap(map);
    
    // Create borders (top, bottom, left, right)
    for (int x = 0; x < SCREEN_WIDTH; x++) 
    {
        map.grid[2][x] = '=';                     // Top border
        map.grid[SCREEN_HEIGHT - 1][x] = '=';    // Bottom border
    }
    for (int y = 0; y < SCREEN_HEIGHT; y++) 
    {
        map.grid[y][0] = '|';                     // Left border (double)
        map.grid[y][1] = '|';
        map.grid[y][SCREEN_WIDTH - 2] = '|';     // Right border (double)
        map.grid[y][SCREEN_WIDTH - 1] = '|';
    }

    // Create platforms based on level
    if (map.level == 1) 
    {
        // Level 1: 3 horizontal platforms
        for (int x = 4; x < 116; x++) 
        {
            map.grid[33][x] = CHAR_PASS_PLATFORM;    // Bottom platform
        }
        for (int x = 4; x < 50; x++) 
        {
            map.grid[23][x] = CHAR_PASS_PLATFORM;    // Left middle platform
        }
        for (int x = 70; x < 116; x++) 
        {
            map.grid[23][x] = CHAR_PASS_PLATFORM;    // Right middle platform
        }
        for (int x = 4; x < 116; x++) 
        {
            map.grid[13][x] = CHAR_PASS_PLATFORM;    // Top platform
        }
    } 
    else if (map.level == 2) 
    {
        // Level 2: 4 platforms with more complexity
        for (int x = 4; x < 116; x++) 
        {
            map.grid[33][x] = CHAR_PASS_PLATFORM;    // Bottom platform
        }
        for (int x = 4; x < 40; x++) 
        {
            map.grid[26][x] = CHAR_PASS_PLATFORM;    // Left platform
        }
        for (int x = 80; x < 116; x++) 
        {
            map.grid[26][x] = CHAR_PASS_PLATFORM;    // Right platform
        }
        for (int x = 25; x < 95; x++) 
        {
            map.grid[19][x] = CHAR_PASS_PLATFORM;    // Middle platform
        }
        for (int x = 4; x < 116; x++) 
        {
            map.grid[11][x] = CHAR_PASS_PLATFORM;    // Top platform
        }
    } 
    else if (map.level == 3) 
    {
        // Level 3: Boss level with 3 platforms
        for (int x = 4; x < 116; x++) 
        {
            map.grid[33][x] = CHAR_PASS_PLATFORM;    // Bottom platform
        }
        for (int x = 4; x < 35; x++) 
        {
            map.grid[25][x] = CHAR_PASS_PLATFORM;    // Left platform
        }
        for (int x = 85; x < 116; x++) 
        {
            map.grid[25][x] = CHAR_PASS_PLATFORM;    // Right platform
        }
        for (int x = 40; x < 80; x++) 
        {
            map.grid[18][x] = CHAR_PASS_PLATFORM;    // Middle platform
        }
    }
}

// Check if a position is solid (wall or platform)
bool isSolid(Map &map, int x, int y) 
{
    // Out of bounds is considered solid
    if (x < 0 || x >= SCREEN_WIDTH || y < 0 || y >= SCREEN_HEIGHT)
    {
        return true;
    }
    
    // Check if character at position is a solid tile
    char c = map.grid[y][x];
    return c == CHAR_WALL || c == CHAR_PLATFORM || c == '=' || c == '|';
}

// Check if position is a platform that can be jumped through
bool isJumpablePlatform(Map &map, int x, int y) 
{
    // Out of bounds is not a jumpable platform
    if (x < 0 || x >= SCREEN_WIDTH || y < 0 || y >= SCREEN_HEIGHT)
    {
        return false;
    }
    
    return map.grid[y][x] == CHAR_PASS_PLATFORM;
}

// Get the character at a specific map position
char getMapChar(Map &map, int x, int y) 
{
    // Return wall for out of bounds
    if (x < 0 || x >= SCREEN_WIDTH || y < 0 || y >= SCREEN_HEIGHT)
    {
        return CHAR_WALL;
    }
    
    return map.grid[y][x];
}


// SNOWBALL MANAGEMENT FUNCTIONS


// Create a new snowball projectile
Snowball createSnowball(int startX, int startY, int direction) 
{
    Snowball s;
    s.x = (float)startX;
    s.y = (float)startY;
    s.dir = direction;        // -1 for left, 1 for right
    s.active = true;
    return s;
}

// Update snowball position and check collisions
void updateSnowball(Snowball &s, Map &map) 
{
    // Don't update inactive snowballs
    if (!s.active)
    {
        return;
    }
    
    // Move snowball in its direction
    s.x += (float)s.dir * SNOWBALL_SPEED;
    
    // Check if snowball hit a wall
    if (isSolid(map, (int)s.x, (int)s.y)) 
    {
        s.active = false;
    }
    
    // Check if snowball went off screen
    if (s.x < 2 || s.x >= SCREEN_WIDTH - 2) 
    {
        s.active = false;
    }
}


// ENEMY MANAGEMENT FUNCTIONS


// Create a new enemy
Enemy createEnemy(int startX, int startY, EnemyType t) 
{
    Enemy e;
    e.x = (float)startX;
    e.y = (float)startY;
    e.fy = (float)startY;
    e.dir = (rand() % 2 == 0) ? 1 : -1;          // Random initial direction
    e.freezeLevel = 0;                            // Not frozen yet
    e.patrolDir = (rand() % 2 == 0) ? 1 : -1;   // Random patrol direction
    e.moveTimer = 0;
    e.verticalDir = 1;
    e.active = true;
    e.isFrozen = false;
    e.type = t;
    e.hp = (t == BOSS ? 25 : 1);                 // Boss has 25 HP, normal has 1
    e.jumpTimer = 0;
    return e;
}

// Handle enemy being hit by snowball
void hitEnemy(Enemy &e, Player &p) 
{
    if (e.type == BOSS) 
    {
        // Boss loses HP when hit
        e.hp--;
        if (e.hp <= 0) 
        {
            e.active = false;    // Boss defeated
        }
        p.score += 10;           // Score for hitting boss
    } 
    else 
    {
        // Normal enemy freezes progressively
        e.freezeLevel++;
        if (e.freezeLevel >= 3) 
        {
            // Enemy completely frozen after 3 hits
            e.isFrozen = true;
            e.active = false;
            p.score += 100;      // Score for defeating enemy
        } 
        else 
        {
            p.score += 20;       // Score for hitting enemy
        }
    }
}

// Update enemy AI and movement
void updateEnemy(Enemy &e, Map &map, Player &p, int difficulty) 
{
    // Don't update inactive or frozen enemies
    if (!e.active)
    {
        return;
    }
    if (e.isFrozen)
    {
        return;
    }

    int ix = (int)e.x;
    int iy = (int)e.y;

    // Apply gravity to enemy
    bool footSolid = isSolid(map, ix, iy + 1) || isJumpablePlatform(map, ix, iy + 1);

    if (!footSolid) 
    {
        e.y += 0.5f;    // Fall down
        if (e.y > SCREEN_HEIGHT - 3) 
        {
            e.y = SCREEN_HEIGHT - 4;
        }
    }

    // Enemy behavior based on type
    if (e.type == NORMAL) 
    {
        // Normal enemy: patrol back and forth
        e.moveTimer++;
        int moveSpeed = ENEMY_MOVE_DELAY - difficulty;
        if (moveSpeed < 1) 
        {
            moveSpeed = 1;
        }
        
        if (e.moveTimer > moveSpeed) 
        {
            e.moveTimer = 0;
            
            // Move in patrol direction
            int nextX = ix + e.patrolDir;
            if (isSolid(map, nextX, iy)) 
            {
                // Hit a wall, reverse direction
                e.patrolDir *= -1;
            } 
            else 
            {
                // Move forward
                e.x += e.patrolDir;
            }
            
            // Occasionally jump
            e.jumpTimer++;
            if (footSolid && e.jumpTimer > 15 && rand() % 15 == 0) 
            {
                e.y -= 4.0f;    // Jump up
                e.jumpTimer = 0;
            }
        }
    } 
    else if (e.type == BOSS) 
    {
        // Boss: chase player and jump aggressively
        e.moveTimer++;
        int bossSpeed = BOSS_MOVE_DELAY - 1;
        if (bossSpeed < 1) 
        {
            bossSpeed = 1;
        }
        
        if (e.moveTimer > bossSpeed) 
        {
            e.moveTimer = 0;
            
            // Chase player
            int px = (int)p.x;
            if (px > ix) 
            {
                e.patrolDir = 1;     // Move right toward player
            } 
            else if (px < ix) 
            {
                e.patrolDir = -1;    // Move left toward player
            }
            
            // Move toward player (faster than normal enemies)
            int nextX = ix + e.patrolDir * 2;
            if (isSolid(map, nextX, iy)) 
            {
                // Hit a wall, reverse direction
                e.patrolDir *= -1;
            } 
            else 
            {
                // Move forward
                e.x += e.patrolDir * 2;
            }
            
            // Jump more frequently and higher than normal enemies
            e.jumpTimer++;
            if (footSolid && e.jumpTimer > 10 && rand() % 8 == 0) 
            {
                e.y -= 5.0f;    // Jump up
                e.jumpTimer = 0;
            }
        }
    }
}

// PLAYER MANAGEMENT FUNCTIONS


// Create a new player
Player createPlayer(int startX, int startY) 
{
    Player p;
    p.x = (float)startX;
    p.y = (float)startY;
    p.fy = (float)startY;
    p.velocityY = 0;
    p.lives = 3;              // Start with 3 lives
    p.score = 0;
    p.facing = 1;             // Initially facing right
    p.onGround = false;
    p.gravityTimer = 0;
    return p;
}

// Make player jump
void jumpPlayer(Player &p) 
{
    // Can only jump if on ground
    if (p.onGround) 
    {
        p.velocityY = -2.0f;     // Negative velocity = upward
        p.onGround = false;
    }
}

// Update player physics (gravity, collisions)
void updatePlayer(Player &p, Map &map) 
{
    // Apply gravity over time
    p.gravityTimer++;
    if (p.gravityTimer >= GRAVITY_DELAY) 
    {
        p.gravityTimer = 0;
        if (!p.onGround) 
        {
            // Accelerate downward
            p.velocityY += 0.25f;
            if (p.velocityY > 1.5f) 
            {
                p.velocityY = 1.5f;    // Terminal velocity
            }
        }
    }

    // Calculate next position
    float nextY = p.y + p.velocityY;
    int iNextY = (int)(p.velocityY > 0 ? ceil(nextY) : floor(nextY));
    int ix = (int)p.x;

    // Check for collisions
    bool hitSolid = isSolid(map, ix, iNextY);
    bool hitPlatform = isJumpablePlatform(map, ix, iNextY);

    if (p.velocityY > 0) 
    {
        // Moving downward
        if (hitSolid) 
        {
            // Hit solid ground, stop falling
            p.y = (float)iNextY - 1;
            p.onGround = true;
            p.velocityY = 0;
        } 
        else if (hitPlatform) 
        {
            // Hit jumpable platform from above
            if ((int)p.y < iNextY) 
            {
                p.y = (float)iNextY - 1;
                p.onGround = true;
                p.velocityY = 0;
            } 
            else 
            {
                // Pass through platform if moving up through it
                p.y = nextY;
                p.onGround = false;
            }
        } 
        else 
        {
            // Nothing below, keep falling
            p.y = nextY;
            p.onGround = false;
        }
    } 
    else if (p.velocityY < 0) 
    {
        // Moving upward
        if (hitSolid) 
        {
            // Hit ceiling, stop moving up
            p.y = (float)iNextY + 1;
            p.velocityY = 0;
        } 
        else 
        {
            // Continue moving up
            p.y = nextY;
            p.onGround = false;
        }
    } 
    else 
    {
        // Not moving vertically, check if still on ground
        if (isSolid(map, ix, (int)(p.y + 1)) || isJumpablePlatform(map, ix, (int)(p.y + 1))) 
        {
            p.onGround = true;
        } 
        else 
        {
            p.onGround = false;
        }
    }

    // Check if player fell off bottom of screen
    if (p.y > SCREEN_HEIGHT - 3) 
    {
        // Lose a life and respawn
        p.lives--;
        p.x = 10;
        p.y = 30;
        p.velocityY = 0;
    }
}

// Move player horizontally
void movePlayerX(Player &p, float dx, Map &map) 
{
    // Update facing direction
    if (dx > 0) 
    {
        p.facing = 1;     // Right
    }
    if (dx < 0) 
    {
        p.facing = -1;    // Left
    }
    
    // Calculate next position
    float nextX = p.x + dx;
    int iNextX = (int)(dx > 0 ? ceil(nextX) : floor(nextX));
    int iy = (int)p.y;
    
    // Check for wall collision
    if (!isSolid(map, iNextX, iy)) 
    {
        p.x = nextX;    // Move if no collision
    }
}


// GAME MANAGEMENT FUNCTIONS


// Initialize game state
void initGame(Game &game) 
{
    game.player = createPlayer(10, 30);    // Create player at starting position
    game.running = true;
    game.win = false;
    game.enemyCount = 0;
    game.snowballCount = 0;
    game.difficulty = 0;
    initMap(game.map);
    loadLevel(game.map, 1);               // Load level 1
}

// Spawn enemies for current level
void spawnEnemies(Game &game) 
{
    // Reset enemy and snowball counts
    game.enemyCount = 0;
    game.snowballCount = 0;
    
    // Reset player position
    game.player.x = 10;
    game.player.y = 30;
    game.player.velocityY = 0;

    // Spawn enemies based on current level
    if (game.map.level == 1) 
    {
        // Level 1: 3 normal enemies
        game.enemies[game.enemyCount++] = createEnemy(30, 10, NORMAL);
        game.enemies[game.enemyCount++] = createEnemy(80, 20, NORMAL);
        game.enemies[game.enemyCount++] = createEnemy(60, 30, NORMAL);
    } 
    else if (game.map.level == 2) 
    {
        // Level 2: 5 normal enemies (harder)
        game.enemies[game.enemyCount++] = createEnemy(20, 10, NORMAL);
        game.enemies[game.enemyCount++] = createEnemy(50, 10, NORMAL);
        game.enemies[game.enemyCount++] = createEnemy(90, 18, NORMAL);
        game.enemies[game.enemyCount++] = createEnemy(40, 25, NORMAL);
        game.enemies[game.enemyCount++] = createEnemy(80, 30, NORMAL);
        game.difficulty = 1;    // Increase difficulty
    } 
    else if (game.map.level == 3) 
    {
        // Level 3: Boss level
        game.enemies[game.enemyCount++] = createEnemy(60, 17, BOSS);
        game.difficulty = 2;    // Maximum difficulty
    }
}

// Handle keyboard input
void handleInput(Game &game) 
{
    // Check for pause (ESC key)
    if (GetAsyncKeyState(VK_ESCAPE)) 
    {
        pauseGame();
    }
    
    // Check for keyboard input
    if (_kbhit()) 
    {
        char key = _getch();
        
        // Handle special keys (arrows)
        if (key == -32) 
        {
            key = _getch();
            if (key == KEY_UP) 
            {
                jumpPlayer(game.player);
            }
            if (key == KEY_LEFT) 
            {
                movePlayerX(game.player, -1.0f, game.map);
            }
            if (key == KEY_RIGHT) 
            {
                movePlayerX(game.player, 1.0f, game.map);
            }
        }
        
        // Handle spacebar (throw snowball)
        if (key == KEY_SPACE) 
        {
            if (game.snowballCount < MAX_SNOWBALLS) 
            {
                game.snowballs[game.snowballCount++] = createSnowball(
                    (int)game.player.x + game.player.facing,
                    (int)game.player.y, 
                    game.player.facing
                );
            }
        }
        
        // Handle quit (Q key)
        if (key == 'q' || key == 'Q') 
        {
            game.running = false;
        }
    }

    // Continuous movement with arrow keys held down
    if (GetAsyncKeyState(VK_LEFT) & 0x8000) 
    {
        movePlayerX(game.player, -0.7f, game.map);
    }
    if (GetAsyncKeyState(VK_RIGHT) & 0x8000) 
    {
        movePlayerX(game.player, 0.7f, game.map);
    }
}

// Update all game entities
void updateGame(Game &game) 
{
    // Update player physics
    updatePlayer(game.player, game.map);

    // Check if game over (no lives left)
    if (game.player.lives <= 0) 
    {
        game.running = false;
        return;
    }

    // Update all enemies
    for (int i = 0; i < game.enemyCount; i++) 
    {
        updateEnemy(game.enemies[i], game.map, game.player, game.difficulty);
    }

    // Update all snowballs
    for (int i = 0; i < game.snowballCount; i++) 
    {
        updateSnowball(game.snowballs[i], game.map);
    }

    // Check snowball-enemy collisions
    for (int i = 0; i < game.snowballCount; i++) 
    {
        if (!game.snowballs[i].active)
        {
            continue;
        }
        
        for (int j = 0; j < game.enemyCount; j++) 
        {
            if (!game.enemies[j].active)
            {
                continue;
            }
            
            // Check if snowball hit enemy
            if (abs((int)game.snowballs[i].x - (int)game.enemies[j].x) <= 1 &&
                abs((int)game.snowballs[i].y - (int)game.enemies[j].y) <= 1) 
            {
                hitEnemy(game.enemies[j], game.player);
                game.snowballs[i].active = false;
            }
        }
    }

    // Check player-enemy collisions
    for (int i = 0; i < game.enemyCount; i++) 
    {
        if (!game.enemies[i].active)
        {
            continue;
        }
        
        // Check if player touched enemy
        if (abs((int)game.player.x - (int)game.enemies[i].x) < 2 &&
            abs((int)game.player.y - (int)game.enemies[i].y) < 2) 
        {
            // Player loses a life
            game.player.lives--;
            game.player.x = 10;
            game.player.y = 30;
            game.player.velocityY = 0;
            Sleep(300);    // Brief pause after death
            
            if (game.player.lives <= 0) 
            {
                game.running = false;
                return;
            }
        }
    }

    // Check if all enemies are defeated
    bool enemiesAlive = false;
    for (int i = 0; i < game.enemyCount; i++) 
    {
        if (game.enemies[i].active) 
        {
            enemiesAlive = true;
            break;
        }
    }

    // Progress to next level or win game
    if (!enemiesAlive) 
    {
        if (game.map.level < 3) 
        {
            // Go to next level
            system("cls");
            nextLevel(game.map.level + 1, game.player.score);
            getch();
            loadLevel(game.map, game.map.level + 1);
            spawnEnemies(game);
            system("cls");
            printMainMaze();
        } 
        else 
        {
            // Won the game!
            game.win = true;
            game.running = false;
        }
    }
}

// Draw all game entities to screen
void drawGame(Game &game) 
{
    // Copy map to screen buffer
    for (int y = 0; y < SCREEN_HEIGHT; y++) 
    {
        for (int x = 0; x < SCREEN_WIDTH; x++) 
        {
            char c = getMapChar(game.map, x, y);
            if (c == CHAR_PASS_PLATFORM) 
            {
                c = CHAR_PLATFORM;    // Render jumpable platforms as normal platforms
            }
            game.buffer[y][x] = c;
        }
    }

    // Add snowballs to buffer
    for (int i = 0; i < game.snowballCount; i++) 
    {
        if (!game.snowballs[i].active)
        {
            continue;
        }
        
        int sx = (int)game.snowballs[i].x;
        int sy = (int)game.snowballs[i].y;
        
        if (sx >= 0 && sx < SCREEN_WIDTH && sy >= 0 && sy < SCREEN_HEIGHT) 
        {
            game.buffer[sy][sx] = '*';
        }
    }

    // Draw buffer to screen (fast rendering)
    gotoxy(0, 0);
    string output;
    output.reserve(SCREEN_WIDTH * SCREEN_HEIGHT);

    for (int y = 0; y < SCREEN_HEIGHT; y++) 
    {
        for (int x = 0; x < SCREEN_WIDTH; x++) 
        {
            output += game.buffer[y][x];
        }
        output += '\n';
    }
    
    setConsoleColor(13);    // Pink/Magenta color
    cout << output;

    // Draw player (as colored character)
    printPlayer((int)game.player.x - 2, (int)game.player.y - 2);

    // Draw all enemies
    for (int i = 0; i < game.enemyCount; i++) 
    {
        if (!game.enemies[i].active)
        {
            continue;
        }
        
        int ex = (int)game.enemies[i].x - 2;
        int ey = (int)game.enemies[i].y - 2;
        
        if (game.enemies[i].type == BOSS) 
        {
            printBoss(ex - 3, ey);
        } 
        else 
        {
            printEnemy(ex, ey, game.enemies[i].freezeLevel, i % 3);
        }
    }

    // Check if boss is active for HUD display
    bool bossActive = false;
    for (int i = 0; i < game.enemyCount; i++) 
    {
        if (game.enemies[i].active && game.enemies[i].type == BOSS) 
        {
            bossActive = true;
            break;
        }
    }

    // Draw game information HUD
    printInfo(game.player, game.map, game.enemies, game.enemyCount, bossActive, game.snowballCount);
}

// Main game loop
void runGame(Game &game) 
{
    hideCursor();    // Hide blinking cursor for better visuals
    
    // Game loop - runs until player wins or loses
    while (game.running) 
    {
        handleInput(game);     // Process player input
        updateGame(game);      // Update game state
        drawGame(game);        // Render to screen
        Sleep(30);             // ~33 FPS
    }

    // Show end game screen
    system("cls");
    if (game.win) 
    {
        winGame(game.player.score);
    } 
    else 
    {
        gameOver(game.player.score);
    }
}

// Reset game to initial state
void resetGame(Game &game) 
{
    game.player = createPlayer(10, 30);
    game.running = true;
    game.win = false;
    game.enemyCount = 0;
    game.snowballCount = 0;
    game.difficulty = 0;
    initMap(game.map);
    loadLevel(game.map, 1);
}

// ========================================
// MAIN FUNCTION
// ========================================

int main() 
{
    // Initialize random seed for enemy behavior
    srand((unsigned)time(NULL));
    
    // Clear screen and set window size
    system("cls");
    system("mode con cols=120 lines=40");
    
    // Show splash screen
    printLogo();
    Sleep(2000);
    
    // Main menu loop
    system("cls");
    string menuCount = mainMenu();
    
    while (menuCount != "3") 
    {
        if (menuCount == "1") 
        {
            // Start game
            Game game;
            resetGame(game);
            system("cls");
            printMainMaze();
            spawnEnemies(game);
            runGame(game);
        } 
        else if (menuCount == "2") 
        {
            // Show instructions
            system("cls");
            instructions();
            getch();
            system("cls");
        } 
        else if (menuCount == "3") 
        {
            // Exit game
            break;
        } 
        else 
        {
            // Invalid option
            system("cls");
            setConsoleColor(12);    // Red color
            cout << endl << endl;
            cout << "                                    Invalid option! Please select 1, 2, or 3." << endl;
            Sleep(1500);
        }
        
        // Show menu again
        system("cls");
        menuCount = mainMenu();
    }
    
    // Exit message
    system("cls");
    setConsoleColor(11);    // Cyan color
    cout << endl << endl << endl;
    cout << "                                  ========================================" << endl;
    cout << "                                  |                                      |" << endl;
    cout << "                                  |   Thank you for playing Snow Bros!   |" << endl;
    cout << "                                  |                                      |" << endl;
    cout << "                                  |        Game developed with C++       |" << endl;
    cout << "                                  |                                      |" << endl;
    cout << "                                  ========================================" << endl;
    cout << endl;
    setConsoleColor(7);    // Reset to default color
    
    return 0;
}