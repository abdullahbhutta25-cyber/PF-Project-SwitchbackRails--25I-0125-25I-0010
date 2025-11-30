#include "app.h"
#include "../core/simulation_state.h"
#include "../core/simulation.h"
#include "../core/grid.h"
#include "../core/switches.h"
#include "../core/io.h"
#include <SFML/Graphics.hpp>
#include <cmath>
#include <cstdio>
#include <iostream>

// ============================================================================
// APP.CPP - Implementation of SFML application (NO CLASSES)
// ============================================================================

// ----------------------------------------------------------------------------
// GLOBAL VARIABLES FOR APP STATE
// ----------------------------------------------------------------------------
static sf::RenderWindow* g_window = nullptr;
static sf::Font g_font;

// View for camera (panning/zoom)
static sf::View g_camera;

// Simulation state
static bool g_isPaused = false;
static bool g_isStepMode = false;
static sf::Clock g_simClock;
static float g_tickRate = 0.2;

// Mouse state
static bool g_isDragging = false;
static int g_lastMouseX = 0;
static int g_lastMouseY = 0;

// Grid rendering parameters
static float g_cellSize = 40.0f;
static float g_gridOffsetX = 50.0f;
static float g_gridOffsetY = 50.0f;

static sf::Texture g_textures[10];


void loadAssets() {
  
    
    if(!g_textures[0].loadFromFile("Sprites/5.png")) cerr << "Error loading 5.png" << endl;
    if(!g_textures[1].loadFromFile("Sprites/2.png")) cerr << "Error loading 2.png" << endl;
    if(!g_textures[2].loadFromFile("Sprites/3.png")) cerr << "Error loading 3.png" << endl;
    if(!g_textures[3].loadFromFile("Sprites/4.png")) cerr << "Error loading 4.png" << endl;
    if(!g_textures[4].loadFromFile("Sprites/1.png")) cerr << "Error loading 1.png" << endl;

    // Enable smooth filtering for scaling
    for(int i=0; i<5; i++) g_textures[i].setSmooth(true);
}


void renderGrid() {
    sf::Sprite sprite;
    
    float scale = g_cellSize / 32.0f;
    sprite.setScale(scale, scale);

    for (int y = 0; y < grid_rows; y++) {
        for (int x = 0; x < grid_cols; x++) {
            char tile = grid[y][x];
            if (tile == ' ') continue; 

            float px = g_gridOffsetX + (x * g_cellSize);
            float py = g_gridOffsetY + (y * g_cellSize);
            
            sprite.setPosition(px, py);
            sprite.setRotation(0);
            sprite.setColor(sf::Color::White);
            sprite.setOrigin(0, 0);   

          
            if (tile == '-' || tile == '|' || tile == '+' || tile == '/' || tile == '\\') {
                sprite.setTexture(g_textures[0]); 
                g_window->draw(sprite);
            }
            else if (isSwitchTile(tile)) {
                sprite.setTexture(g_textures[3]);
                int idx = getSwitchIndex(tile);
                
                if (switch_state[idx] == 1) {
                    sprite.setColor(sf::Color(255, 200, 200)); 
                }
                g_window->draw(sprite);
            }

            else if (tile == 'S' || tile == 'D') {
                sprite.setTexture(g_textures[2]); 
                g_window->draw(sprite);
            }
            
            else if (tile == '=') {
                sprite.setTexture(g_textures[0]); // Track first
                g_window->draw(sprite);
                sprite.setTexture(g_textures[4]); // Overlay signal
                sprite.setColor(sf::Color::Blue); 
                g_window->draw(sprite);
            }
        }
    }
}


void renderTrains() {
    sf::Sprite trainSprite;
    trainSprite.setTexture(g_textures[1]); 
    
    // Center origin for rotation
    sf::Vector2u size = g_textures[1].getSize();
    trainSprite.setOrigin(size.x / 2.0f, size.y / 2.0f);
    
    
    float scale = g_cellSize / (float)size.x;
    trainSprite.setScale(scale, scale);

    for (int i = 0; i < num_trains; i++) {
        if (train_status[i] == STATUS_ACTIVE || train_status[i] == STATUS_WAITING) {
            float px = g_gridOffsetX + (train_x[i] * g_cellSize) + (g_cellSize / 2.0f);
            float py = g_gridOffsetY + (train_y[i] * g_cellSize) + (g_cellSize / 2.0f);
            
            trainSprite.setPosition(px, py);

            int dir = train_direction[i];
            if (dir == DIR_up) trainSprite.setRotation(0);
            else if (dir == DIR_right) trainSprite.setRotation(90);
            else if (dir == DIR_down) trainSprite.setRotation(180);
            else if (dir == DIR_left) trainSprite.setRotation(270);

            int colorID = train_color[i];
            if (colorID == 0) trainSprite.setColor(sf::Color::Red);
            else if (colorID == 1) trainSprite.setColor(sf::Color::Blue);
            else if (colorID == 2) trainSprite.setColor(sf::Color::Green);
            else trainSprite.setColor(sf::Color::Yellow);

            g_window->draw(trainSprite);
        }
    }
}

// ----------------------------------------------------------------------------
// INITIALIZATION
// ----------------------------------------------------------------------------
// This function will initialize the SFML application window and resources.
// It creates a render window with a specified size and title, sets the
// framerate limit, attempts to load a font file for text rendering, and
// initializes the camera view. Returns true on success, false on failure.
// This should be called once at the start of the application before entering
// the main loop.
// ----------------------------------------------------------------------------
bool initializeApp() 
{
    g_window = new sf::RenderWindow(sf::VideoMode(1280, 720), "Switchback Rails");
    if (!g_window) return false;

    g_window->setFramerateLimit(60);

    // Initialize Camera
    g_camera.reset(sf::FloatRect(0, 0, 1280, 720));
    g_window->setView(g_camera);

    // Load Images
    loadAssets();
    
    // Ensure simulation is ready
    initializeSimulation();

    return true;
}

// ----------------------------------------------------------------------------
// MAIN RUN LOOP
// ----------------------------------------------------------------------------
// This function will run the main application loop. It handles event processing,
// simulation updates, and rendering. The loop continues while the window is open.
// It processes SFML events (window close, keyboard input, mouse input), updates
// the simulation at a fixed interval (2 ticks per second) when not paused,
// checks if the simulation is complete, and renders the current frame. Keyboard
// controls: SPACE to pause/resume, PERIOD to step one tick, ESC to exit. The
// loop exits when the window is closed or ESC is pressed.
// ----------------------------------------------------------------------------
void runApp() {
    while (g_window->isOpen()) {
        sf::Event event;
        while (g_window->pollEvent(event)) {
            if (event.type == sf::Event::Closed) g_window->close();

            // 2. Handle Keyboard
            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Escape) g_window->close();
                if (event.key.code == sf::Keyboard::Space) g_isPaused = !g_isPaused;
                if (event.key.code == sf::Keyboard::Period) simulateOneTick(); // Step forward
            }
    }


        if (!g_isPaused && g_simClock.getElapsedTime().asSeconds() > g_tickRate) {
            if (!isSimulationComplete()) {
                simulateOneTick();
            }
            g_simClock.restart();
        }

        // --- RENDERING ---
        g_window->clear(sf::Color::Blue); 
        renderGrid();
        renderTrains();
        g_window->display();
    }
}

// ----------------------------------------------------------------------------
// CLEANUP
// ----------------------------------------------------------------------------
// This function will clean up all resources and close the application window.
// It deletes the render window object and sets the pointer to nullptr. This
// should be called once at the end of the application before exiting to ensure
// proper resource cleanup.
// ----------------------------------------------------------------------------
void cleanupApp() {
    if (g_window) {
        delete g_window;
        g_window = nullptr;
    }
}
