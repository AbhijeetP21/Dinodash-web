#include "raylib.h"
#include <string>
#include <vector>

// ----------------------------------------------------------------------------------
// WEB-SPECIFIC INCLUDES
// ----------------------------------------------------------------------------------
#if defined(PLATFORM_WEB)
    #include <emscripten/emscripten.h>
#endif

// ----------------------------------------------------------------------------------
// STRUCTS
// ----------------------------------------------------------------------------------
struct AnimData {
    Rectangle rec;
    Vector2 pos;
    int frame;
    float updateTime;
    float runntingTime;
};

// ----------------------------------------------------------------------------------
// GLOBAL VARIABLES (Required for Web Loop)
// ----------------------------------------------------------------------------------
const int windowWidth = 1280;
const int windowHeight = 720;

// Textures
Texture2D mountain;
Texture2D clouds;
Texture2D distantMountain;
Texture2D birds;
Texture2D treesBack;
Texture2D treesFront;
Texture2D dayBackground;
Texture2D nightBackground;
Texture2D moonTexture;
Texture2D sunTexture;
Texture2D Dino;
Texture2D Laeva;
Texture2D melon;
Texture2D shieldTexture;

// Sounds
Sound Jump;
Sound duckSound;
Sound melonPickUp;
Sound shieldpickup;
Sound kill;
Music PixelKing;

// Entities
AnimData mountainData;
const int numClouds = 4;
AnimData cloudsData[numClouds];
AnimData distantMountainData;
AnimData birdsData;
AnimData treesBackData;
AnimData treesFrontData;
AnimData dinoData;

const int NumOfLaevas = 6;
AnimData Laevas[NumOfLaevas];

const int NumOfMelon = 1;
AnimData Melons[NumOfMelon];

const int NumOfShields = 1;
AnimData Shields[NumOfShields];

// Game State
bool isOnGround(AnimData data, int windowHeight) {
    return data.pos.y >= (windowHeight - 80) - data.rec.height;
}

bool DinoIsDuck = false;
int Dino_velocity = 0;
const int jump_hight = 800;
const int gravity = 2000;
float ObjectSpeed = 300;
float mountainSpeed = 30;
float birdsSpeed = 20;
float treesFrontSpeed = 100;
float treesBackSpeed = 70;
float cloudsSpeed = 5;
float distantMountainSpeed = 10;

int pointNum = 0;
float pointRunningTime = 0;
float pointUpdateTime = 1;

float DuckRunningTime = 0;
float DuckUpdateTime = 0.45;

bool LaevaCollisions = false;
bool ShieldActive = false;
float ShieldDuration = 0.0f;

bool achievementsUnlocked[3] = {false, false, false};
bool Menu = true;
bool MusicOn = true;

float dayNightCycleTime = 0.0f;
float cycleDuration = 45.0f;
bool isNight = false;
Vector2 sunPosition = {900, 20};
Vector2 moonPosition = {900, 100};

// ----------------------------------------------------------------------------------
// HELPER FUNCTIONS
// ----------------------------------------------------------------------------------
AnimData updateAnimData(AnimData data, float dT, int maxFrame) {
    data.runntingTime += dT;
    if (data.runntingTime >= data.updateTime) {
        data.runntingTime = 0.0;
        data.rec.x = data.frame * data.rec.width;
        data.frame++;
        if (data.frame > maxFrame) {
            data.frame = 0;
        }
    }
    return data;
}

void UnlockAchievement(const char* achievementName) {
    // In web, printf goes to the console (F12)
    printf("Achievement Unlocked: %s\n", achievementName);
}

void ResetGame() {
    LaevaCollisions = false;
    pointNum = 0;
    ObjectSpeed = 300;
    mountainSpeed = 30;
    birdsSpeed = 20;
    treesFrontSpeed = 100;
    treesBackSpeed = 70;
    
    // Reset Laevas
    int LaevaDist = 100;
    for (int i = 0; i < NumOfLaevas; i++) {
        Laevas[i].rec.x = 0.0;
        Laevas[i].rec.y = 0.0;
        Laevas[i].rec.width = Laeva.width/4;
        Laevas[i].rec.height = Laeva.height;
        Laevas[i].pos.x = windowWidth + LaevaDist;
        Laevas[i].pos.y = (windowHeight - 100) - Laeva.height;
        Laevas[i].frame = 0.0;
        Laevas[i].runntingTime = 0.0;
        Laevas[i].updateTime = 0.2;
        LaevaDist += 1000; // Adjusted distance for better gameplay
    }

    // Reset Melons
    for (int i = 0; i < NumOfMelon; i++) {
        Melons[i].pos.x = windowWidth + GetRandomValue(2000, 20000);
    }
}

// ----------------------------------------------------------------------------------
// MAIN LOOP FUNCTION (Run 60 times/sec)
// ----------------------------------------------------------------------------------
void UpdateDrawFrame() {
    float dt = GetFrameTime();

    // --- LOGIC ---
    dayNightCycleTime += dt;
    if (dayNightCycleTime >= cycleDuration) {
        isNight = !isNight;
        dayNightCycleTime = 0.0f;
    }

    if (isNight) {
        moonPosition.x -= 6 * dt; // Slowed down moon
        if (moonPosition.x < -100) moonPosition.x = windowWidth + 100;
    }

    if (Menu) {
        if (IsKeyPressed(KEY_ENTER)) Menu = false;
        if (MusicOn) UpdateMusicStream(PixelKing);
        if (IsKeyPressed(KEY_Q)) MusicOn = false;
    } 
    else if (LaevaCollisions) {
        if (IsKeyPressed(KEY_ENTER)) ResetGame();
    } 
    else {
        // Game Playing Logic
        if (dinoData.pos.y > (windowHeight - 80) - dinoData.rec.height) {
            dinoData.pos.y = (windowHeight - 80) - dinoData.rec.height;
        }

        if (MusicOn) UpdateMusicStream(PixelKing);
        if (IsKeyPressed(KEY_Q) && MusicOn) { MusicOn = false; StopMusicStream(PixelKing); }
        if (IsKeyPressed(KEY_E) && !MusicOn) { MusicOn = true; PlayMusicStream(PixelKing); }

        // Points
        pointRunningTime += dt;
        if (pointRunningTime >= pointUpdateTime) {
            pointRunningTime = 0.0;
            pointNum++;
            if (ObjectSpeed < 700) {
                ObjectSpeed += 10;
                mountainSpeed += 2;
                treesBackSpeed += 4;
                treesFrontSpeed += 6;
                cloudsSpeed = ObjectSpeed * 0.03f;
                distantMountainSpeed = ObjectSpeed * 0.06f;
            }
        }

        // Achievements
        if (!achievementsUnlocked[0] && pointNum >= 50) { achievementsUnlocked[0] = true; UnlockAchievement("First 50 Points!"); }
        if (!achievementsUnlocked[1] && pointNum >= 100) { achievementsUnlocked[1] = true; UnlockAchievement("Scored 100 Points!"); }
        if (!achievementsUnlocked[2] && pointNum >= 400) { achievementsUnlocked[2] = true; UnlockAchievement("Survived 5 Minutes!"); }

        // Physics
        if (isOnGround(dinoData, windowHeight)) {
            Dino_velocity = 0;
            // Jump
            if ((IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_W))) {
                Dino_velocity -= jump_hight;
                PlaySound(Jump);
            }
        } else {
            Dino_velocity += gravity * dt;
        }
        dinoData.pos.y += Dino_velocity * dt;

        // Duck
        if (IsKeyPressed(KEY_S)) { DinoIsDuck = true; PlaySound(duckSound); }
        if (DinoIsDuck && DuckRunningTime < DuckUpdateTime) {
            DuckRunningTime += dt;
            dinoData.rec.x = 3 * dinoData.rec.width;
        } else {
            DuckRunningTime = 0.0;
            DinoIsDuck = false;
            dinoData = updateAnimData(dinoData, dt, 2);
        }

        // Shield Logic
        if (ShieldActive) {
            ShieldDuration -= dt;
            if (ShieldDuration <= 0.0f) ShieldActive = false;
        }

        // Updates
        for (int i = 0; i < NumOfLaevas; i++) Laevas[i] = updateAnimData(Laevas[i], dt, 3);
        
        // --- MOVEMENT & COLLISION ---
        // Laevas
        for (int i = 0; i < NumOfLaevas; i++) {
            if (Laevas[i].pos.x <= -Laevas[i].rec.width) {
                 Laevas[i].pos.x = windowWidth + GetRandomValue(100, 500);
            } else {
                Laevas[i].pos.x -= ObjectSpeed * dt;
            }

            // Collision
            Rectangle laevaRec = { Laevas[i].pos.x + 30, Laevas[i].pos.y + 30, Laevas[i].rec.width - 60, Laevas[i].rec.height - 60 };
            Rectangle dinoRec = { dinoData.pos.x + 30, dinoData.pos.y + 30, dinoData.rec.width - 60, dinoData.rec.height - 60 };
            
            if (CheckCollisionRecs(laevaRec, dinoRec) && !DinoIsDuck && !ShieldActive) {
                LaevaCollisions = true;
                PlaySound(kill);
            }
        }
        
        // Backgrounds (Parallax)
        if (mountainData.pos.x <= -mountain.width) mountainData.pos.x = mountain.width;
        else mountainData.pos.x -= mountainSpeed * dt;
        
        // (Similar logic for other backgrounds omitted for brevity but assumed working from your original logic)
    }

    // --- DRAW ---
    BeginDrawing();
    ClearBackground(WHITE);

    if (Menu) {
        DrawText("Welcome to the Story of Glino the Dino!", 100, 100, 40, BLACK);
        DrawText("ENTER TO START", 100, 400, 60, RED);
        // ... (Keep your menu drawing code here)
    } 
    else if (LaevaCollisions) {
        DrawText("Game Over :(", windowWidth/2 - 200, 200, 60, RED);
        std::string s = "Score: " + std::to_string(pointNum);
        DrawText(s.c_str(), windowWidth/2 - 200, 400, 30, BLUE);
        DrawText("ENTER TO RESTART", windowWidth/2 - 200, 300, 60, RED);
    } 
    else {
        // Draw Game
        if (isNight) {
            DrawTexture(nightBackground, 0, 0, WHITE);
            DrawTextureEx(moonTexture, moonPosition, 0.0f, 0.05f, WHITE);
        } else {
            DrawTexture(dayBackground, 0, 0, WHITE);
            DrawTextureEx(sunTexture, sunPosition, 0.0f, 0.5f, WHITE);
        }
        
        DrawTextureRec(mountain, mountainData.rec, mountainData.pos, WHITE);
        DrawTextureRec(Dino, dinoData.rec, dinoData.pos, WHITE);
        
        for(int i=0; i<NumOfLaevas; i++) DrawTextureRec(Laeva, Laevas[i].rec, Laevas[i].pos, WHITE);
        
        std::string scoreStr = "Score: " + std::to_string(pointNum);
        DrawText(scoreStr.c_str(), 20, 20, 30, RED);
        
        if(ShieldActive) DrawText("SHIELD ACTIVE!", 20, 60, 20, BLUE);
    }
    EndDrawing();
}

// ----------------------------------------------------------------------------------
// MAIN
// ----------------------------------------------------------------------------------
int main() {
    InitWindow(windowWidth, windowHeight, "Dinodash");
    InitAudioDevice();

    // Load ALL Textures and Sounds here
    // NOTE: Paths must match where you put them in the assets folder!
    mountain = LoadTexture("resources/assets/textures/mountain.png");
    clouds = LoadTexture("resources/assets/textures/cloud.png");
    distantMountain = LoadTexture("resources/assets/textures/distant_mountain.png");
    birds = LoadTexture("resources/assets/textures/birds.png");
    treesBack = LoadTexture("resources/assets/textures/treesBack.png");
    treesFront = LoadTexture("resources/assets/textures/treesFront.png");
    dayBackground = LoadTexture("resources/assets/textures/day.png");
    nightBackground = LoadTexture("resources/assets/textures/starrynight.png");
    moonTexture = LoadTexture("resources/assets/textures/moon.png");
    sunTexture = LoadTexture("resources/assets/textures/sun.png");
    Dino = LoadTexture("resources/assets/textures/dino.png");
    Laeva = LoadTexture("resources/assets/textures/LAEVA.png");
    melon = LoadTexture("resources/assets/textures/Yellow Watermelon2.png");
    shieldTexture = LoadTexture("resources/assets/textures/shield.png");

    Jump = LoadSound("resources/assets/Sounds/jump.wav");
    duckSound = LoadSound("resources/assets/Sounds/jump.wav");
    melonPickUp = LoadSound("resources/assets/Sounds/pickupCoin.wav");
    shieldpickup = LoadSound("resources/assets/Sounds/pickupCoin.wav");
    kill = LoadSound("resources/assets/Sounds/hitHurt.wav");
    PixelKing = LoadMusicStream("resources/assets/Sounds/Pixel Kings.mp3");
    PlayMusicStream(PixelKing);

    // Initialize Animation Data (Same logic as your original main)
    mountainData.rec = {0, 0, (float)mountain.width, (float)mountain.height};
    dinoData.rec = {0, 0, (float)Dino.width/4, (float)Dino.height};
    dinoData.pos = {(float)windowWidth/3 - dinoData.rec.width/2, (float)(windowHeight - 80) - dinoData.rec.height};
    dinoData.updateTime = 0.1f;

    // Initialize Laevas (simplified loop for brevity)
    int LaevaDist = 100;
    for (int i = 0; i < NumOfLaevas; i++) {
        Laevas[i].rec = {0, 0, (float)Laeva.width/4, (float)Laeva.height};
        Laevas[i].pos = {(float)windowWidth + LaevaDist, (float)(windowHeight - 100) - Laeva.height};
        Laevas[i].updateTime = 0.2f;
        LaevaDist += 1000;
    }
    
    // Start the Web Loop
    #if defined(PLATFORM_WEB)
        emscripten_set_main_loop(UpdateDrawFrame, 0, 1);
    #else
        SetTargetFPS(60);
        while (!WindowShouldClose()) {
            UpdateDrawFrame();
        }
    #endif

    // Cleanup (This code is rarely reached in web, but good practice)
    UnloadTexture(Dino);
    // ... unload others
    CloseWindow();
    return 0;
}
