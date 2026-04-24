//24I-0573 _ Muhammad Mughees Tayyab _ cs-c
#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cmath>

using namespace std;
using namespace sf;

// Global constants
const int resolutionX = 960;       // Window width
const int resolutionY = 640;       // Window height
const int boxPixelsX = 32;         // Width of each grid cell
const int boxPixelsY = 32;         // Height of each grid cell
const int gameRows = resolutionY / boxPixelsY; // Total number of rows in the grid
const int gameColumns = resolutionX / boxPixelsX; // Total number of columns in the grid
const int MAX_BEES = 20;           // Maximum number of bees to spawn in the game

// Sprites and textures for different game entities
Texture beeTexture, honeycombTexture, playerTexture, bulletTexture, sprayCanTexture, hummingbirdTexture;
Sprite sprayCanSprite[3];   // Array for spray can sprites (3 types)
Sprite bulletSprite, playerSprite;  // Bullet and player sprites
RectangleShape greenLine;   // Green line as a barrier
Texture beehiveTexture;     // Texture for the beehive sprite
Sprite beehiveSprite;       

// Game state variables
bool bullet_exists = false;  // Track whether the bullet is currently on-screen
Clock bulletClock, sprayClock, beeSpawnClock, beeClock, hummingbirdClock; // Timers for various game events
float bullet_x, bullet_y;    // Position of the bullet
int sprayCanCount = 3;       // Number of spray cans available
int spraysLeft = 56;          // Total sprays left
int currentBeeCount = 0;     // Current number of bees in the game
int playerScore = 0;         // Player's score

// Flower-related variables (for spawning flowers in the game)
Texture flowerTexture;
Sprite flowers[MAX_BEES];    // Array to hold flower sprites
int flowerCount = 0;         // Count of flowers currently spawned

// Bee structure to represent each bee entity
struct Bee {
    Sprite sprite;               // Sprite for the bee
    sf::Texture beehiveTexture;  // Texture for the beehive
    bool alive;                  // Check if the bee is alive or not
    Sprite honeycomb;            // Sprite for the honeycomb when bee dies
    bool honeycombSpawned;       // Flag indicating whether the honeycomb is spawned
    bool movingRight;            // Direction of movement (true = moving right)
    float x, y;                  // Position of the bee
    float speed;                 // Speed of the bee's movement
    int honeycombTouchCount = 0; // Track the number of times the bee touches a honeycomb
};
Bee bees[MAX_BEES];  // Array to store bees

// Gunfire sound
sf::SoundBuffer gunfireBuffer;  // Sound buffer for gunfire sound effect
sf::Sound gunfireSound;         // Sound object for playing gunfire sound

// Hummingbird structure to represent the hummingbird entity
struct Hummingbird {
    float x, y;                  // Position of the hummingbird
    bool alive;                  // Check if the hummingbird is alive
    bool sick;                   // Track if the hummingbird is sick
    int sprayCount;              // Number of sprays left for the hummingbird
    Sprite sprite;               // Sprite for the hummingbird
    Vector2f direction;          // Direction in which the hummingbird is moving

    Hummingbird() : x(0), y(0), alive(true), sick(false), sprayCount(0), direction(0, 0) {}
};
Hummingbird hummingbird;  // Hummingbird instance

// Function declarations
void initializeBee(Bee& bee, bool startLeft);        // Initialize a bee at a specific position
void spawnBees();                                    // Spawn the bees in the game
void moveBees();                                     // Move the bees based on their direction
void moveBullet();                                   // Move the bullet when fired
void moveHummingbird();                              // Move the hummingbird based on user input or AI
void checkBulletCollision();                         // Check if the bullet collides with any objects
void checkHummingbirdCollision();                    // Check if the hummingbird collides with anything
void drawBees(RenderWindow& window);                 // Draw the bees on the screen
void drawHummingbird(RenderWindow& window);          // Draw the hummingbird on the screen
void displayStartScreen(RenderWindow& window);       // Display the start screen of the game
void checkBulletCollisionWithHoneycomb();            // Check if the bullet collides with a honeycomb
void spawnFlower(float x, bool isFirstBee);          // Spawn a flower at a specific position
void checkBeeCollisionAndCreateBeehive(sf::Texture &beehiveTexture); // Check collisions for bees and create a beehive if necessary
void initGunfireSound();                             // Initialize the gunfire sound
void drawFlowers(RenderWindow& window);              // Draw the flowers on the screen
void showLevelCompleted(RenderWindow& window, const Font& scoreFont, Text& scoreText, int nextLevel); // Show the level completed screen
void runLevel2(RenderWindow& window, const Font& scoreFont, Text& scoreText); // Run the game for level 2
void showGameCompletedScreen(RenderWindow& window, const Font& scoreFont, Text& scoreText); // Show the game completed screen
void spawnBeesWithSpeed(float speed);                // Spawn bees with varying speeds
void runLevel3(RenderWindow& window, const Font& scoreFont, Text& scoreText); // Run the game for level 3
void resetGameState();                               // Reset the game state when restarting the game



int main() {
    // Seed the random number generator using the current time to generate random numbers
    srand(static_cast<unsigned>(time(0)));

    // Create a window with specified resolution and title
    RenderWindow window(VideoMode(resolutionX, resolutionY), "Buzz Bombers", Style::Close | Style::Titlebar);
    window.setPosition(Vector2i(500, 200));  // Set the window's position on the screen

    // Create and initialize the spray gun sprite
    Sprite sprayGunSprite;

    // Set the texture for the spray can sprite
    for (int i = 0; i < 1; ++i) {
        sprayCanSprite[i].setTexture(sprayCanTexture);
    }

    // Position the spray gun sprite on the screen (bottom-right corner, above the blue line)
    sprayGunSprite.setPosition(
        resolutionX - sprayGunSprite.getGlobalBounds().width - 55.f,  // 20-pixel padding from the right
        6.f  // 20-pixel padding from the top
    );

    // Declare and load textures for various game elements (e.g., canisters, player, bullet, etc.)
    sf::Texture canisterReserveTexture, emptyCanTexture, firstDownTexture, secondDownTexture, 
                thirdDownTexture, fourthDownTexture, fifthDownTexture, sixthDownTexture, fullcanTextures;

    // Load textures from files
    if (!playerTexture.loadFromFile("Textures/spray.png") ||
        !bulletTexture.loadFromFile("Textures/bullet.png") ||
        !beeTexture.loadFromFile("Textures/Regular_bee.png") ||
        !honeycombTexture.loadFromFile("Textures/honeycomb.png") ||
        !sprayCanTexture.loadFromFile("Textures/spray.png") ||
        !hummingbirdTexture.loadFromFile("Textures/b2.png") ||
        !emptyCanTexture.loadFromFile("Textures/EmptyCan.png") ||
        !firstDownTexture.loadFromFile("Textures/FirstDown.png") ||
        !secondDownTexture.loadFromFile("Textures/SecondDown.png") ||
        !fullcanTextures.loadFromFile("Textures/FullCan.png") ||
        !thirdDownTexture.loadFromFile("Textures/ThirdDown.png") ||
        !fourthDownTexture.loadFromFile("Textures/FourthDown.png") ||
        !fifthDownTexture.loadFromFile("Textures/FifthDown.png") ||
        !sixthDownTexture.loadFromFile("Textures/SixthDown.png")) {
        cerr << "Error loading assets!" << endl;
        return -1;  // If any texture fails to load, display error message and exit
    }

    
   
 
// Loading the beehive texture
if (!beehiveTexture.loadFromFile("Textures/hive.png")) {
    cout << "Error loading beehive texture!" << endl;  // Display error if texture fails to load
}

// Initializing texture for the background and font for scoring
Texture backgroundTexture;
Font scoreFont;

// Track the number of spawned flowers
// Load the flower texture from file
if (!flowerTexture.loadFromFile("Textures/obstacles.png")) {
    // Handle error if the flower texture is missing
    return -1;  // Exit the program if texture loading fails
}

// Load the font for displaying score
if (!scoreFont.loadFromFile("font/F.otf")) {
    cerr << "Error loading font!" << endl;  // Display error if font fails to load
    return -1;  // Exit the program if font loading fails
}

// Set up the score text element
Text scoreText;
scoreText.setFont(scoreFont);  // Set the font to the loaded font
scoreText.setCharacterSize(24);  // Set the font size
scoreText.setFillColor(Color::White);  // Set the text color to white
scoreText.setPosition(resolutionX - 200, resolutionY - 50); // Position score text in the bottom-right corner

// Load and play the background music
sf::Music music;
if (!music.openFromFile("Music/Title.ogg")) {
    std::cerr << "Error loading music!" << std::endl;  // Display error if music fails to load
    return -1;  // Exit the program if music loading fails
}
music.setVolume(50);  // Optional: Set the volume for music playback
music.setLoop(true);   // Loop the music indefinitely
music.play();  // Start playing the music

// Set up the player sprite
playerSprite.setTexture(playerTexture);  // Set player texture
playerSprite.setPosition((gameColumns / 2) * boxPixelsX, resolutionY - 128); // Position the player just above the green footer

// Set up the bullet sprite
bulletSprite.setTexture(bulletTexture);  // Set bullet texture
bulletSprite.setScale(3, 3);  // Scale the bullet size
bulletSprite.setPosition(-50, -50); // Start the bullet off-screen

// Set up spray cans
for (int i = 0; i < sprayCanCount; ++i) {
    sprayCanSprite[i].setTexture(sprayCanTexture);  // Set the texture for each spray can
    sprayCanSprite[i].setScale(0.7f, 0.7f);  // Scale the spray cans to fit the screen
    sprayCanSprite[i].setPosition(32.f * i - 10 , resolutionY - 64 + 10); // Position spray cans along the green line
}

// Set up the green footer (game footer area)
greenLine.setSize(Vector2f(resolutionX, 64));  // Set the size of the green footer (width: screen width, height: 64px)
greenLine.setFillColor(Color::Green);  // Set the color of the green footer
greenLine.setPosition(0, resolutionY - 64); // Position the footer at the bottom of the screen

// Set up hummingbird sprite
hummingbird.sprite.setTexture(hummingbirdTexture);  // Set hummingbird texture
hummingbird.sprite.setScale(0.18f, 0.18f);  // Adjust the size of the hummingbird sprite
// Random position for hummingbird would be set later in the game logic



bool gameStarted = false;  // Tracks whether the game has started or not
Clock gameStartClock; // Tracks time since the game started (used to trigger events after a certain period)

while (window.isOpen()) { // Main game loop that keeps the window open as long as the game is running
    Event e;
    while (window.pollEvent(e)) { // Event polling for input handling
        if (e.type == Event::Closed) {
            window.close(); // Close the window if the "Close" button is clicked
        }
    }

    // Update the score display dynamically
    scoreText.setString("Score: " + to_string(playerScore)); // Update score
    scoreText.setFillColor(sf::Color::Black); // Set score text color to black
    
    // If the game hasn't started, display the start screen
    if (!gameStarted) {
        displayStartScreen(window);  // Function call to show the start screen

        if (Mouse::isButtonPressed(Mouse::Left)) {  // Check if the left mouse button is pressed
            Vector2i mousePos = Mouse::getPosition(window);  // Get mouse position relative to window

            // Check if the "Start Game" button is clicked (defined by a rectangular region)
            if (mousePos.x > 380 && mousePos.x < 580 && mousePos.y > 280 && mousePos.y < 360) {
                gameStarted = true;  // Mark the game as started
                gameStartClock.restart();  // Start the game timer
                if (!backgroundTexture.loadFromFile("Textures/bb.png")) {  // Load background texture
                    cerr << "Error loading background image!" << endl;
                    return -1;  // Exit if texture loading fails
                }
            }

            // Check if the "Close" button is clicked (defined by another rectangular region)
            if (mousePos.x > 380 && mousePos.x < 480 && mousePos.y > 360 && mousePos.y < 430) {
                window.close();  // Close the window if "Close" is clicked
            }
        }

        window.display();  // Display the start screen
        continue;  // Skip the rest of the game logic and go to the next iteration of the loop
    }

    // Game logic starts here

    float playerX = playerSprite.getPosition().x;

    // Player movement logic: Move player left and right with arrow keys
    if (Keyboard::isKeyPressed(Keyboard::Left)) {
        playerX = max(0.f, playerX - 0.3f);  // Prevent the player from moving off the left side of the screen
    }
    if (Keyboard::isKeyPressed(Keyboard::Right)) {
        playerX = min((float)(resolutionX - boxPixelsX), playerX + 0.3f);  // Prevent the player from moving off the right side
    }
    playerSprite.setPosition(playerX, playerSprite.getPosition().y);  // Update player position

    // Bullet movement logic
    if (bullet_exists) {
        initGunfireSound();  // Play sound when bullet exists
        moveBullet();  // Move the bullet
    }

    // Shooting logic: Shoot bullet when spacebar is pressed
    if (Keyboard::isKeyPressed(Keyboard::Space)) {
        if (!bullet_exists && spraysLeft > 0) {  // Only shoot if no bullet exists and spraysLeft > 0
            bullet_exists = true;  // Set bullet to exist
            bullet_x = playerSprite.getPosition().x + boxPixelsX / 2 - 8;  // Set bullet's starting x position
            bullet_y = playerSprite.getPosition().y;  // Set bullet's starting y position
            spraysLeft--;  // Decrease the number of sprays left

            // Update the spray gun's visual based on remaining sprays
            if (spraysLeft == 48) {
                sprayGunSprite.setTexture(firstDownTexture);  // Change spray gun texture as sprays decrease
            } else if (spraysLeft == 40) {
                sprayGunSprite.setTexture(secondDownTexture);
            } else if (spraysLeft == 32) {
                sprayGunSprite.setTexture(thirdDownTexture);
            } else if (spraysLeft == 24) {
                sprayGunSprite.setTexture(fourthDownTexture);
            } else if (spraysLeft == 16) {
                sprayGunSprite.setTexture(fifthDownTexture);
            } else if (spraysLeft == 8) {
                sprayGunSprite.setTexture(sixthDownTexture);
            } else if (spraysLeft <= 0) {
                sprayGunSprite.setTexture(emptyCanTexture);  // If no sprays are left, show empty can
                if (sprayCanCount > 1) {
                    spraysLeft = 56;  // Refill sprays if canisters remain
                    sprayCanCount--;
                    sprayGunSprite.setTexture(fullcanTextures);  // Show full can after refill
                }
            }
        }
    }

    // Bee spawning and movement
    spawnBees();  // Function to spawn bees
    moveBees();   // Function to move bees

    // Hummingbird appears after 10 seconds
    if (gameStartClock.getElapsedTime().asSeconds() > 10) {
        moveHummingbird();  // Move hummingbird after 10 seconds
        checkHummingbirdCollision();  // Check for collision with hummingbird
    }

    // Collision detection for bullet and honeycomb
    checkBulletCollision();  // Check if the bullet hits anything
    checkBulletCollisionWithHoneycomb();  // Check if the bullet hits honeycomb

    // Draw everything on the screen
    window.clear();  // Clear the screen before drawing new elements

    if (gameStarted) {
        // After the game starts, draw the background image
        Sprite backgroundSprite(backgroundTexture);
        window.draw(backgroundSprite);
    }

    window.draw(greenLine);  // Draw the green footer at the bottom
    window.draw(playerSprite);  // Draw the player
    for (int i = 0; i < sprayCanCount; ++i)
        window.draw(sprayCanSprite[i]);  // Draw each spray can

    drawBees(window);  // Draw all the bees
    if (gameStartClock.getElapsedTime().asSeconds() > 10) {
        drawHummingbird(window);  // Draw hummingbird after 10 seconds
    }
    if (bullet_exists) {
        window.draw(bulletSprite);  // Draw bullet if it exists
    }

    window.draw(scoreText);  // Draw the score text
    window.draw(sprayGunSprite);  // Draw the spray gun sprite

    // Additional elements: Draw bees, flowers, and check bee collisions
    drawFlowers(window);  // Draw flowers
    checkBeeCollisionAndCreateBeehive(beehiveTexture);  // Check for bee collisions and create beehives if needed

    // Level completion check
    int aliveBees = 0;
    for (int i = 0; i < currentBeeCount; ++i) {
        if (bees[i].alive) {
            aliveBees++;  // Count how many bees are alive
        }
    }

    // If all bees are dead and the max bee count is reached, show the level completion screen
    if (aliveBees == 0 && currentBeeCount == MAX_BEES) {
        showLevelCompleted(window, scoreFont, scoreText, 2);  // Move to Level 2
        break;  // Exit the game loop after level completion
    }

    window.display();  // Display the updated screen contents
}



    return 0;
}

// ... (rest of the functions remain the same)
// Function to display the start screen of the game
void displayStartScreen(RenderWindow& window) {
    // Music setup: Play background music for the start screen
    Music music;
    // Check if music is not already playing before starting it
    if (music.getStatus() != sf::Music::Playing) {
        if (!music.openFromFile("Music/Title.ogg")) {  // Load the music file
            std::cerr << "Error loading music!" << std::endl;
            return;  // Exit if music cannot be loaded
        }
        music.setVolume(50);  // Optional: Set the volume of the music
        music.setLoop(true);  // Set music to loop indefinitely
        music.play();  // Start playing the music
    }

    // Load fonts for text rendering on the start screen
    Font font;
    if (!font.loadFromFile("font/F.otf")) {  // Load primary font for text
        cerr << "Error loading font!" << endl;
        return;  // Exit if font cannot be loaded
    }

    // Load a second font for the title text
    Font font2;
    if (!font2.loadFromFile("fonts2/f2.ttf")) {  // Load secondary font for title
        cerr << "Error loading f2.ttf font!" << endl;
        return;  // Exit if second font cannot be loaded
    }

    // Load background texture for the start screen
    Texture backgroundTexture;
    if (!backgroundTexture.loadFromFile("Textures/bg.jpg")) {  // Load background image
        cerr << "Error loading background image!" << endl;
        return;  // Exit if the background texture cannot be loaded
    }

    // Create a sprite from the background texture to display
    Sprite backgroundSprite(backgroundTexture);

    // Create and configure the "Buzz Bomber" title text
    Text titleText("Buzz Bomber", font2, 70);  // Set the title text and font size
    titleText.setFillColor(Color::Green);     // Set the title text color to green
    // Align the title text in the center of the screen
    FloatRect titleBounds = titleText.getLocalBounds();
    titleText.setPosition((window.getSize().x - titleBounds.width) / 2, 100);  // Center it horizontally, and set vertical position

    // Create and configure the "Start Game" button text
    Text startText("Start Game", font, 50);    // Set button text and font size
    startText.setFillColor(Color::White);     // Set button text color to white
    // Align the "Start Game" button text in the center of the screen
    FloatRect startBounds = startText.getLocalBounds();
    startText.setPosition((window.getSize().x - startBounds.width) / 2, 280);  // Center it horizontally, and set vertical position

    // Create and configure the "Close" button text
    Text closeText("Close", font, 50);         // Set button text and font size
    closeText.setFillColor(Color::White);     // Set button text color to white
    // Align the "Close" button text in the center of the screen
    FloatRect closeBounds = closeText.getLocalBounds();
    closeText.setPosition((window.getSize().x - closeBounds.width) / 2, 360); 
    
    
     // Center it horizontally, and set vertical position

    // Draw the start screen content on the window
    bool startHovered = false;
    bool closeHovered = false;

    // Main loop for the start screen
    while (window.isOpen()) {
        Event event;
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed) {
                window.close();
            }
        }

        // Get current mouse position
        Vector2i mousePos = Mouse::getPosition(window);

        // Check if mouse is over the "Start Game" button
        if (startText.getGlobalBounds().contains(mousePos.x, mousePos.y)) {
            if (!startHovered) {
                startText.setFillColor(Color::Green);
                startText.setScale(1.1f, 1.1f);
                startHovered = true;
            }
        } else if (startHovered) {
            startText.setFillColor(Color::White);
            startText.setScale(1.0f, 1.0f);
            startHovered = false;
        }

        // Check if mouse is over the "Close" button
        if (closeText.getGlobalBounds().contains(mousePos.x, mousePos.y)) {
            if (!closeHovered) {
                closeText.setFillColor(Color::Green);
                closeText.setScale(1.1f, 1.1f);
                closeHovered = true;
            }
        } else if (closeHovered) {
            closeText.setFillColor(Color::White);
            closeText.setScale(1.0f, 1.0f);
            closeHovered = false;
        }

        // Handle button clicks
        if (Mouse::isButtonPressed(Mouse::Left)) {
            if (startText.getGlobalBounds().contains(mousePos.x, mousePos.y)) {
                // Start the game
                return;
            }
            if (closeText.getGlobalBounds().contains(mousePos.x, mousePos.y)) {
                window.close();
            }
        }

        // Clear the window
        window.clear();

        // Draw the background and title (assuming you have these)
        window.draw(backgroundSprite);
        window.draw(titleText);

        // Draw the buttons
        window.draw(startText);
        window.draw(closeText);

        // Display the window
        window.display();
    }
    }





void initializeBee(Bee& bee, bool startLeft) {
    bee.alive = true;
    bee.movingRight = startLeft;
    bee.y = rand() % (resolutionY / 3); // Random starting height
    bee.x = startLeft ? 0 : resolutionX - boxPixelsX;

    // Set up bee sprite with texture and scaling
    bee.sprite.setTexture(beeTexture); // Use only regular bee texture now
    bee.sprite.setPosition(bee.x, bee.y);
    bee.sprite.setScale(0.3f, 0.3f); // Scale the bee (1.5x bigger in both width and height)

    // Set up honeycomb sprite
    bee.honeycomb.setTexture(honeycombTexture);
    bee.honeycomb.setPosition(-100, -100); // Initially off-screen
    bee.honeycomb.setScale(1.2f, 1.2f); // Scale honeycomb sprite slightly larger
}


void spawnBees() {
    if (currentBeeCount < MAX_BEES && beeSpawnClock.getElapsedTime().asSeconds() > 2.f) {
        initializeBee(bees[currentBeeCount], currentBeeCount % 2 == 0);
        currentBeeCount++;
        beeSpawnClock.restart();
    }
}

void moveBees() {
    // Ensure movement updates happen at a controlled interval
    if (beeClock.getElapsedTime().asMilliseconds() < 50) return;
    beeClock.restart();

    // Iterate through all the bees
    for (int i = 0; i < currentBeeCount; ++i) {
        if (bees[i].alive) {
            // Move the bee based on its current direction
            if (bees[i].movingRight) {
                bees[i].x += 6.f;
                if (bees[i].x + boxPixelsX >= resolutionX) {
                    bees[i].movingRight = false;
                    bees[i].y += 22.f; // Move downward when reaching the right border
                }
            } else {
                bees[i].x -= 6.f;
                if (bees[i].x <= 0) {
                    bees[i].movingRight = true;
                    bees[i].y += 22.f; // Move downward when reaching the left border
                }
            }

            // Check proximity to honeycombs and reverse direction if close
            for (int j = 0; j < currentBeeCount; ++j) {
                if (!bees[j].alive && bees[j].honeycomb.getPosition().x != -100) {
                    float distanceX = abs(bees[i].x - bees[j].honeycomb.getPosition().x);
                    float distanceY = abs(bees[i].y - bees[j].honeycomb.getPosition().y);

                    if (distanceX < 50.f && distanceY < 50.f) { // Proximity check
                        bees[i].movingRight = !bees[i].movingRight; // Reverse direction
                        bees[i].y += 22.f; // Move downward slightly
                        break; // No need to check further honeycombs
                    }
                }
            }

            // Check if the bee reaches the blue border
            if (bees[i].y >= resolutionY - 64 - boxPixelsY) {
                bees[i].alive = false; // Mark the bee as "removed"
                
                // Modify this call to include isFirstBee based on the first bee
                spawnFlower(bees[i].x, i == 0); // Pass true for the first bee, false for others
            }

            // Update the bee's sprite position
            bees[i].sprite.setPosition(bees[i].x, bees[i].y);
            
            
        }
    }
}






void moveHummingbird() {
    static Clock actionClock;
    static Clock sickClock;
    static Clock eatingClock;
    static Clock pauseClock;
    static bool isEating = false;
    static bool isSick = false;
    static bool isPaused = false;
    static int honeycombIndex = -1;

    // Define the base speed for long-term impact
    float baseSpeed = 0.1f; // Adjust this value to control how slow/fast the hummingbird moves

    // Handle sick state
    if (isSick) {
        if (sickClock.getElapsedTime().asSeconds() > 5) { // Sick for 5 seconds
            isSick = false;
            hummingbird.x = rand() % resolutionX;
            hummingbird.y = rand() % (resolutionY / 2); // Reappear randomly on the screen
            hummingbird.direction = Vector2f(1, 0); // Reset direction
        } else {
            return; // Skip movement while sick
        }
    }

    // Handle eating state
   

    // Handle pause state
    if (isPaused) {
        if (pauseClock.getElapsedTime().asSeconds() >= 2) { // Pause for 2 seconds
            isPaused = false; // End pause
            actionClock.restart(); // Restart movement timer
            // Change direction randomly
            hummingbird.direction = Vector2f(rand() % 3 - 1, rand() % 3 - 1); // Random direction from -1 to 1
            if (hummingbird.direction.x == 0 && hummingbird.direction.y == 0) {
                hummingbird.direction = Vector2f(1, 0); // Ensure some movement
            }
        } else {
            return; // Skip movement while paused
        }
    }

    // Change direction randomly after a certain interval
    if (actionClock.getElapsedTime().asSeconds() > 2) { // After 5 seconds of movement
        isPaused = true; // Enter pause state
        pauseClock.restart();
        return;
    }

    // Adjust movement speed
    float movementSpeed = baseSpeed; // Use only baseSpeed for consistent long-term impact

    // Move the hummingbird
    hummingbird.x += hummingbird.direction.x * movementSpeed;
    hummingbird.y += hummingbird.direction.y * movementSpeed;

    // Check for collision with honeycomb
   

    // Keep hummingbird within screen boundaries
    if (hummingbird.x <= 0) {
        hummingbird.x = 1; 
        hummingbird.direction.x = 1;
    }
    if (hummingbird.x >= resolutionX - boxPixelsX) {
        hummingbird.x = resolutionX - boxPixelsX - 1;
        hummingbird.direction.x = -1;
    }
    if (hummingbird.y <= 0) {
        hummingbird.y = 1;
        hummingbird.direction.y = 1;
    }
    if (hummingbird.y >= resolutionY - 130 - boxPixelsY) {
        hummingbird.y = resolutionY - 130 - boxPixelsY - 1;
        hummingbird.direction.y = -1;
    }

    // Update sprite position
    hummingbird.sprite.setPosition(hummingbird.x, hummingbird.y);
}







void checkHummingbirdCollision() {
    static Clock eatClock;                 // Clock to track the eating time
    static bool isEating = false;          // Tracks whether the hummingbird is eating
    static int eatingHoneycombIndex = -1;  // Index of the honeycomb being eaten

    // Handle ongoing eating state
    if (isEating) {
        if (eatClock.getElapsedTime().asSeconds() >= 4) {
            // Eating completed
            bees[eatingHoneycombIndex].honeycomb.setPosition(-100, -100); // Remove honeycomb
            eatingHoneycombIndex = -1; // Reset index
            isEating = false;          // End eating state
        }
        return; // Skip further collision checks while eating
    }

    // Check for collisions with honeycombs
    for (int i = 0; i < currentBeeCount; ++i) {
        // Skip if bee is alive or honeycomb is not visible
        if (bees[i].alive || bees[i].honeycomb.getPosition().x == -100) {
            continue;
        }

        // Check for collision with the hummingbird
        if (hummingbird.sprite.getGlobalBounds().intersects(bees[i].honeycomb.getGlobalBounds())) {
            // Collision detected: start eating
            isEating = true;
            eatClock.restart();       // Start eating timer
            eatingHoneycombIndex = i; // Remember which honeycomb is being eaten
            hummingbird.direction = Vector2f(0, 0); // Stop the hummingbird's movement

            // Determine the score based on honeycomb's vertical position
            float honeycombY = bees[i].honeycomb.getPosition().y;
            int score = 0;
            
            
            

            if (honeycombY <= 100) {
                score = 1000; // Top two tiers
            } else if (honeycombY <= 300) {
                score = 800;  // Third, fourth, fifth tiers
            } else {
                score = 500;  // Remaining tiers
            }

            // Update player's score
            playerScore += score;

            return; // No need to check further collisions
        }
    }
}




void drawHummingbird(RenderWindow& window) {
    if (hummingbird.alive) {
        window.draw(hummingbird.sprite);
    }
}

void initGunfireSound() {
    if (!gunfireBuffer.loadFromFile("Music/gun.wav")) {
        std::cerr << "Error loading gunfire sound!" << std::endl;
    }
    gunfireSound.setBuffer(gunfireBuffer);  // Link the sound buffer with the sound
}

void moveBullet() {
    if (bulletClock.getElapsedTime().asMilliseconds() < 20) return;
    bulletClock.restart();
    bullet_y -= 25;
    if (bullet_y < -32)
        bullet_exists = false;
    bulletSprite.setPosition(bullet_x, bullet_y);

    // Play gunfire sound when the bullet is fired
    if (bullet_exists) {
        gunfireSound.play();
    }
}
void checkBulletCollision() {
    for (int i = 0; i < currentBeeCount; ++i) {
        if (bees[i].alive && bullet_exists &&
            bulletSprite.getGlobalBounds().intersects(bees[i].sprite.getGlobalBounds())) {
            // When the bullet hits the bee, transform the bee into a honeycomb
            bees[i].alive = false;  // Mark the bee as dead
            bullet_exists = false;  // Stop the bullet

            // Set the sprite to honeycomb and position it where the bee was
            bees[i].sprite.setTexture(bees[i].beehiveTexture); 
            bees[i].honeycomb.setPosition(bees[i].x, bees[i].y); // Position the honeycomb at the bee's place
            
            playerScore += 100; // Increase score by 100 for each bee

            // After the bullet hits the bee, reset bullet position or state (if needed)
            bulletSprite.setPosition(-100.f, -100.f);  // Hide the bullet off-screen
        }

        // Now check if the bullet hits the honeycomb
        if (!bees[i].alive && bullet_exists && 
            bulletSprite.getGlobalBounds().intersects(bees[i].honeycomb.getGlobalBounds())) {
            // If the bullet hits the honeycomb, make it disappear (off-screen or invisible)
            bees[i].honeycomb.setPosition(-100.f, -100.f);  // Move the honeycomb off-screen to make it disappear

            // Reset bullet
            
            bulletSprite.setPosition(-100.f, -100.f);  // Hide the bullet off-screen
        }
    }
}





void drawBees(RenderWindow& window) {
    for (int i = 0; i < currentBeeCount; ++i) {
        if (bees[i].alive) {
            window.draw(bees[i].sprite);
        } else {
            window.draw(bees[i].honeycomb); // Draw the honeycomb at the bee's position
        }
    }
}

void checkBulletCollisionWithHoneycomb() {
    for (int i = 0; i < currentBeeCount; ++i) {
        // Debugging the current bee and bullet position
        

        // Only check if honeycomb has been spawned
        if (bees[i].honeycombSpawned && bullet_exists && 
            bulletSprite.getGlobalBounds().intersects(bees[i].honeycomb.getGlobalBounds())) {

            
            // Bullet touches the honeycomb, honeycomb disappears
             // Hide honeycomb off-screen
            bees[i].honeycombSpawned = false;  // Reset honeycomb spawned status
            bullet_exists = false;  // Bullet disappears after hitting honeycomb
        }
    }
}
// Function to spawn a flower above the blue line at a random height
	void spawnFlower(float x, bool isFirstBee) {
    if (flowerCount < MAX_BEES) { 
        if (isFirstBee ) {
            // First bee creates two flowers at the borders
            // Left border flower
            flowers[flowerCount].setTexture(flowerTexture);
            flowers[flowerCount].setPosition(0, resolutionY - 120);
            flowers[flowerCount].setScale(2.f, 2.f);
            flowerCount++;

            // Right border flower
            flowers[flowerCount].setTexture(flowerTexture);
            flowers[flowerCount].setPosition(resolutionX - boxPixelsX-20, resolutionY - 120);
            flowers[flowerCount].setScale(2.f, 2.f);
            flowerCount++;
        }else{
        	flowers[flowerCount].setTexture(flowerTexture);
            	flowers[flowerCount].setPosition(0, resolutionY - 200);
            	flowers[flowerCount].setScale(2.f, 2.f);
        
        
        }
        
        
            // Subsequent bees create flowers at random or center positions
            if (x == resolutionX / 2) {
                // Create flower at the center of the screen
                flowers[flowerCount].setPosition(resolutionX / 2 - boxPixelsX / 2, resolutionY - 120); // Center
            } else {
                // Random position on the blue line
                float randomX = rand() % (resolutionX - boxPixelsX); // Random position within screen width
                flowers[flowerCount].setPosition(randomX, resolutionY - 120); // Place flower on the blue line
            }
            flowers[flowerCount].setScale(2.f, 2.f); // Adjust the scale to a reasonable size
            flowerCount++; // Increment flower count
        
    
    }
}



// Function to draw all the flowers
void drawFlowers(RenderWindow& window) {
    for (int i = 0; i < flowerCount; ++i) {
        window.draw(flowers[i]);
    }
}

void showLevelCompleted(RenderWindow& window, const Font& scoreFont, Text& scoreText, int nextLevel) {
    Text levelText("Level Completed!", scoreFont, 50);
    levelText.setFillColor(Color::Green);
    levelText.setPosition(resolutionX / 2 - levelText.getLocalBounds().width / 2, resolutionY / 2);
    
    Text nextLevelText("Click to Start Level " + to_string(nextLevel), scoreFont, 40);
    nextLevelText.setFillColor(Color::White);
    nextLevelText.setPosition(resolutionX / 2 - nextLevelText.getLocalBounds().width / 2, resolutionY / 2 + 60);
    
    // Main loop for level completion screen
    while (window.isOpen()) {
        Event e;
        while (window.pollEvent(e)) {
            if (e.type == Event::Closed) {
                window.close();
                return;
            }
            
            if (e.type == Event::MouseButtonPressed) {
                // Get mouse position
                Vector2i mousePos = Mouse::getPosition(window);
                
                // Check if click is within the next level text area
                FloatRect nextLevelBounds = nextLevelText.getGlobalBounds();
                if (nextLevelBounds.contains(mousePos.x, mousePos.y)) {
                    // Clear any existing bees and reset game state
                    for (int i = 0; i < currentBeeCount; ++i) {
                        bees[i].alive = false;
                    }
                    currentBeeCount = 0;
                    
                    // Proceed to next level based on the level number
                    switch (nextLevel) {
                        case 2:
                            runLevel2(window, scoreFont, scoreText);
                            return;
                        case 3:
                            runLevel3(window, scoreFont, scoreText);
                            return;
                    }
                }
            }
        }
        
        // Render level completed screen
        window.clear();
        window.draw(levelText);
        window.draw(nextLevelText);
        window.display();
    }
}

// Modify Level 2 and Level 3 to ensure they complete when all bees are killed
void runLevel2(RenderWindow& window, const Font& scoreFont, Text& scoreText) {
    bool gameStarted = false;
    sf::Clock gameStartClock;
    sf::Texture backgroundTexture;

    float beeSpeed = 1.5f;
    int maxBeesLevel2 = 40;
    
    // Load Level 2 background
    if (!backgroundTexture.loadFromFile("Textures/bg.png")) {
        cerr << "Error loading Level 2 background!" << endl;
        return;
    }

    // Reset game state for Level 2
    resetGameState();
    
     Text levelText("LEVEL 2", scoreFont, 50);  // 50 is the font size
    levelText.setFillColor(Color::Black);  // Set the color to black
    levelText.setPosition((resolutionX - levelText.getLocalBounds().width) / 2, 20);  
    
    // Game loop for Level 2
    while (window.isOpen()) {
        Event e;
        while (window.pollEvent(e)) {
            if (e.type == Event::Closed) {
                window.close();
            }
        }

        scoreText.setString("Score: " + to_string(playerScore));
        
        
     Text levelText("LEVEL 2", scoreFont, 50);  // 50 is the font size
    levelText.setFillColor(Color::Black);  // Set the color to black
    levelText.setPosition((resolutionX - levelText.getLocalBounds().width) / 2, 20);  

        // If game not started, display start screen
        if (!gameStarted) {
            displayStartScreen(window);

            if (Mouse::isButtonPressed(Mouse::Left)) {
                Vector2i mousePos = Mouse::getPosition(window);

                if (mousePos.x > 380 && mousePos.x < 580 && mousePos.y > 280 && mousePos.y < 360) {
                    gameStarted = true;
                    gameStartClock.restart(); // Start the timer for the game

                    // Load background texture after the game starts
                    if (!backgroundTexture.loadFromFile("Textures/bg2.png")) {
                        cerr << "Error loading background image!" << endl;
                        return;
                    }
                }

                if (mousePos.x > 380 && mousePos.x < 480 && mousePos.y > 360 && mousePos.y < 430) {
                    window.close();
                }
            }

            window.display();
            continue; // Skip the rest of the game logic and just draw the start screen
        }

        // Game logic here...
        
        // Player movement (you may need to update the `playerSprite` object for movement)
        float playerX = playerSprite.getPosition().x;

        if (Keyboard::isKeyPressed(Keyboard::Left)) {
            playerX = max(0.f, playerX - 0.3f);
        }
        if (Keyboard::isKeyPressed(Keyboard::Right)) {
            playerX = min((float)(resolutionX - boxPixelsX), playerX + 0.3f);
        }
        playerSprite.setPosition(playerX, playerSprite.getPosition().y);

        // Bullet movement
        if (bullet_exists) {
            moveBullet();
        }

        // Shooting logic
        if (Keyboard::isKeyPressed(Keyboard::Space)) {
            if (!bullet_exists && spraysLeft > 0) {
                bullet_exists = true;
                bullet_x = playerSprite.getPosition().x + boxPixelsX / 2 - 8;
                bullet_y = playerSprite.getPosition().y;
                spraysLeft--;
                if (spraysLeft <= 0 && sprayCanCount > 1) {
                    spraysLeft = 56;
                    sprayCanCount--;
                }
            }
        }

        // Spawn and move bees
        spawnBees();
        moveBees();

        // Hummingbird logic (after 10 seconds)
        if (gameStartClock.getElapsedTime().asSeconds() > 10) {
            moveHummingbird();
            checkHummingbirdCollision();
        }

        // Collision detection
        checkBulletCollision();
        checkBulletCollisionWithHoneycomb();

        // Draw everything
        window.clear();

        if (gameStarted) {
            // Draw the background after the game starts
            Sprite backgroundSprite(backgroundTexture);
            window.draw(backgroundSprite);
        }

        window.draw(greenLine); // Draw footer
        window.draw(playerSprite); // Draw player sprite

        // Draw other elements like spray cans, bees, flowers, bullet, etc.
        for (int i = 0; i < sprayCanCount; ++i)
            window.draw(sprayCanSprite[i]);
        drawBees(window);
        if (gameStartClock.getElapsedTime().asSeconds() > 10) {
            drawHummingbird(window); // Draw hummingbird only after 10 seconds
        }
        if (bullet_exists)
            window.draw(bulletSprite);
        window.draw(scoreText); // Draw score text
        drawFlowers(window);
        spawnFlower(100.0f, false); 

        // Check for level completion or game over
        int aliveBees = 0;
        for (int i = 0; i < currentBeeCount; ++i) {
            if (bees[i].alive) {
                aliveBees++;
            }
        }
        

        // If all bees are killed, show the level completed screen
        if (aliveBees == 0) {
            showLevelCompleted(window, scoreFont, scoreText, 3); // Move to next level (level 3)
        }

        window.display();
    }
}


void runLevel3(RenderWindow& window, const Font& scoreFont, Text& scoreText) {
    float beeSpeed = 2.0f;
    int maxBeesLevel3 = 50;

    Texture level3Background;
    if (!level3Background.loadFromFile("Textures/foggy.png")) {
        cerr << "Error loading Level 3 background!" << endl;
        return;
    }

    resetGameState();

    while (window.isOpen()) {
        Event e;
        while (window.pollEvent(e)) {
            if (e.type == Event::Closed) {
                window.close();
            }
        }

        // Player movement
        float playerX = playerSprite.getPosition().x;
        if (Keyboard::isKeyPressed(Keyboard::Left)) {
            playerX = max(0.f, playerX - 0.4f);
        }
        if (Keyboard::isKeyPressed(Keyboard::Right)) {
            playerX = min((float)(resolutionX - boxPixelsX), playerX + 0.4f);
        }
        playerSprite.setPosition(playerX, playerSprite.getPosition().y);

        // Adjust bee spawning and movement
        spawnBeesWithSpeed(beeSpeed);
        moveBees();

        // Collision detection
        checkBulletCollision();
        checkBulletCollisionWithHoneycomb();

        // Check level completion
        int aliveBees = 20;
        if (aliveBees == 0 && currentBeeCount == maxBeesLevel3) {
            showGameCompletedScreen(window, scoreFont, scoreText);
            return;
        }

        // Drawing
        window.clear();
        Sprite backgroundSprite(level3Background);
        window.draw(backgroundSprite);
        window.draw(greenLine);
        window.draw(playerSprite);
        drawBees(window);
        drawFlowers(window);
        window.draw(scoreText);
        window.display();
    }
}

// Missing function implementations

// Spawn bees with a specific speed
void spawnBeesWithSpeed(float beeSpeed) {
    int maxBees = 15;
    for (int i = 0; i < maxBees; ++i) {
        if (!bees[i].alive) {
            // Randomly spawn bees at the top of the screen
            bees[i].sprite.setPosition(rand() % resolutionX, -50);
            bees[i].alive = true;
            bees[i].speed = beeSpeed;
            currentBeeCount++;  // Increment the total bee count
            break;  // Spawn only one bee per call
        }
    }
}

// Game completion screen function


// Reset game state function
void resetGameState() {
    // Reset player position to bottom center of the screen
    playerSprite.setPosition(
        resolutionX / 2 - boxPixelsX / 2, 
        resolutionY - 100
    );

    // Reset score
    

    // Reset bee count
    currentBeeCount = 0;

    // Reset all bees to not alive
    for (int i = 0; i < MAX_BEES; ++i) {
        bees[i].alive = false;
    }

    // Additional reset logic can be added here as needed
}

// Additional utility function to count alive bees
int countAliveBees() {
    int aliveBees = 0;
    for (int i = 0; i < currentBeeCount; ++i) {
        if (bees[i].alive) {
            aliveBees++;
        }
    }
    return aliveBees;
}
void showGameCompletedScreen(RenderWindow& window, const Font& scoreFont, Text& scoreText) {
    window.clear();
    
    // Create congratulations text
    Text congratsText("Congratulations!", scoreFont, 60);
    congratsText.setFillColor(Color::Green);
    congratsText.setPosition(
        resolutionX / 2 - congratsText.getLocalBounds().width / 2, 
        resolutionY / 2 - 100
    );
    
    // Create final score text
    Text finalScoreText("Final Score: " + to_string(playerScore), scoreFont, 40);
    finalScoreText.setFillColor(Color::White);
    finalScoreText.setPosition(
        resolutionX / 2 - finalScoreText.getLocalBounds().width / 2, 
        resolutionY / 2
    );
    
    // Create return to menu text
    Text returnText("Click to Return to Main Menu", scoreFont, 30);
    returnText.setFillColor(Color::Yellow);
    returnText.setPosition(
        resolutionX / 2 - returnText.getLocalBounds().width / 2, 
        resolutionY / 2 + 100
    );
    
    // Draw screen elements
    window.draw(congratsText);
    window.draw(finalScoreText);
    window.draw(returnText);
    window.display();
    
    // Wait for player input
    while (window.isOpen()) {
        Event e;
        while (window.pollEvent(e)) {
            if (e.type == Event::Closed) {
                window.close();
                return;
            }
            
            if (e.type == Event::MouseButtonPressed) {
                // Return to main menu or close the game
                return;
            }
        }
    }
}


void checkBeeCollisionAndCreateBeehive(sf::Texture &beehiveTexture) {
    for (int i = 0; i < MAX_BEES; i++) {
        if (!bees[i].alive) continue;

        bool wallCollision = (bees[i].x <= 50); // Near left wall
        bool honeycombBelow = false;
        bool hitHoneycomb = false;

        // Check for honeycomb interactions
        for (int j = 0; j < MAX_BEES; j++) {
            if (i == j || !bees[j].honeycombSpawned) continue;

            sf::FloatRect beeBounds(
                bees[i].x, bees[i].y, 
                boxPixelsX, boxPixelsY
            );
            sf::FloatRect honeycombBounds(
                bees[j].x, bees[j].y, 
                boxPixelsX, boxPixelsY
            );

            // Check if the bee intersects with the honeycomb
            if (beeBounds.intersects(honeycombBounds)) {
                hitHoneycomb = true;

                // Check if honeycomb is directly below
                if (bees[i].y + boxPixelsY >= bees[j].y && 
                    bees[i].y + boxPixelsY <= bees[j].y + boxPixelsY) {
                    honeycombBelow = true;
                }
            }
        }

        // Increment touch count if honeycomb was hit
        if (hitHoneycomb) {
            bees[i].honeycombTouchCount++;
        }

        // Conditions for transformation to beehive
        bool shouldTransformToBeehive = false;

        // If bee has touched the honeycomb twice
        if (bees[i].honeycombTouchCount >= 2) {
            shouldTransformToBeehive = true;
        }

        // If the bee hits the wall and is near a honeycomb below
        if (wallCollision && honeycombBelow) {
            shouldTransformToBeehive = true;
        }

        // If the bee hits the wall and interacts with a honeycomb
        if (wallCollision && hitHoneycomb) {
            shouldTransformToBeehive = true;
        }

        // If conditions are met, transform the bee into a beehive
        if (shouldTransformToBeehive) {
            bees[i].alive = false; // Mark bee as dead

            // Create a new beehive
            bool beehiveCreated = false;
            for (int k = 0; k < MAX_BEES; k++) {
                if (!bees[k].honeycombSpawned) {
                    bees[k].x = bees[i].x;
                    bees[k].y = bees[i].y;
                    bees[k].honeycombSpawned = true;

                    bees[k].honeycomb.setTexture(beehiveTexture);
                    bees[k].honeycomb.setPosition(bees[k].x, bees[k].y);

                    beehiveCreated = true;
                    break;
                }
            }

            if (!beehiveCreated) {
                // In case the beehive couldn't be created, handle it here if needed.
            }
        }
    }
}







