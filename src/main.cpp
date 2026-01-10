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
// GLOBAL VARIABLES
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
    
    // FIX 3: Restored spacing to 10000 (was 1000) so axes don't bunch up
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
        LaevaDist += 10000; 
    }

    // Reset Melons
    for (int i = 0; i < NumOfMelon; i++) {
        Melons[i].pos.x = windowWidth + GetRandomValue(2000, 20000);
    }
}

// ----------------------------------------------------------------------------------
// MAIN LOOP FUNCTION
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
        moonPosition.x -= 6 * dt; 
        if (moonPosition.x < -100) moonPosition.x = windowWidth + 100;
    }

    if (Menu) {
        if (IsKeyPressed(KEY_ENTER)) Menu = false;
        if (MusicOn) UpdateMusicStream(PixelKing);
        if (IsKeyPressed(KEY_Q)) MusicOn = false;
    } 
    else if (LaevaCollisions) {
        if (IsKeyPressed(KEY_ENTER)) ResetGame();
        // Stop music on death if you want, or keep playing
        StopMusicStream(PixelKing);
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
        
        // Laevas Movement
        for (int i = 0; i < NumOfLaevas; i++) {
            if (Laevas[i].pos.x <= -Laevas[i].rec.width) {
                 // FIX 3: Restored original random stagger logic
                 Laevas[i].pos.x = windowWidth + i*GetRandomValue(100,500);
            } else {
                Laevas[i].pos.x -= ObjectSpeed * dt;
            }
            
            // Collision Laeva
            Rectangle laevaRec = { Laevas[i].pos.x + 30, Laevas[i].pos.y + 30, Laevas[i].rec.width - 60, Laevas[i].rec.height - 60 };
            Rectangle dinoRec = { dinoData.pos.x + 30, dinoData.pos.y + 30, dinoData.rec.width - 60, dinoData.rec.height - 60 };
            
            if (CheckCollisionRecs(laevaRec, dinoRec) && !DinoIsDuck && !ShieldActive) {
                LaevaCollisions = true;
                PlaySound(kill);
            }
        }

        // Melons Movement & Collision
        for (int i = 0; i < NumOfMelon; i++) {
            if (Melons[i].pos.x <= 0) {
                Melons[i].pos.x = windowWidth + GetRandomValue(2000, 20000);
            } else {
                Melons[i].pos.x -= ObjectSpeed * dt;
            }
            
            Rectangle melonRec = { Melons[i].pos.x + 5, Melons[i].pos.y + 5, Melons[i].rec.width - 10, Melons[i].rec.height - 10 };
            Rectangle dinoRec = { dinoData.pos.x + 30, dinoData.pos.y + 30, dinoData.rec.width - 60, dinoData.rec.height - 60 };

            if (CheckCollisionRecs(melonRec, dinoRec)) {
                PlaySound(melonPickUp);
                pointNum += 10;
                Melons[i].pos.x = windowWidth + GetRandomValue(2000, 20000);
            }
        }

        // Shields Movement & Collision
        for (int i = 0; i < NumOfShields; i++) {
            if (Shields[i].pos.x <= 0) {
                Shields[i].pos.x = windowWidth + GetRandomValue(2500, 10000);
                Shields[i].pos.y = (windowHeight - GetRandomValue(150, 300)) - shieldTexture.height;
            } else {
                Shields[i].pos.x -= ObjectSpeed * dt;
            }
            
            Rectangle shieldRec = { Shields[i].pos.x + 5, Shields[i].pos.y + 5, Shields[i].rec.width - 10, Shields[i].rec.height - 10 };
            Rectangle dinoRec = { dinoData.pos.x + 30, dinoData.pos.y + 30, dinoData.rec.width - 60, dinoData.rec.height - 60 };

            if (CheckCollisionRecs(shieldRec, dinoRec)) {
                ShieldActive = true;
                ShieldDuration = 3.0f;
                PlaySound(shieldpickup);
                Shields[i].pos.x = windowWidth + GetRandomValue(2500, 10000);
                Shields[i].pos.y = (windowHeight - GetRandomValue(150, 300)) - shieldTexture.height;
            }
        }
        
        // Backgrounds (Parallax)
        // Mountain
        if (mountainData.pos.x <= -mountain.width) mountainData.pos.x = mountain.width;
        else mountainData.pos.x -= mountainSpeed * dt;

        // Clouds
        for (int i = 0; i < numClouds; i++) {
            if (cloudsData[i].pos.x <= -clouds.width) {
                cloudsData[i].pos.x = windowWidth + GetRandomValue(0, 100);
                cloudsData[i].pos.y = GetRandomValue(50, 150);
            } else {
                cloudsData[i].pos.x -= cloudsSpeed * dt;
            }
        }

        // Distant Mountain
        if (distantMountainData.pos.x <= -distantMountain.width) {
            distantMountainData.pos.x = windowWidth + GetRandomValue(0, 450);
        } else {
            distantMountainData.pos.x -= distantMountainSpeed * dt;
        }

        // Birds
        if (birdsData.pos.x <= -200) birdsData.pos.x = 10000;
        else birdsData.pos.x -= birdsSpeed * dt;

        // Trees
        if (treesFrontData.pos.x <= -treesFront.width) treesFrontData.pos.x = treesFront.width;
        else treesFrontData.pos.x -= ObjectSpeed * dt;

        if (treesBackData.pos.x <= -treesBack.width) treesBackData.pos.x = treesBack.width;
        else treesBackData.pos.x -= treesBackSpeed * dt;
    }

    // --- DRAW ---
    BeginDrawing();
    ClearBackground(WHITE);

    if (Menu) {
        DrawText("Welcome to the Story of Glino the Dino!", 100, 100, 40, BLACK);
        DrawText("It wasn't asteriods that killed the Dinos...", 100, 150, 40, BLACK);
        DrawText("It was an axe called Laeva!", 100, 200, 40, RED);
        DrawText("Help Glino avoiding certain DEATH!", 100, 250, 40, BLACK);
        DrawTextureRec(Dino, dinoData.rec, dinoData.pos, WHITE);
        
        DrawText("CONTROLS", 850, 450, 40, RED);
        DrawText(">>SPACE<< TO JUMP OVER AXES", 800, 500, 20, BLUE);
        DrawText(">>S<< TO DUCK UNDER AXES", 800, 550, 20, BLUE);
        // FIX 1: Added missing Q and E instructions
        DrawText(">>Q<< TO TURN MUSIC OFF", 800, 600, 20, BLUE);
        DrawText(">>E<< TO TURN MUSIC ON", 800, 650, 20, BLUE);
        
        DrawText("ENTER TO START", 100, 400, 60, RED);

        int achievementY = 500;
        if (achievementsUnlocked[0]) { DrawText("Achievement: First 50 Points!", 50, achievementY, 20, GOLD); achievementY += 30; }
        if (achievementsUnlocked[1]) { DrawText("Achievement: Scored 100 Points!", 100, achievementY, 20, GOLD); achievementY += 30; }
        if (achievementsUnlocked[2]) { DrawText("Achievement: Survived 5 Minutes!", 400, achievementY, 20, GOLD); achievementY += 30; }
    } 
    else if (LaevaCollisions) {
        // FIX 2: Restored Game Over screen layout to match screenshot
        DrawText("Game Over, Dino Died :(", windowWidth/2 - 200, 200, 60, RED);
        DrawText("ENTER TO RESTART", windowWidth/2 - 200, 300, 60, RED);
        
        std::string s = "Score: " + std::to_string(pointNum);
        DrawText(s.c_str(), windowWidth/2 - 200, 400, 30, BLUE);

        // Show controls again on Game Over
        DrawText("CONTROLS", 850, 450, 40, RED);
        DrawText(">>SPACE<< TO JUMP OVER AXES", 800, 500, 20, BLUE);
        DrawText(">>S<< TO DUCK UNDER AXES", 800, 550, 20, BLUE);
        DrawText(">>Q<< TO TURN MUSIC OFF", 800, 600, 20, BLUE);
        DrawText(">>E<< TO TURN MUSIC ON", 800, 650, 20, BLUE);
        
        // Show achievements on Game Over
        int achievementY = 500;
        if (achievementsUnlocked[0]) { DrawText("Achievement: First 50 Points!", 50, achievementY, 20, GOLD); achievementY += 30; }
        if (achievementsUnlocked[1]) { DrawText("Achievement: Scored 100 Points!", 100, achievementY, 20, GOLD); achievementY += 30; }
        if (achievementsUnlocked[2]) { DrawText("Achievement: Survived 5 Minutes!", 400, achievementY, 20, GOLD); achievementY += 30; }
    } 
    else {
        // Draw Game Background
        if (isNight) {
            DrawTexture(nightBackground, 0, 0, WHITE);
            DrawTextureEx(moonTexture, moonPosition, 0.0f, 0.05f, WHITE);
        } else {
            DrawTexture(dayBackground, 0, 0, WHITE);
            DrawTextureEx(sunTexture, sunPosition, 0.0f, 0.5f, WHITE);
        }
        
        // Draw Parallax Elements
        DrawLine(0, (windowHeight - 350) + dinoData.rec.height, windowWidth, (windowHeight - 350) + dinoData.rec.height, BLACK);
        DrawTextureRec(mountain, mountainData.rec, mountainData.pos, WHITE);
        for (int i = 0; i < numClouds; i++) DrawTextureRec(clouds, cloudsData[i].rec, cloudsData[i].pos, WHITE);
        DrawTextureRec(distantMountain, distantMountainData.rec, distantMountainData.pos, WHITE);
        DrawTextureRec(birds, birdsData.rec, birdsData.pos, WHITE);
        DrawTextureRec(treesBack, treesBackData.rec, treesBackData.pos, WHITE);
        DrawTextureRec(treesFront, treesFrontData.rec, treesFrontData.pos, WHITE);
        DrawLine(0, (windowHeight - 250) + dinoData.rec.height, windowWidth, (windowHeight - 250) + dinoData.rec.height, BLACK);

        // Draw Entities
        DrawTextureRec(Dino, dinoData.rec, dinoData.pos, WHITE);
        for(int i=0; i<NumOfLaevas; i++) DrawTextureRec(Laeva, Laevas[i].rec, Laevas[i].pos, WHITE);
        for(int i=0; i<NumOfMelon; i++) DrawTextureRec(melon, Melons[i].rec, Melons[i].pos, WHITE);
        for(int i=0; i<NumOfShields; i++) DrawTextureRec(shieldTexture, Shields[i].rec, Shields[i].pos, WHITE);

        // UI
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

    // 1. Load Textures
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

    // 2. INITIALIZE ANIMATION DATA
    
    // Mountain
    mountainData.rec = {0, 0, (float)mountain.width, (float)mountain.height};
    mountainData.pos = {0, 0};
    mountainData.frame = 0; mountainData.runntingTime = 0; mountainData.updateTime = 0;

    // Clouds
    for (int i = 0; i < numClouds; i++) {
        cloudsData[i].rec = {0, 0, (float)clouds.width, (float)clouds.height};
        cloudsData[i].pos.x = windowWidth + GetRandomValue(200 * i, 400 * i);
        cloudsData[i].pos.y = GetRandomValue(50, 150);
        cloudsData[i].frame = 0; cloudsData[i].runntingTime = 0; cloudsData[i].updateTime = 0;
    }

    // Distant Mountain
    distantMountainData.rec = {0, 0, (float)distantMountain.width, (float)distantMountain.height};
    distantMountainData.pos = {0, (float)windowHeight - 700};
    distantMountainData.frame = 0; distantMountainData.runntingTime = 0; distantMountainData.updateTime = 0;

    // Birds
    birdsData.rec = {0, 0, (float)birds.width, (float)birds.height};
    birdsData.pos = {0, 0};
    birdsData.frame = 0; birdsData.runntingTime = 0; birdsData.updateTime = 0;

    // Trees
    treesBackData.rec = {0, 0, (float)treesBack.width, (float)treesBack.height};
    treesBackData.pos = {(float)treesBack.width, 0};
    treesBackData.frame = 0; treesBackData.runntingTime = 0; treesBackData.updateTime = 0;

    treesFrontData.rec = {0, 0, (float)treesFront.width, (float)treesFront.height};
    treesFrontData.pos = {(float)treesFront.width, 0};
    treesFrontData.frame = 0; treesFrontData.runntingTime = 0; treesFrontData.updateTime = 0;

    // Dino
    dinoData.rec = {0, 0, (float)Dino.width/4, (float)Dino.height};
    dinoData.pos = {(float)windowWidth/3 - dinoData.rec.width/2, (float)(windowHeight - 80) - dinoData.rec.height};
    dinoData.updateTime = 0.1f;

    // Laevas
    // FIX 3: Restored spacing to 10000 (was 1000) so axes don't bunch up
    int LaevaDist = 100;
    for (int i = 0; i < NumOfLaevas; i++) {
        Laevas[i].rec = {0, 0, (float)Laeva.width/4, (float)Laeva.height};
        Laevas[i].pos = {(float)windowWidth + LaevaDist, (float)(windowHeight - 100) - Laeva.height};
        Laevas[i].updateTime = 0.2f;
        LaevaDist += 10000; 
    }

    // Melons
    int MelonDist = 1000;
    for (int i = 0; i < NumOfMelon; i++) {
        Melons[i].rec = {0, 0, (float)melon.width, (float)melon.height};
        Melons[i].pos.x = windowWidth + MelonDist;
        Melons[i].pos.y = (windowHeight - 200) - melon.height;
        Melons[i].frame = 0; Melons[i].runntingTime = 0; Melons[i].updateTime = 0.2f;
        MelonDist += 2000;
    }

    // Shields
    for (int i = 0; i < NumOfShields; i++) {
        Shields[i].rec = {0, 0, (float)shieldTexture.width, (float)shieldTexture.height};
        Shields[i].pos.x = windowWidth + GetRandomValue(2500, 10000);
        Shields[i].pos.y = (windowHeight - GetRandomValue(150, 300)) - shieldTexture.height;
        Shields[i].frame = 0; Shields[i].runntingTime = 0; Shields[i].updateTime = 0.0f;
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

    // Cleanup
    UnloadTexture(Dino);
    // ... unload others
    CloseWindow();
    return 0;
}
