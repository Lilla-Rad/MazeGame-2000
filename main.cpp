#include <iostream> //needed for display
#include <chrono> //needed for timer
#include <map> // needed for maze generation
#include <random> //needed for maze generation
#include <windows.h> //needed for clearing console
using namespace std;

// Constants
const char SPACE = ' ';
const char ENEMY = 'E';
//const char GIFT = '*';
const int SCORE_DECREMENT = 10;
const int LIFE_INCREMENT = 1;
const char EXIT = 'E';
int level = 1;
char PLAYER = 'P';
char BARRIER = 219;

// Utility: Generate random numbers
int randomInt(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Maze generation using Kruskal's Algorithm
class Maze {
private:
    vector<vector<char>> grid;
    int rows, cols;

    // initialises grid

    void initialiseGrid() {
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                grid[r][c] = (r % 2 == 0 || c % 2 == 0) ? BARRIER : SPACE; // iterate through rows and columns;  
            }
        }
    }

    // Kruskal's algorithm to create a random maze
    void generateMaze() {
        struct Edge {
            int x1, y1, x2, y2; // coordinates of two cells 
        };

        vector<Edge> edges;

        for (int r = 1; r < rows - 1; r += 2) {
            for (int c = 1; c < cols - 1; c += 2) {
                if (r + 2 < rows) edges.push_back({ r, c, r + 2, c }); // merges columns 
                if (c + 2 < cols) edges.push_back({ r, c, r, c + 2 }); // merges rows 
            }
        }

        random_shuffle(edges.begin(), edges.end()); //randomises wall set 
        map<pair<int, int>, int> cellSet;
        int setId = 0;

        for (int r = 1; r < rows; r += 2) {
            for (int c = 1; c < cols; c += 2) {
                cellSet[make_pair(r, c)] = ++setId; //merge
            }
        }

        for (const Edge& edge : edges) {
            int x1 = edge.x1, y1 = edge.y1, x2 = edge.x2, y2 = edge.y2;
            if (cellSet[make_pair(x1, y1)] != cellSet[make_pair(x2, y2)]) {
                grid[(x1 + x2) / 2][(y1 + y2) / 2] = SPACE; //removes wall if they're not in the same set

                int oldSet = cellSet[make_pair(x2, y2)], newSet = cellSet[make_pair(x1, y1)];
                for (map<pair<int, int>, int>::iterator it = cellSet.begin(); it != cellSet.end(); ++it) {
                    if (it->second == oldSet) it->second = newSet; //move on to next set
                }
            }
        }
    }

public:
    Maze(int r, int c) : rows(r), cols(c), grid(r, vector<char>(c, BARRIER)) {
        initialiseGrid();
        generateMaze();
        placeEntryExit();
    }

    void placeEntryExit() {
        grid[1][0] = SPACE;         // Entry point
        grid[rows - 2][cols - 1] = SPACE; // Exit point 
    }

    void display() const {
        for (const vector<char>& row : grid) {
            for (char cell : row) cout << cell;
            cout << "\n";
        }
    }

    char getCell(int x, int y) const {
        return grid[x][y];
    }

    void setCell(int x, int y, char value) {
        grid[x][y] = value; // method for setting the contents of a cell
    }

    bool isPath(int x, int y) const {
        return x >= 0 && x < rows && y >= 0 && y < cols && grid[x][y] == SPACE; // method that 
    }

    int getRowCount() const {
        return rows;
    }

    int getColCount() const {
        return cols;
    }

    int getExitX() const {
        return rows - 2;
    }

    int getExitY() const {
        return cols - 1;
    }
};

// Game logic
class Game {
private:
    Maze maze; // initialise maze
    int playerX, playerY, score, lives, timeLeft; // initialise critical game values
    vector<pair<int, int>> enemies; //
    bool gameOver;

    void movePlayer(char direction) {
        int dx = 0, dy = 0; // defines current position
        if (direction == 'w') dx = -1; // different directions
        else if (direction == 's') dx = 1;
        else if (direction == 'a') dy = -1;
        else if (direction == 'd') dy = 1;

        int newX = playerX + dx; // define new position
        int newY = playerY + dy; // define new position

        if (maze.isPath(newX, newY)) { //only move player if there is space
            maze.setCell(playerX, playerY, SPACE); // define cell as both player position and walkable
            playerX = newX; // set new x position
            playerY = newY; // set new y position

            maze.setCell(playerX, playerY, PLAYER); // define cell as player position
        }
        else {
            cout << "Invalid move. Try again.\n"; 
        }
    }

    void moveEnemies() {
        for (vector<pair<int, int>>::iterator it = enemies.begin(); it != enemies.end(); ++it) {
            maze.setCell(it->first, it->second, SPACE);
            int dx = randomInt(-1, 1);
            int dy = randomInt(-1, 1);

            int newX = it->first + dx;
            int newY = it->second + dy;

            if (maze.isPath(newX, newY)) {
                *it = make_pair(newX, newY);
            }
            if (newX == playerX && newY == playerY) {
                lives -= 1;
                if (lives == 0) {
                    system("cls");
                    cout << R"( __   _______ _   _   ______ _____ ___________   _ _  
 \ \ / /  _  | | | |  |  _  \_   _|  ___|  _  \ | | | 
  \ V /| | | | | | |  | | | | | | | |__ | | | | | | | 
   \ / | | | | | | |  | | | | | | |  __|| | | | | | | 
   | | \ \_/ / |_| |  | |/ / _| |_| |___| |/ /  |_|_| 
   \_/  \___/ \___/   |___/  \___/\____/|___/   (_|_) 
                                                      
                                                      )" << endl;
                    Sleep(2000);
                    gameOver = true;
                }
            }
            maze.setCell(it->first, it->second, ENEMY);
        }
    }

public:
    Game(int level) : maze(8 + level * 5, 16 + level * 5), playerX(1), playerY(0), score(0), lives(3 + (level - 1)), timeLeft(60 * (level - 1)), gameOver(false) {
        maze.setCell(playerX, playerY, PLAYER);
        for (int i = 0; i < level * 8; ++i) {
            int x = randomInt(1, maze.getRowCount() - 2);
            int y = randomInt(1, maze.getColCount() - 2);
            if (maze.isPath(x, y)) {
                enemies.push_back(make_pair(x, y));
                maze.setCell(x, y, ENEMY);
            }
        }

        //        for (int i = 0; i < level * 3; ++i) {
        //            int x = randomInt(1, maze.getRowCount() - 2);
        //            int y = randomInt(1, maze.getColCount() - 2);
        //            if (maze.isPath(x, y)) {
        //                maze.setCell(x, y, GIFT);
        //            }
        //        }
    }

    void run() {
        chrono::steady_clock::time_point startTime = chrono::steady_clock::now();
        int maxlives = lives;
        while (!gameOver) {
            system("cls");
            maze.display();
            char Pcontent = maze.getCell(playerY, playerX);
            char cellContent = maze.getCell(2, 1);
            cout << "Lives: " << lives << " | Time Left: " << timeLeft << endl;
            cout << "Move (W/A/S/D) or Quit (Q): ";

            char input;
            cin >> input;
            input = tolower(input);

            if (input == 'q') {
                gameOver = true;
                break;
            }

            movePlayer(input);
            moveEnemies();

            chrono::steady_clock::time_point now = chrono::steady_clock::now();
            int lvl = (level == 1) ? 1 : level - 1;
            timeLeft = (60 * static_cast<long long>(lvl)) - chrono::duration_cast<chrono::seconds>(now - startTime).count();
            if (timeLeft <= 0) {
                system("cls");
                cout << R"(  _____ ________  ___ _____   _   _____        _   _______ 
 |_   _|_   _|  \/  ||  ___| ( ) /  ___|      | | | | ___ \
   | |   | | | .  . || |__   |/  \ `--.       | | | | |_/ /
   | |   | | | |\/| ||  __|       `--. \      | | | |  __/ 
   | |  _| |_| |  | || |___      /\__/ /      | |_| | |    
   \_/  \___/\_|  |_/\____/      \____/        \___/\_|    
                                                           
                                                           )" << endl;
                Sleep(1000);
                cout << R"(  _____   ___  ___  ___ _____    _____  _   _ ___________  
 |  __ \ / _ \ |  \/  ||  ___|  |  _  || | | |  ___| ___ \ 
 | |  \// /_\ \| .  . || |__    | | | || | | | |__ | |_/ / 
 | | __ |  _  || |\/| ||  __|   | | | || | | |  __||    /  
 | |_\ \| | | || |  | || |___   \ \_/ /\ \_/ / |___| |\ \  
  \____/\_| |_/\_|  |_/\____/    \___/  \___/\____/\_| \_| 
                                                           
                                                           )" << endl;
                Sleep(2000);
                gameOver = true;
            }
            if (playerX == maze.getExitX() && playerY == maze.getExitY()) {
                system("cls");
                cout << R"(  _      _____ _   _ _____ _      
 | |    |  ___| | | |  ___| |     
 | |    | |__ | | | | |__ | |     
 | |    |  __|| | | |  __|| |     
 | |____| |___\ \_/ / |___| |____ 
 \_____/\____/ \___/\____/\_____/ 
                                  
                                  )" << endl;
                Sleep(1000);
                switch (level) {
                case 1:
                    cout << R"(  _____ _   _  _____  
 |  _  | \ | ||  ___| 
 | | | |  \| || |__   
 | | | | . ` ||  __|  
 \ \_/ / |\  || |___  
  \___/\_| \_/\____/  
                      
                      )";
                    break;
                case 3:
                    cout << R"(  _____ _    _  _____  
 |_   _| |  | ||  _  | 
   | | | |  | || | | | 
   | | | |/\| || | | | 
   | | \  /\  /\ \_/ / 
   \_/  \/  \/  \___/  
                       
                       )";
                    break;
                case 5:
                    cout << R"(  _____ _   _ ______ _____ _____  
 |_   _| | | || ___ \  ___|  ___| 
   | | | |_| || |_/ / |__ | |__   
   | | |  _  ||    /|  __||  __|  
   | | | | | || |\ \| |___| |___  
   \_/ \_| |_/\_| \_\____/\____/  
                                  
                                  )";
                default:
                    break;
                }
                Sleep(1000);
                cout << endl << R"(  _____ ________  _________ _      _____ _____ _____  
 /  __ \  _  |  \/  || ___ \ |    |  ___|_   _|  ___| 
 | /  \/ | | | .  . || |_/ / |    | |__   | | | |__   
 | |   | | | | |\/| ||  __/| |    |  __|  | | |  __|  
 | \__/\ \_/ / |  | || |   | |____| |___  | | | |___  
  \____/\___/\_|  |_/\_|   \_____/\____/  \_/ \____/  
                                                      
                                                      )" << endl;
                Sleep(1000);
                cout << "LIVES LOST: ";
                Sleep(500);
                cout << abs(lives - maxlives) << endl;
                Sleep(1000);
                cout << "TIME REMAINING: ";
                Sleep(500);
                cout << timeLeft << endl;
                Sleep(1000);
                cout << "FINAL SCORE: ";
                Sleep(500);
                cout << timeLeft * lives;
                Sleep(5000);
                level += 2;
                system("cls");
                cout << "PROCEED? (Y/N)" << endl;
                cin.clear();
                cin.ignore(100, '\n');
                string nextlvl;
                cin >> nextlvl;
                if (toupper(nextlvl[0]) == 'Y') {
                    Game game(level);
                    game.run();
                    break;
                }
                else {
                    gameOver = true;
                }
            }
        }
    }
};

void settings() {
    int sec; // initialises an integer to determine position of "change player skin" option in settings list
    if (level > 1) {
        sec = 2;
        cout << "1. Adjust level\n";
    }
    else {
        sec = 1;
    }
    cout << sec << ". Change player skin";
    cout << "\nMake your choice: ";
    char set;
    cin >> set;
    if (set == '1' && level > 1) {
        cout << "   1. Easy\n   2. Medium\n   3. Hard\n";
        int newlvl;
        cin >> newlvl;
        switch (newlvl) {
        case 1:
            level = 1;
            break;
        case 2:
            level = 3;
            break;
        case 3:
            level = 5;
            break;
        }
    }
    else if (set == '1' && level <= 1 || set == '2' && sec == 2) {
        cout << "\nEnter new player char: ";
        char newplyr;
        cin >> newplyr;
        PLAYER = newplyr;
        cout << "\nUpdated player skin!";
    }
    else {
        cout << "Invalid choice. Try again.";
    }
    Sleep(500);
    system("cls");
}

// Main function
int main() {
    srand(static_cast<unsigned>(time(0)));
    bool quit = false;
    while (!quit) {
        system("cls");
        cout << "=== Maze Game ===\n  1. Start Game\n  2. Settings\n  3. Quit\nEnter your choice: ";

        string choice;
        cin >> choice;

        if (choice == "1") {
            Game game(level);
            game.run();
        }
        else if (choice == "2") {
            settings();
        }
        else if (choice == "3") {
            quit = true;
            cout << "Goodbye!\n";
        }
        else {
            cout << "Invalid choice. Try again.\n";
            Sleep(150);
        }
    }

    return 0;
}
