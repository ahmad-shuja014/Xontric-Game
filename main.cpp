#include <SFML/Graphics.hpp>
#include<iostream>
#include<fstream>
#include<cstdlib>
#include<time.h>
#include <SFML/Audio.hpp>
#include<cmath> // using it to use cos and sin for the circle movement 


using namespace std;
using namespace sf;

const int gridRows = 25;
const int gridCols = 40;
int tileSize = 18;
int enemySpeedIncrease = 0;
int gameGrid[gridRows][gridCols] = { 0 };
bool MultiplayerMode = false;
sf::Clock powerClock;
bool isPowerActive = false;
int powerOwner = 0; // 1 = player1, 2 = player2


struct ScoreOfPlayer {
    string name;
    int score;
    int time;

};

// Plain data structure (no constructor, no member functions)
struct Enemy {
    int posX, posY, velocityX, velocityY;
    float centerX, centerY; // circle center

    float angle;            // angle for circular motion
    bool useCircularMovement;
    bool useSinMovement;
};

// Replaces the old constructor
void initEnemy(Enemy& e) {
    e.posX = e.posY = 300;
    e.velocityX = 4 - rand() % 8;
    e.velocityY = 4 - rand() % 8;
    e.centerX = 0;
    e.centerY = 0;
    e.angle = 0.0f;
    e.useCircularMovement = false;
    e.useSinMovement = false;
}

// Replaces Enemy::move()
void moveEnemy(Enemy& e) {

    e.posX += e.velocityX;
    if (gameGrid[e.posY / tileSize][e.posX / tileSize] == 1 || gameGrid[e.posY / tileSize][e.posX / tileSize] == 4 || gameGrid[e.posY / tileSize][e.posX / tileSize] == 3) {
        e.velocityX = -e.velocityX;
        e.posX += e.velocityX;
    }
    e.posY += e.velocityY;
    if (gameGrid[e.posY / tileSize][e.posX / tileSize] == 1 || gameGrid[e.posY / tileSize][e.posX / tileSize] == 4 || gameGrid[e.posY / tileSize][e.posX / tileSize] == 3) {
        e.velocityY = -e.velocityY;
        e.posY += e.velocityY;
    }

}

// Replaces Enemy::moveCircular()
void moveCircular(Enemy& e) {
    e.angle += 0.05f;
    int radius = 35;

    int newX = static_cast<int>(e.centerX + radius * cos(e.angle));
    int newY = static_cast<int>(e.centerY + radius * sin(e.angle));

    int tileX = newX / tileSize;
    int tileY = newY / tileSize;

    // Wall collision logic
    if (tileX < 0 || tileX >= gridCols || tileY < 0 || tileY >= gridRows || gameGrid[tileY][tileX] == 1 || gameGrid[tileY][tileX] == 4 || gameGrid[tileY][tileX] == 3) {
        e.angle += 3.14159f;  // Reverse direction on collision
        return;
    }

    e.posX = newX;
    e.posY = newY;
}

// Replaces Enemy::Movesinusodial()
void Movesinusodial(Enemy& e) {
    static float sineSpeed = 0.1f;
    e.angle += sineSpeed;

    int oldX = e.posX;
    e.posX += e.velocityX;
    e.posY = static_cast<int>(e.centerY + 35 * sin(e.angle)); // Oscillate up/down

    int tileX = e.posX / tileSize;
    int tileY = e.posY / tileSize;

    // Wall collision detection and horizontal bounce
    if (tileX < 0 || tileX >= gridCols || tileY < 0 || tileY >= gridRows || gameGrid[tileY][tileX] == 1 || gameGrid[tileY][tileX] == 4 || gameGrid[tileY][tileX] == 3) {
        e.velocityX = -e.velocityX;
        e.posX = oldX + e.velocityX; // bounce back
    }
}


void markTerritory(int row, int col) {
    // Ensure the position is within bounds and is an empty space (0)
    if (row < 0 || row >= gridRows || col < 0 || col >= gridCols || gameGrid[row][col] != 0) return;

    // Mark the space as part of the territory (-1)
    gameGrid[row][col] = -1;

    // Recursive calls in all four directions
    markTerritory(row - 1, col); // Up
    markTerritory(row + 1, col); // Down
    markTerritory(row, col - 1); // Left
    markTerritory(row, col + 1); // Right
}


void markTerritory2(int row, int col) {
    // Check boundaries
    if (row < 0 || row >= gridRows || col < 0 || col >= gridCols)
        return;

    // Only flood-fill empty space (0) or previously claimed area (3)
    if (gameGrid[row][col] != 0)
        return;

    gameGrid[row][col] = -3; // Mark as outside area

    // Recursive calls in 4 directions
    markTerritory2(row - 1, col); // up
    markTerritory2(row + 1, col); // down
    markTerritory2(row, col - 1); // left
    markTerritory2(row, col + 1); // right
}




void spawn_Enemey(Enemy enemies[], int& totalEnemies, sf::Clock& spawntime, const int maximun_enemies = 10) {
    if (spawntime.getElapsedTime().asSeconds() >= 20.0f) {
        int spawnCount = 0;
        while (spawnCount < 2 && totalEnemies < maximun_enemies) {
            bool validSpawn = false;
            int row, col;

            // Try up to 100 times to find a valid empty tile
            for (int i = 0; i < 100 && !validSpawn; ++i) {
                row = rand() % gridRows;
                col = rand() % gridCols;
                if (gameGrid[row][col] == 0) {
                    validSpawn = true;
                }
            }

            if (validSpawn) {
                enemies[totalEnemies].posX = col * tileSize + tileSize / 2;
                enemies[totalEnemies].posY = row * tileSize + tileSize / 2;

                // Randomize direction
                enemies[totalEnemies].velocityX = 4 - rand() % 8;
                enemies[totalEnemies].velocityY = 4 - rand() % 8;

                // Ensure velocity isn't 0
                if (enemies[totalEnemies].velocityX == 0) enemies[totalEnemies].velocityX = 1;
                if (enemies[totalEnemies].velocityY == 0) enemies[totalEnemies].velocityY = 1;

                totalEnemies++;
                spawnCount++;
            }
        }
        spawntime.restart();
    }
}
void updateScore2(int& playerScore, int& bonusCounter, int& tileCaptureThreshold, int& lastCapturedTiles) {
    int capturedTiles = 0;
    for (int i = 1; i < gridRows - 1; i++) {
        for (int j = 1; j < gridCols - 1; j++) {
            if (gameGrid[i][j] == 3) {
                capturedTiles++;
            }
        }
    }

    int newTilesCaptured = capturedTiles - lastCapturedTiles;
    lastCapturedTiles = capturedTiles;

    if (newTilesCaptured > 0) {
        int moveMultiplier = 1;
        if (newTilesCaptured > tileCaptureThreshold) {
            bonusCounter++;
            moveMultiplier = 2;
            if (bonusCounter >= 5) moveMultiplier = 4;
            if (bonusCounter >= 3) tileCaptureThreshold = 5;
        }

        playerScore += newTilesCaptured * moveMultiplier;
    }
}


void updateScore(int& playerScore, int& bonusCounter, int& tileCaptureThreshold, int& lastCapturedTiles) {
    int capturedTiles = 0;
    for (int i = 1; i < gridRows - 1; i++) {
        for (int j = 1; j < gridCols - 1; j++) {
            if (gameGrid[i][j] == 1 && (!MultiplayerMode)) {
                capturedTiles++;
            }
            if (gameGrid[i][j] == 4) {
                capturedTiles++;
            }
        }
    }

    int newTilesCaptured = capturedTiles - lastCapturedTiles;
    lastCapturedTiles = capturedTiles;

    if (newTilesCaptured > 0) {
        int moveMultiplier = 1;
        if (newTilesCaptured > tileCaptureThreshold) {
            bonusCounter++;
            moveMultiplier = 2;
            if (bonusCounter >= 5) moveMultiplier = 4;
            if (bonusCounter >= 3) tileCaptureThreshold = 5;
        }

        playerScore += newTilesCaptured * moveMultiplier;
    }
}

void enemey_speed_increase(Enemy enemies[], int totalEnemies, sf::Clock& enemySpeedClock) {
    if (enemySpeedIncrease < 4) {
        if (enemySpeedClock.getElapsedTime().asSeconds() >= 20.0f) {
            for (int i = 0; i < totalEnemies; i++) {
                if (enemies[i].velocityX > 0) {
                    enemies[i].velocityX += 1;
                }
                else {
                    enemies[i].velocityX -= 1;
                }
                if (enemies[i].velocityY > 0) {
                    enemies[i].velocityY += 1;
                }
                else {
                    enemies[i].velocityY -= 1;
                }
            }
            enemySpeedClock.restart();
            enemySpeedIncrease++;
        }
    }
}

int select_level(RenderWindow& window) {
    Texture menuTexture;
    if (!menuTexture.loadFromFile("images/pyramids.jpg")) return 0;
    Sprite menuBackground(menuTexture);
    menuBackground.setScale(float(gridCols * tileSize) / menuTexture.getSize().x, float(gridRows * tileSize) / menuTexture.getSize().y);

    Font menuFont;
    if (!menuFont.loadFromFile("04B_30__.TTF")) return 0;

    Text EasyButton("Easy", menuFont, 40);
    Text MediumButton("Medium", menuFont, 40);
    Text HardButton("Hard", menuFont, 40);
    Text ContinuousButton("Continuous", menuFont, 40);
    Text MainMenu("Back", menuFont, 40);
    MainMenu.setFillColor(Color::Yellow);

    EasyButton.setPosition(300, 145);
    MediumButton.setPosition(276, 210);
    HardButton.setPosition(300, 280);
    ContinuousButton.setPosition(230, 340);
    MainMenu.setPosition(20, 400);

    while (window.isOpen()) {
        Event event;
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed)
                window.close();

            Vector2f mouseWorldPos = window.mapPixelToCoords(Mouse::getPosition(window));

            if (event.type == Event::MouseButtonPressed && event.mouseButton.button == Mouse::Left) {
                if (EasyButton.getGlobalBounds().contains(mouseWorldPos)) return 1;
                if (MediumButton.getGlobalBounds().contains(mouseWorldPos)) return 2;
                if (HardButton.getGlobalBounds().contains(mouseWorldPos)) return 3;
                if (ContinuousButton.getGlobalBounds().contains(mouseWorldPos)) return 4;
                if (MainMenu.getGlobalBounds().contains(mouseWorldPos)) return 0;
            }
        }

        window.clear();
        window.draw(menuBackground);
        window.draw(EasyButton);
        window.draw(MediumButton);
        window.draw(HardButton);
        window.draw(ContinuousButton);
        window.draw(MainMenu);
        window.display();
    }

    return 0;
}
int end_menuFor2players(RenderWindow& window, int score1, int score2) {
    sf::SoundBuffer buffer;
    if (!buffer.loadFromFile("sounds/gameover.wav")) {

    }
    sf::Sound gameOverSound;
    gameOverSound.setBuffer(buffer);
    gameOverSound.play();
    Texture menuTexture1;
    if (!menuTexture1.loadFromFile("images/endmenu.jpg"));
    Sprite menuBackground1(menuTexture1);
    menuBackground1.setScale(float(gridCols * tileSize) / menuTexture1.getSize().x, float(gridRows * tileSize) / menuTexture1.getSize().y);
    Texture menuTexture;

    if (!menuTexture.loadFromFile("images/gameover.png")) return 0;
    Sprite menuBackground(menuTexture);
    menuBackground.setPosition(120, 20);

    Font menuFont;
    if (!menuFont.loadFromFile("04B_30__.TTF")) return 0;

    Text backButton("Menu", menuFont, 30);
    backButton.setPosition(20, 400);
    backButton.setFillColor(Color::Yellow);

    Text Player1Win("Player 1 is the Winner", menuFont, 30);

    Text Player2Win("Player 2 is the Winner", menuFont, 30);


    Player1Win.setPosition(90, 200);
    Player2Win.setPosition(90, 200);
    Player1Win.setFillColor(Color::White);
    Player2Win.setFillColor(Color::White);

    while (window.isOpen()) {
        Event event;
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed)
                window.close();

            Vector2f mouseWorldPos = window.mapPixelToCoords(Mouse::getPosition(window));

            if (event.type == Event::MouseButtonPressed && event.mouseButton.button == Mouse::Left) {
                if (backButton.getGlobalBounds().contains(mouseWorldPos)) {
                    return 1; // Goes back to menu
                }
            }
        }

        // Draw the background first
        window.clear();
        window.draw(menuBackground1);
        window.draw(menuBackground);

        // Display the respective winner message
        if (score1 > score2) {
            window.draw(Player1Win);
        }
        else {
            window.draw(Player2Win);
        }

        window.draw(backButton);
        window.display();
    }
    return 0;
}


int end_menu(RenderWindow& window, int score) {
    sf::SoundBuffer buffer;
    if (!buffer.loadFromFile("sounds/gameover.wav")) {

    }
    sf::Sound gameOverSound;
    gameOverSound.setBuffer(buffer);
    gameOverSound.play();
    Texture menuTexture1;
    if (!menuTexture1.loadFromFile("images/endmenu.jpg"));
    Sprite menuBackground1(menuTexture1);
    menuBackground1.setScale(float(gridCols * tileSize) / menuTexture1.getSize().x,
        float(gridRows * tileSize) / menuTexture1.getSize().y);

    Texture menuTexture;
    if (!menuTexture.loadFromFile("images/gameover.png")) return 0;
    Sprite menuBackground(menuTexture);
    menuBackground.setPosition(120, 20);

    Font menuFont;
    if (!menuFont.loadFromFile("04B_30__.TTF")) return 0;

    Text backButton("Menu", menuFont, 30);
    backButton.setPosition(20, 400);
    backButton.setFillColor(Color::Yellow);

    Text scoreText;
    scoreText.setFont(menuFont);
    scoreText.setCharacterSize(30);
    scoreText.setFillColor(Color::Yellow);
    scoreText.setString("Score: " + std::to_string(score));
    scoreText.setPosition(229, 190);

    // Load existing top scores to check if it's a new high score
    struct ScoreOfPlayer {
        std::string name;
        int score;
        int time;
    };

    ScoreOfPlayer scores[5];
    int count = 0;
    bool newHighScore = false;

    std::ifstream inFile("score.txt");
    if (inFile.is_open()) {
        while (count < 5 && inFile >> scores[count].name >> scores[count].score >> scores[count].time) {
            count++;
        }
        inFile.close();

        // New high score if:
        // 1. Fewer than 5 scores are stored (score.txt has space)
        // 2. OR the score is higher than the lowest score in top 5
        if (count < 5) {
            newHighScore = true;
        }
        else {
            for (int i = 0; i < count; i++) {
                if (score > scores[i].score) {
                    newHighScore = true;
                    break;
                }
            }
        }
    }
    else {
        // If file doesn't exist, treat it as a new high score
        newHighScore = true;
    }

    // Prepare the "New High Score!" text
    Text newHighScoreText;
    if (newHighScore) {
        newHighScoreText.setFont(menuFont);
        newHighScoreText.setCharacterSize(30);
        newHighScoreText.setFillColor(Color::Red);
        newHighScoreText.setString("New High Score!");
        newHighScoreText.setPosition(190, 250);
    }

    while (window.isOpen()) {
        Event event;
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed)
                window.close();

            Vector2f mouseWorldPos = window.mapPixelToCoords(Mouse::getPosition(window));

            if (event.type == Event::MouseButtonPressed && event.mouseButton.button == Mouse::Left) {
                if (backButton.getGlobalBounds().contains(mouseWorldPos)) {
                    return 1;
                }
            }
        }
        window.clear();
        window.draw(menuBackground1);
        window.draw(menuBackground);
        window.draw(scoreText);
        if (newHighScore) window.draw(newHighScoreText);
        window.draw(backButton);
        window.display();
    }

    return 0;
}


void SaveScore(string& playerName, int playerScore, int playerTime) {
    ScoreOfPlayer scores[6];
    int count = 0;

    ifstream inFile("score.txt");
    if (inFile.is_open()) {
        while (count < 5 && inFile >> scores[count].name >> scores[count].score >> scores[count].time) {
            count++;
        }
        inFile.close();
    }

    scores[count].name = playerName;
    scores[count].score = playerScore;
    scores[count].time = playerTime;
    count++;

    // Sort by score only (descending)
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (scores[j].score < scores[j + 1].score) {
                swap(scores[j], scores[j + 1]);
            }
        }
    }

    std::ofstream outFile("score.txt");
    if (outFile.is_open()) {
        for (int i = 0; i < count && i < 5; i++) {
            outFile << scores[i].name << " " << scores[i].score << " " << scores[i].time << "\n";
        }
        outFile.close();
    }
}

void takename(RenderWindow& window, string& PlayerName) {
    Texture menuTexture1;
    if (!menuTexture1.loadFromFile("images/endmenu.jpg"));
    Sprite menuBackground1(menuTexture1);
    menuBackground1.setScale(float(gridCols * tileSize) / menuTexture1.getSize().x, float(gridRows * tileSize) / menuTexture1.getSize().y);
    Font font;
    PlayerName = "";
    if (!(font.loadFromFile("04B_30__.TTF"))) {
        return;
    }
    Text prompt("Enter your name: ", font, 50);
    prompt.setPosition(30, 150);
    prompt.setFillColor(Color::White);

    Text inputText("", font, 50);
    inputText.setPosition(280, 260);
    inputText.setFillColor(Color::Yellow);
    bool nameEntered = false;

    while (window.isOpen() && (!nameEntered)) {
        Event event;
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed) {
                window.close();
                return;
            }
            if (event.type == Event::TextEntered) {
                if (event.text.unicode == '\b') { // Backspace
                    if (!PlayerName.empty()) {
                        PlayerName.pop_back();
                    }
                }
                else if (event.text.unicode == '\r') { // Enter key
                    if (!PlayerName.empty()) {
                        nameEntered = true;
                    }
                }
                else if (event.text.unicode < 128 && isprint(event.text.unicode)) {
                    if (PlayerName.size() < 15) { // Limit name length
                        PlayerName += static_cast<char>(event.text.unicode);
                    }
                }
                inputText.setString(PlayerName);
            }
        }

        window.clear();
        window.draw(menuBackground1);
        window.draw(prompt);
        window.draw(inputText);
        window.display();
    }

}
void ShowLeaderBoard(RenderWindow& window) {
    Texture menuTexture;
    if (!menuTexture.loadFromFile("images/space.jpg")) return;
    Sprite menuBackground(menuTexture);
    menuBackground.setScale(float(gridCols * tileSize) / menuTexture.getSize().x, float(gridRows * tileSize) / menuTexture.getSize().y);
    Font font;
    if (!font.loadFromFile("04B_30__.TTF")) return;

    ScoreOfPlayer scores[5];
    int count = 0;

    ifstream inFile("score.txt");
    if (inFile.is_open()) {
        while (count < 5 && inFile >> scores[count].name >> scores[count].score >> scores[count].time) {
            count++;
        }
        inFile.close();
    }

    Text title("Leaderboard - Top 5 Scores", font, 40);
    title.setFillColor(Color::Yellow);
    title.setPosition(50, 50);

    Text backButton("Back", font, 30);
    backButton.setFillColor(Color::Yellow);
    backButton.setPosition(20, 400);

    Text scoreText("", font, 20);
    scoreText.setFillColor(Color::Red);

    while (window.isOpen()) {
        Event event;
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed)
                window.close();

            Vector2f mousePos = window.mapPixelToCoords(Mouse::getPosition(window));
            if (event.type == Event::MouseButtonPressed && event.mouseButton.button == Mouse::Left) {
                if (backButton.getGlobalBounds().contains(mousePos)) return;
            }
        }

        window.clear();

        window.draw(menuBackground);
        window.draw(title);
        window.draw(backButton);

        for (int i = 0; i < count; i++) {
            std::string entry = std::to_string(i + 1) + ". " + scores[i].name + " - Score: " +
                std::to_string(scores[i].score) + " | Time: " +
                std::to_string(scores[i].time) + "s";
            scoreText.setString(entry);
            scoreText.setPosition(100, 120 + i * 50);
            window.draw(scoreText);
        }


        window.display();
    }
}

void powerup(int score, int& powerCount, int& nextPowerScore) {
    while (score >= nextPowerScore) {
        powerCount++;
        nextPowerScore += 30; // Next threshold every +30 points
    }
}

int Show_Menu(RenderWindow& window, int& gameType) {

    sf::Music menuMusic;
    if (!menuMusic.openFromFile("sounds/main menu.wav")) {
        std::cout << "Error loading main menu.wav (check the sounds folder)" << std::endl;
    }
    else {
        menuMusic.setLoop(true);
        menuMusic.play();
    }

    // Main menu button click sound effect (WAV)
    // static so the click keeps playing even after this function returns (Start / 2 Player / Exit)
    static sf::SoundBuffer menuClickBuffer;
    if (!menuClickBuffer.loadFromFile("sounds/menuclick.wav")) {
        std::cout << "Error loading menuclick.wav" << std::endl;
    }
    static sf::Sound menuClickSound;
    menuClickSound.setBuffer(menuClickBuffer);
    menuClickSound.setVolume(100);

    Texture menuTexture;
    if (!menuTexture.loadFromFile("images/jungle.jpg")) return 0;
    Sprite menuBackground(menuTexture);
    menuBackground.setScale(float(gridCols * tileSize) / menuTexture.getSize().x, float(gridRows * tileSize) / menuTexture.getSize().y);

    Font menuFont;
    if (!menuFont.loadFromFile("04B_30__.TTF")) return 0;

    Text startButton("Start Game", menuFont, 30);
    Text selectLevelButton("Select Level", menuFont, 30);
    Text exitButton("Exit", menuFont, 30);
    Text LeaderBoard("High Scores", menuFont, 30);
    Text Multiplayer("2 Player Mode", menuFont, 30);


    startButton.setPosition(230, 120);
    Multiplayer.setPosition(210, 180);
    selectLevelButton.setPosition(230, 240);
    LeaderBoard.setPosition(230, 300);
    exitButton.setPosition(315, 370);

    int levelSelected = 0;

    while (window.isOpen()) {
        Event event;
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed)
                window.close();

            Vector2f mouseWorldPos = window.mapPixelToCoords(Mouse::getPosition(window));    // if mouse coordinates == to any button respecctive function will be called

            if (event.type == Event::MouseButtonPressed && event.mouseButton.button == Mouse::Left) {
                if (startButton.getGlobalBounds().contains(mouseWorldPos)) {
                    menuClickSound.play();
                    gameType = 1;
                    return levelSelected;  // Return immediately
                }
                if (Multiplayer.getGlobalBounds().contains(mouseWorldPos)) {
                    menuClickSound.play();
                    gameType = 2;
                    return levelSelected;  // Return immediately
                }
                if (selectLevelButton.getGlobalBounds().contains(mouseWorldPos)) {
                    menuClickSound.play();
                    levelSelected = select_level(window);
                }
                if (exitButton.getGlobalBounds().contains(mouseWorldPos)) {
                    menuClickSound.play();
                    window.close();
                }
                if (LeaderBoard.getGlobalBounds().contains(mouseWorldPos)) {
                    menuClickSound.play();
                    ShowLeaderBoard(window);
                }
            }

        }

        window.clear();    // drawing buttons
        window.draw(menuBackground);
        window.draw(startButton);
        window.draw(selectLevelButton);
        window.draw(exitButton);
        window.draw(LeaderBoard);
        window.draw(Multiplayer);
        window.display();
    }
    return 0;
}
void MultiPlayerGame(RenderWindow& gameWindow, int totalEnemies, int selectedLevel) {
    Texture menuTexture;
    if (!menuTexture.loadFromFile("images/Gameplay1.jpg"));
    Sprite menuBackground(menuTexture);
    menuBackground.setScale(float(gridCols * tileSize) / menuTexture.getSize().x, float(gridRows * tileSize) / menuTexture.getSize().y);

    Texture tileTexture, enemyTexture, tile2Texture, tileWall;
    enemyTexture.loadFromFile("images/enemy.png");
    tileTexture.loadFromFile("images/tiles.png");
    sf::SoundBuffer deadBuffer;
    if (!deadBuffer.loadFromFile("sounds/dead.wav")) {
        std::cout << "Error loading dead.wav" << std::endl;
    }
    sf::Sound deadSound;
    deadSound.setBuffer(deadBuffer);
    deadSound.setVolume(100);  // Max volume

    tile2Texture.loadFromFile("images/tiles.png");
    Sprite tilesprite(tileTexture), enemysprite(enemyTexture), tile2sprite(tile2Texture), Wallsprite(tileWall);
    enemysprite.setOrigin(20, 20);
    //music
    sf::Music gameMusic;
    gameMusic.setVolume(65);
    Music powerupMusic;
    powerupMusic.setVolume(100);
    if (!powerupMusic.openFromFile("sounds/powerup.wav")) {
        cout << "Error";
    }
    if (!gameMusic.openFromFile("sounds/8-bit-retro-game-music-233964.wav")) {
        std::cout << "Error loading game sound!" << std::endl;
    }
    else {
        gameMusic.setLoop(true);
        gameMusic.play();
    }
    SoundBuffer collectBuffer;
    Sound collecting1;
    Sound collecting2;


    // Load sound buffer once
    if (!collectBuffer.loadFromFile("sounds/collecting.wav")) {
        std::cout << "Error loading collecting.wav" << std::endl;
    }

    // Assign the buffer to both sounds
    collecting1.setBuffer(collectBuffer);
    collecting2.setBuffer(collectBuffer);

    // Optional: Adjust pitch or volume
    collecting1.setPitch(2.5f);
    collecting2.setPitch(2.5f);
    Enemy enemies[10];
    for (int i = 0; i < 10; i++) {
        initEnemy(enemies[i]);
    }
    Text scoreText1;
    bool GameisRunningForBoth = true;
    bool GameisRunningFor1 = true;
    int playerScore = 0; int bonusCounter = 0; int tileCaptureThreshold = 10;
    int player2Score = 0; int bonus2Counter = 0; int tileCapture2Threshold = 10;
    int lastCapturedTiles = 0;
    int lastCaptured2Tiles = 0;
    bool GameisRunningFor2 = true;
    bool player1LeftTerritory = false;
    bool player2LeftTerritory = false;
    int playerX = gridCols - 10, playerY = 0, playerDirectionX = 0, playerDirectionY = 0;
    int player2X = 10, player2Y = 0, playerDirection2X = 0, playerDirection2Y = 0;
    float moveTimer = 0, moveDelay = 0.07;
    sf::Clock gameClock;
    Clock moveClock;
    sf::Clock enemyspeedclock;
    sf::Clock spawnEnemyClock;
    int powerCount = 0;
    int nextPowerScore = 50;
    int powerCount2 = 0;
    int nextPowerScore2 = 50;
    Text scoreText2;
    Text powerText;
    Text powerText2;
    Font font;
    Text timerText;
    MultiplayerMode = true;
    if (!font.loadFromFile("04B_30__.TTF")) {
        std::cout << "Failed to load font!" << std::endl;
    }

    scoreText1.setFont(font);
    scoreText1.setCharacterSize(17);
    scoreText1.setFillColor(sf::Color::White);
    scoreText1.setPosition(580, 0);
    powerText.setFont(font);
    powerText.setCharacterSize(17);
    powerText.setFillColor(sf::Color::Yellow);
    powerText.setPosition(449, 0);

    timerText.setFont(font);
    timerText.setCharacterSize(15);
    timerText.setFillColor(sf::Color::Red);
    timerText.setPosition(300, 0);

    scoreText2.setFont(font);
    scoreText2.setCharacterSize(17);
    scoreText2.setFillColor(sf::Color::White);
    scoreText2.setPosition(150, 0);

    powerText2.setFont(font);
    powerText2.setCharacterSize(17);
    powerText2.setFillColor(sf::Color::Yellow);
    powerText2.setPosition(10, 0); // Top-left

    // Initialize game grid
    for (int i = 0; i < gridRows; i++) {
        for (int j = 0; j < gridCols; j++) {
            if (i == 0 || j == 0 || i == gridRows - 1 || j == gridCols - 1)
                gameGrid[i][j] = 1;
            else
                gameGrid[i][j] = 0;
        }
    }
    while (gameWindow.isOpen()) {

        float elapsedTime = moveClock.getElapsedTime().asSeconds();
        if (isPowerActive && powerClock.getElapsedTime().asSeconds() >= 3.0f) {
            isPowerActive = false;
        }
        if (isPowerActive) {
            for (int i = 0; i < totalEnemies; i++) {
                int enemyGridX = enemies[i].posX / tileSize;
                int enemyGridY = enemies[i].posY / tileSize;

                // Player 1 collision check
                if (enemyGridX == playerX && enemyGridY == playerY && GameisRunningFor1) {
                    deadSound.play();
                    GameisRunningFor1 = false;

                }

                // Player 2 collision check
                if (enemyGridX == player2X && enemyGridY == player2Y && GameisRunningFor2) {
                    deadSound.play();
                    GameisRunningFor2 = false;

                }
            }

            // If both players are dead, stop the game
            if (!GameisRunningFor1 && !GameisRunningFor2) {
                deadSound.play();
                GameisRunningForBoth = false;
            }
        }


        if (gameClock.getElapsedTime().asSeconds() > 30.0f) {
            for (int i = 0; i < totalEnemies / 2; i++) {
                // we have to selcet between the two movements randomly for the half of the enemies

                if (i % 2 == 0) {
                    if (!enemies[i].useCircularMovement) {
                        enemies[i].useCircularMovement = true;
                        enemies[i].centerX = enemies[i].posX;
                        enemies[i].centerY = enemies[i].posY;
                        enemies[i].angle = 0.0f;
                    }

                }
                else {

                    if (!enemies[i].useSinMovement) {
                        enemies[i].useSinMovement = true;
                        enemies[i].centerY = enemies[i].posY;


                    }
                }

            }
        }
        moveClock.restart();
        moveTimer += elapsedTime;

        Event event;
        while (gameWindow.pollEvent(event)) {
            if (event.type == Event::Closed)
                gameWindow.close();
        }
        Time elapsed = gameClock.getElapsedTime();
        int secondsElapsed = static_cast<int>(elapsed.asSeconds());
        timerText.setString("Time: " + std::to_string(secondsElapsed) + "s");
        scoreText1.setString("Score: " + std::to_string(playerScore));
        scoreText2.setString("Score: " + std::to_string(player2Score));
        powerText.setString("Powers: " + std::to_string(powerCount));
        powerText2.setString("Powers: " + std::to_string(powerCount2));
        if (!GameisRunningForBoth) {
            enemySpeedIncrease = 0;
            gameMusic.stop();
            end_menuFor2players(gameWindow, playerScore, player2Score);// will display end menu here and declare the winner
            break;
        }
        // Handle input for player 2
        if (Keyboard::isKeyPressed(Keyboard::A)) {
            playerDirection2X = -1;
            playerDirection2Y = 0;
        }
        if (Keyboard::isKeyPressed(Keyboard::D)) {
            playerDirection2X = 1;
            playerDirection2Y = 0;
        }
        if (Keyboard::isKeyPressed(Keyboard::S)) {
            playerDirection2X = 0;
            playerDirection2Y = 1;
        }
        if (Keyboard::isKeyPressed(Keyboard::W)) {
            playerDirection2X = 0;
            playerDirection2Y = -1;
        }
        // Handle input for player 1
        if (Keyboard::isKeyPressed(Keyboard::Left)) {
            playerDirectionX = -1;
            playerDirectionY = 0;
        }
        if (Keyboard::isKeyPressed(Keyboard::Right)) {
            playerDirectionX = 1;
            playerDirectionY = 0;
        }
        if (Keyboard::isKeyPressed(Keyboard::Up)) {
            playerDirectionX = 0;
            playerDirectionY = -1;
        }
        if (Keyboard::isKeyPressed(Keyboard::Down)) {
            playerDirectionX = 0;
            playerDirectionY = 1;
        }
        // Player 1 activates power with Space
        if (GameisRunningFor1 && Keyboard::isKeyPressed(Keyboard::Space) && powerCount > 0 && !isPowerActive) {
            isPowerActive = true;
            powerupMusic.play();
            powerClock.restart();
            powerCount--;
            powerOwner = 1;
        }

        // Player 2 activates power with G
        if (GameisRunningFor2 && Keyboard::isKeyPressed(Keyboard::G) && powerCount2 > 0 && !isPowerActive) {
            isPowerActive = true;
            powerupMusic.play();
            powerClock.restart();
            powerCount2--;
            powerOwner = 2;
        }


        if (moveTimer > moveDelay) {
            // Player 1 movement and trail logic (only if not frozen by Player 2)
            if (!isPowerActive || powerOwner == 1) {
                playerX += playerDirectionX;
                playerY += playerDirectionY;

                if (gameGrid[playerY][playerX] == 2 || gameGrid[playerY][playerX] == -2) {
                    GameisRunningFor1 = false;
                }
                else if (gameGrid[playerY][playerX] == 0) {
                    gameGrid[playerY][playerX] = 2;
                    collecting1.play();
                }
            }

            // Player 2 movement and trail logic (only if not frozen by Player 1)
            if (!isPowerActive || powerOwner == 2) {
                player2X += playerDirection2X;
                player2Y += playerDirection2Y;

                if (gameGrid[player2Y][player2X] == -2 || gameGrid[player2Y][player2X] == 2) {
                    GameisRunningFor2 = false;
                }
                else if (gameGrid[player2Y][player2X] == 0) {
                    gameGrid[player2Y][player2X] = -2;
                    collecting2.play();
                }
            }

            // Determine if players are currently constructing
            bool isPlayer1Constructing = gameGrid[playerY][playerX] == 0;
            bool isPlayer2Constructing = gameGrid[player2Y][player2X] == 0;

            // Rule 1: Both collide while constructing
            if (playerX == player2X && playerY == player2Y && isPlayer1Constructing && isPlayer2Constructing) {
                deadSound.play();
                GameisRunningFor1 = false;

                GameisRunningFor2 = false;
                deadSound.play();
            }

            // Rule 3: Constructing player collides with idle player
            if (playerX == player2X && playerY == player2Y) {
                if (isPlayer1Constructing && !isPlayer2Constructing) {
                    deadSound.play();
                    GameisRunningFor1 = false;

                }
                else if (isPlayer2Constructing && !isPlayer1Constructing) {
                    deadSound.play();
                    GameisRunningFor2 = false;

                }
            }



            // Keep players in bounds
            if (playerX < 0) playerX = 0;
            if (playerX > gridCols - 1) playerX = gridCols - 1;
            if (playerY < 0) playerY = 0;
            if (playerY > gridRows - 1) playerY = gridRows - 1;

            if (player2X < 0) player2X = 0;
            if (player2X > gridCols - 1) player2X = gridCols - 1;
            if (player2Y < 0) player2Y = 0;
            if (player2Y > gridRows - 1) player2Y = gridRows - 1;

            moveTimer = 0;

            if (!GameisRunningFor1 && !GameisRunningFor2) {
                GameisRunningForBoth = false;

            }
        }

        if (!GameisRunningFor1) {
            playerX = playerY = 0;
        }
        if (!GameisRunningFor2) {
            player2X = player2Y = 0;
        }


        // move enemy
        if (!isPowerActive) { // Freeze all enemies when power is active
            for (int i = 0; i < totalEnemies; i++) {
                if (enemies[i].useCircularMovement)
                    moveCircular(enemies[i]);
                else if (enemies[i].useSinMovement)
                    Movesinusodial(enemies[i]);
                else
                    moveEnemy(enemies[i]);

                if (gameGrid[enemies[i].posY / tileSize][enemies[i].posX / tileSize] == 2) {
                    GameisRunningFor1 = false;
                }
                if (gameGrid[enemies[i].posY / tileSize][enemies[i].posX / tileSize] == -2) {
                    GameisRunningFor2 = false;
                }
                enemey_speed_increase(enemies, totalEnemies, enemyspeedclock);
            }
        }



        // spawning new enemy for continous mode 
        if (selectedLevel == 4) {
            if (totalEnemies >= 2 && totalEnemies <= 10) {
                spawn_Enemey(enemies, totalEnemies, spawnEnemyClock);
            }
        }




        // Player 1 reaches its own tile (4) or wall (1)
        if (gameGrid[playerY][playerX] == 4 || gameGrid[playerY][playerX] == 1) {
            playerDirectionX = playerDirectionY = 0;

            // check if Player 1 actually has a trail to close
            bool player1HasTrail = false;
            for (int i = 0; i < gridRows; i++) {
                for (int j = 0; j < gridCols; j++) {
                    if (gameGrid[i][j] == 2) player1HasTrail = true;
                }
            }

            for (int i = 0; i < totalEnemies; i++) {
                markTerritory(enemies[i].posY / tileSize, enemies[i].posX / tileSize);
            }
            for (int i = 0; i < gridRows; i++) {
                for (int j = 0; j < gridCols; j++) {
                    if (gameGrid[i][j] == -1) gameGrid[i][j] = 0;
                    else if (gameGrid[i][j] == 2) gameGrid[i][j] = 4; // Player 1 territory
                    else if (player1HasTrail && gameGrid[i][j] == 0) gameGrid[i][j] = 4; // fill the enclosed area (not reachable by enemies)
                }
            }
            updateScore(playerScore, bonusCounter, tileCaptureThreshold, lastCapturedTiles);
            powerup(playerScore, powerCount, nextPowerScore);
        }




        // Player 2 reaches its own tile (3) or wall (1)
        if (gameGrid[player2Y][player2X] == 3 || gameGrid[player2Y][player2X] == 1) {
            playerDirection2X = playerDirection2Y = 0;

            // check if Player 2 actually has a trail to close
            bool player2HasTrail = false;
            for (int i = 0; i < gridRows; i++) {
                for (int j = 0; j < gridCols; j++) {
                    if (gameGrid[i][j] == -2) player2HasTrail = true;
                }
            }

            for (int i = 0; i < totalEnemies; i++) {
                markTerritory2(enemies[i].posY / tileSize, enemies[i].posX / tileSize);
            }
            for (int i = 0; i < gridRows; i++) {
                for (int j = 0; j < gridCols; j++) {
                    if (gameGrid[i][j] == -3) gameGrid[i][j] = 0;       // outside area
                    else if (gameGrid[i][j] == -2) gameGrid[i][j] = 3;  // claimed territory
                    else if (player2HasTrail && gameGrid[i][j] == 0) gameGrid[i][j] = 3; // fill the enclosed area (not reachable by enemies)
                }
            }
            updateScore2(player2Score, bonus2Counter, tileCapture2Threshold, lastCaptured2Tiles);
            powerup(player2Score, powerCount2, nextPowerScore2);
        }
        // while building it player dies then its trail will be converted back to empty space which is represented by 0
        if (!GameisRunningFor1) {
            for (int i = 0; i < gridRows; ++i) {
                for (int j = 0; j < gridCols; ++j) {
                    if (gameGrid[i][j] == 2)
                        gameGrid[i][j] = 0;
                }
            }
        }
        if (!GameisRunningFor2) {
            for (int i = 0; i < gridRows; ++i) {
                for (int j = 0; j < gridCols; ++j) {
                    if (gameGrid[i][j] == -2)
                        gameGrid[i][j] = 0;
                }
            }
        }







        gameWindow.clear();
        gameWindow.draw(menuBackground);
        for (int i = 0; i < gridRows; i++) {
            for (int j = 0; j < gridCols; j++) {
                int value = gameGrid[i][j];

                if (value == 0) continue;

                if (value == 1) {
                    tilesprite.setTextureRect(IntRect(0, 0, tileSize, tileSize)); // Wall
                    tilesprite.setPosition(j * tileSize, i * tileSize);
                    gameWindow.draw(tilesprite);
                }
                else if (value == 2) {
                    tilesprite.setTextureRect(IntRect(54, 0, tileSize, tileSize)); // Player 1 trail
                    tilesprite.setPosition(j * tileSize, i * tileSize);
                    gameWindow.draw(tilesprite);
                }
                else if (value == 4) {
                    tilesprite.setTextureRect(IntRect(36, 0, tileSize, tileSize)); // Player 1 territory
                    tilesprite.setPosition(j * tileSize, i * tileSize);
                    gameWindow.draw(tilesprite);
                }
                else if (value == -2) {
                    tile2sprite.setTextureRect(IntRect(72, 0, tileSize, tileSize)); // Player 2 trail
                    tile2sprite.setPosition(j * tileSize, i * tileSize);
                    gameWindow.draw(tile2sprite);
                }
                else if (value == 3) {
                    tile2sprite.setTextureRect(IntRect(18, 0, tileSize, tileSize)); // Player 2 territory
                    tile2sprite.setPosition(j * tileSize, i * tileSize);
                    gameWindow.draw(tile2sprite);
                }
            }
        }


        // Draw player 1
        tilesprite.setTextureRect(IntRect(90, 0, tileSize, tileSize)); // Use a distinct tile
        tilesprite.setPosition(playerX * tileSize, playerY * tileSize);
        gameWindow.draw(tilesprite);

        // Draw player 2
        tile2sprite.setTextureRect(IntRect(108, 0, tileSize, tileSize)); // Another distinct tile
        tile2sprite.setPosition(player2X * tileSize, player2Y * tileSize);
        gameWindow.draw(tile2sprite);

        enemysprite.rotate(10);
        for (int i = 0; i < totalEnemies; i++) {
            enemysprite.setPosition(enemies[i].posX, enemies[i].posY);
            gameWindow.draw(enemysprite);
        }
        gameWindow.draw(scoreText1);
        gameWindow.draw(scoreText2);
        gameWindow.draw(powerText);
        gameWindow.draw(powerText2);
        gameWindow.draw(timerText);
        gameWindow.display();

    }
    return;

}
int runGame(RenderWindow& gameWindow, int totalEnemies, int selectedLevel, string& playerName) {
    srand(time(0));
    Texture menuTexture;
    if (!menuTexture.loadFromFile("images/Gameplay1.jpg"));
    Sprite menuBackground(menuTexture);
    menuBackground.setScale(float(gridCols * tileSize) / menuTexture.getSize().x, float(gridRows * tileSize) / menuTexture.getSize().y);
    Texture tileTexture, enemyTexture;
    tileTexture.loadFromFile("images/tiles.png");
    enemyTexture.loadFromFile("images/enemy.png");
    sf::SoundBuffer deadBuffer;
    if (!deadBuffer.loadFromFile("sounds/dead.wav")) {
        std::cout << "Error loading dead.wav" << std::endl;
    }
    sf::Sound deadSound;
    deadSound.setBuffer(deadBuffer);
    deadSound.setVolume(100);  // Max volume

    sf::Music collectSound;
    if (!collectSound.openFromFile("sounds/collecting.wav")) {
        cout << "Error";

    }
    Music powerupMusic;
    powerupMusic.setVolume(100);
    if (!powerupMusic.openFromFile("sounds/powerup.wav")) {
        cout << "Error";
    }



    collectSound.setPitch(2.50f);



    Sprite tileSprite(tileTexture), enemySprite(enemyTexture);
    enemySprite.setOrigin(20, 20);

    sf::Music gameMusic;
    gameMusic.setVolume(65);
    if (!gameMusic.openFromFile("sounds/8-bit-retro-game-music-233964.wav")) {
        std::cout << "Error loading game sound!" << std::endl;
    }
    else {
        gameMusic.setLoop(true);
        gameMusic.play();
    }

    Enemy enemies[10];
    for (int i = 0; i < 10; i++) {
        initEnemy(enemies[i]);
    }


    bool isGameRunning = true;
    int playerX = 10, playerY = 0, playerDirectionX = 0, playerDirectionY = 0;
    float moveTimer = 0, moveDelay = 0.07;
    int moves_count = 0;
    bool building = false;
    int lastCapturedTiles = 0;
    Clock moveClock;
    int tile_count1 = 0;
    int totalTiles = gridCols * gridRows;

    sf::Clock enemyspeedclock;
    sf::Clock patternClock;
    sf::Clock gameClock;
    sf::Clock spawnEnemyClock;

    sf::Font font;
    sf::Text timerText;

    sf::Text moveText;
    int powerCount = 0;
    int nextPowerScore = 50;
    bool powerActive = false;
    sf::Clock powerClock;
    sf::Text powerText;
    int playerScore = 0;
    int bonusCounter = 0;
    int tileCaptureThreshold = 10; // Start with 10
    sf::Text scoreText;
    MultiplayerMode = false;

    if (!font.loadFromFile("04B_30__.TTF")) {
        std::cout << "Failed to load font!" << std::endl;
    }

    // Timer display setup
    timerText.setFont(font);
    timerText.setCharacterSize(15);
    timerText.setFillColor(sf::Color::White);
    timerText.setPosition(550, 0);

    powerText.setFont(font);
    powerText.setCharacterSize(15);
    powerText.setFillColor(sf::Color::Yellow);
    powerText.setPosition(50, 0); // Top-left

    // Move counter display setup
    moveText.setFont(font);
    moveText.setCharacterSize(15);
    moveText.setFillColor(sf::Color::White);
    moveText.setPosition(250, 0);

    scoreText.setFont(font);
    scoreText.setCharacterSize(15);
    scoreText.setFillColor(sf::Color::White);
    scoreText.setPosition(400, 0);

    // Initialize game grid
    for (int i = 0; i < gridRows; i++) {
        for (int j = 0; j < gridCols; j++) {
            if (i == 0 || j == 0 || i == gridRows - 1 || j == gridCols - 1)
                gameGrid[i][j] = 1;
            else
                gameGrid[i][j] = 0;
        }
    }

    while (gameWindow.isOpen()) {
        float elapsedTime = moveClock.getElapsedTime().asSeconds();

        if (gameClock.getElapsedTime().asSeconds() > 30.0f) {
            for (int i = 0; i < totalEnemies / 2; i++) {
                if (i % 2 == 0) {
                    if (!enemies[i].useCircularMovement) {
                        enemies[i].useCircularMovement = true;
                        enemies[i].centerX = enemies[i].posX;
                        enemies[i].centerY = enemies[i].posY;
                        enemies[i].angle = 0.0f;
                    }
                }
                else {
                    if (!enemies[i].useSinMovement) {
                        enemies[i].useSinMovement = true;
                        enemies[i].centerY = enemies[i].posY;
                    }
                }
            }
        }

        moveClock.restart();
        moveTimer += elapsedTime;

        Event event;
        while (gameWindow.pollEvent(event)) {
            if (event.type == Event::Closed)
                gameWindow.close();
        }

        sf::Time elapsed = gameClock.getElapsedTime();
        int secondsElapsed = static_cast<int>(elapsed.asSeconds());
        timerText.setString("Time: " + std::to_string(secondsElapsed) + "s");
        moveText.setString("Moves: " + std::to_string(moves_count));
        scoreText.setString("Score: " + std::to_string(playerScore));

        if (!isGameRunning) {

            enemySpeedIncrease = 0;
            tile_count1 = 0;
            SaveScore(playerName, playerScore, secondsElapsed);
            return playerScore;
        }

        if (Keyboard::isKeyPressed(Keyboard::Left)) {
            playerDirectionX = -1;
            playerDirectionY = 0;
        }
        if (Keyboard::isKeyPressed(Keyboard::Right)) {
            playerDirectionX = 1;
            playerDirectionY = 0;
        }
        if (Keyboard::isKeyPressed(Keyboard::Up)) {
            playerDirectionX = 0;
            playerDirectionY = -1;
        }
        if (Keyboard::isKeyPressed(Keyboard::Down)) {
            playerDirectionX = 0;
            playerDirectionY = 1;
        }
        if (Keyboard::isKeyPressed(Keyboard::Space) && powerCount > 0 && !powerActive) {
            powerActive = true;
            powerupMusic.play();
            powerClock.restart();
            powerCount--;
        }

        if (moveTimer > moveDelay) {
            playerX += playerDirectionX;
            playerY += playerDirectionY;
            moveTimer = 0;

            if (playerX < 0) playerX = 0;
            if (playerX > gridCols - 1) playerX = gridCols - 1;
            if (playerY < 0) playerY = 0;
            if (playerY > gridRows - 1) playerY = gridRows - 1;

            if (gameGrid[playerY][playerX] == 2) {
                deadSound.play();
                isGameRunning = false;

            }

            if (gameGrid[playerY][playerX] == 0) {
                collectSound.play();
                if (!building) {
                    moves_count++;
                    building = true;


                }

                gameGrid[playerY][playerX] = 2;

            }
            else if (gameGrid[playerY][playerX] == 1 && building) {
                collectSound.stop();
                building = false;

            }
        }

        if (powerActive && powerClock.getElapsedTime().asSeconds() >= 3.0f) {
            powerActive = false;
            powerupMusic.stop();
        }

        for (int i = 0; i < gridRows; i++) {
            for (int j = 0; j < gridCols; j++) {
                if (gameGrid[i][j] == 1) {
                    tile_count1++;
                }
            }
        }

        if (tile_count1 == totalTiles) {
            isGameRunning = false;
            deadSound.play();
        }

        if (!powerActive) {
            for (int i = 0; i < totalEnemies; i++) {
                if (enemies[i].useCircularMovement)
                    moveCircular(enemies[i]);
                else if (enemies[i].useSinMovement)
                    Movesinusodial(enemies[i]);
                else
                    moveEnemy(enemies[i]);

                if (gameGrid[enemies[i].posY / tileSize][enemies[i].posX / tileSize] == 2) {
                    isGameRunning = false;
                    deadSound.play();
                }
            }
            enemey_speed_increase(enemies, totalEnemies, enemyspeedclock);
        }
        if (powerActive) {
            for (int i = 0; i < totalEnemies; i++) {
                int enemyGridX = enemies[i].posX / tileSize;
                int enemyGridY = enemies[i].posY / tileSize;

                if (enemyGridX == playerX && enemyGridY == playerY) {
                    isGameRunning = false;
                    deadSound.play();
                }
            }
        }

        if (selectedLevel == 4) {
            if (totalEnemies >= 2 && totalEnemies <= 10) {
                spawn_Enemey(enemies, totalEnemies, spawnEnemyClock);
            }
        }

        if (gameGrid[playerY][playerX] == 1) {
            playerDirectionX = playerDirectionY = 0;
            for (int i = 0; i < totalEnemies; i++) {
                markTerritory(enemies[i].posY / tileSize, enemies[i].posX / tileSize);
            }
            for (int i = 0; i < gridRows; i++) {
                for (int j = 0; j < gridCols; j++) {
                    if (gameGrid[i][j] == -1) gameGrid[i][j] = 0;
                    else gameGrid[i][j] = 1;
                }
            }
            updateScore(playerScore, bonusCounter, tileCaptureThreshold, lastCapturedTiles);
            powerup(playerScore, powerCount, nextPowerScore);
        }

        // Render everything
        gameWindow.clear();
        gameWindow.draw(menuBackground);

        for (int i = 0; i < gridRows; i++) {
            for (int j = 0; j < gridCols; j++) {
                if (gameGrid[i][j] == 0) continue;
                if (gameGrid[i][j] == 1)
                    tileSprite.setTextureRect(IntRect(0, 0, tileSize, tileSize));
                if (gameGrid[i][j] == 2)
                    tileSprite.setTextureRect(IntRect(54, 0, tileSize, tileSize));
                tileSprite.setPosition(j * tileSize, i * tileSize);
                gameWindow.draw(tileSprite);
            }
        }

        tileSprite.setTextureRect(IntRect(36, 0, tileSize, tileSize));
        tileSprite.setPosition(playerX * tileSize, playerY * tileSize);
        gameWindow.draw(tileSprite);

        enemySprite.rotate(10);
        for (int i = 0; i < totalEnemies; i++) {
            enemySprite.setPosition(enemies[i].posX, enemies[i].posY);
            gameWindow.draw(enemySprite);
        }

        powerText.setString("Powers: " + std::to_string(powerCount));
        gameWindow.draw(powerText);
        gameWindow.draw(timerText);
        gameWindow.draw(moveText);
        gameWindow.draw(scoreText);

        gameWindow.display();
    }
    return 0;
}




int main() {
    srand(time(NULL));

    RenderWindow gameWindow(VideoMode(gridCols * tileSize, gridRows * tileSize), "Xonix Game");
    gameWindow.setFramerateLimit(60);
    int gameType = 0;

    while (gameWindow.isOpen()) {
        int selectedLevel = Show_Menu(gameWindow, gameType);
        string playerName;
        int choice = 1;
        int totalEnemies = 4;
        if (selectedLevel == 1) totalEnemies = 2;
        else if (selectedLevel == 2) totalEnemies = 4;
        else if (selectedLevel == 3) totalEnemies = 6;
        else if (selectedLevel == 4) totalEnemies = 2;

        if (gameType == 1) {
            takename(gameWindow, playerName);
            int score = runGame(gameWindow, totalEnemies, selectedLevel, playerName);
            end_menu(gameWindow, score);
        }
        else {
            MultiPlayerGame(gameWindow, totalEnemies, selectedLevel);

        }
        if (choice == 1) {
            continue;
        }
        else {
            break;
        }
    }

    return 0;
}