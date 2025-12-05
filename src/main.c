#include <raylib.h>
#include <raymath.h>
#include <stdlib.h>
#include <time.h>

#define TILE 32
#define WALL 1
#define PATH 0
#define TIME_LIMIT 90.0f

int W, H;              
int **maze;

Sound dead;
Sound win;           

static const int dirs[4][2] = {{0,-1},{1,0},{0,1},{-1,0}}; 

void Shuffle(int arr[], int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = GetRandomValue(0, i);
        int t = arr[i]; //swapping with random value
        arr[i] = arr[j];
        arr[j] = t;
    }
}


void DFS(int x, int y) { //maze logic
    maze[y][x] = PATH;

    int waysofmovement[4] = {0, 1, 2, 3}; //movement of dfs dirn
    Shuffle(waysofmovement, 4);
    for (int i = 0; i < 4; i++) {
        int d = waysofmovement[i];
        int nx = x + dirs[d][0] * 2;
        int ny = y + dirs[d][1] * 2;
        if (nx > 0 && nx < W-1 && ny > 0 && ny < H-1 && maze[ny][nx] == WALL) {
            maze[y + dirs[d][1]][x + dirs[d][0]] = PATH;
            maze[ny][nx] = PATH;

            DFS(nx, ny); //recursive call
        }
    }
    return; //returns back to prev if it doesnt work out
}


typedef struct {
    Vector2 pos;
    int gx, gy;
    int dir;
    int nextdir;
    float speed;
    int lives;
} Player;

typedef struct {
    Vector2 pos;
    int gx, gy;
    int dir;
    float speed;
    Color color;
} Enemy;

Player player;
Enemy *enemies = NULL;
int enemycount = 4;
Vector2 exitpos; //target
bool won = false, gameover = false;
float timeleft = TIME_LIMIT;

void AllocateMaze() {
    maze = malloc(H * sizeof(int*));
    for (int i = 0; i < H; i++)
        maze[i] = malloc(W * sizeof(int));
}
void InitMaze() {
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++)
            maze[y][x] = WALL;

    DFS(1, 1); 
    maze[H-2][W-2] = PATH;

    player.gx = 1;
    player.gy = 1;
    player.pos = (Vector2){TILE * 1.5f, TILE * 1.5f};
    player.dir = 1;
    player.nextdir = 1;
    player.speed = 3.0f;
    player.lives = 3;

    exitpos = (Vector2){(W-2)*TILE + TILE/2, (H-2)*TILE + TILE/2};
    won = false;
    gameover = false;
    timeleft = TIME_LIMIT;
}



void SpawnEnemies(int n) {
    if (enemies) free(enemies); //clearing any buffer from prev games
    enemies = malloc(sizeof(Enemy) * n);

    Color colors[4] = {RED, PINK, ORANGE, GREEN};

    for (int i = 0; i < n; i++) {
        int gx, gy;
        do {
            gx = rand() % (W - 2) + 1;
            gy = rand() % (H - 2) + 1;

            
        } while (maze[gy][gx] != PATH || gx >= 0 && gx <= 4 && gy >= 0 && gy <= 4);

        enemies[i].gx = gx;
        enemies[i].gy = gy;
        enemies[i].pos = (Vector2){gx*TILE + TILE/2, gy*TILE + TILE/2};
        enemies[i].dir = rand() % 4;
        enemies[i].speed = 2.5f;
        enemies[i].color = colors[i % 4];
    }
}
bool IsPath(int gx, int gy) {
    return gx >= 0 && gy >= 0 && gx < W && gy < H && maze[gy][gx] == PATH;
}
void UpdatePlayer(float dt) {
    if (IsKeyDown(KEY_W)) player.nextdir = 0;
    if (IsKeyDown(KEY_D)) player.nextdir = 1;
    if (IsKeyDown(KEY_S)) player.nextdir = 2;
    if (IsKeyDown(KEY_A)) player.nextdir = 3;

    int nx = player.gx + dirs[player.nextdir][0];
    int ny = player.gy + dirs[player.nextdir][1];

    if (IsPath(nx,ny) && (int)player.pos.x % TILE == TILE/2 && (int)player.pos.y % TILE == TILE/2)
        player.dir = player.nextdir;

    int tx = player.gx + dirs[player.dir][0];
    int ty = player.gy + dirs[player.dir][1];

    if (IsPath(tx,ty)) {
        Vector2 target = {tx*TILE + TILE/2, ty*TILE + TILE/2};
        Vector2 d = Vector2Normalize(Vector2Subtract(target, player.pos));
        player.pos = Vector2Add(player.pos, Vector2Scale(d, player.speed * 60 * dt));

        if (Vector2Distance(player.pos, target) < 2.0f) {
            player.gx = tx;
            player.gy = ty;
            player.pos = target;
        }
    }
    if (Vector2Distance(player.pos, exitpos) < TILE * 0.5f){
        if(!won){
            PlaySound(win);
        }
        won = true;}
}
void UpdateEnemies(float dt) {
    for (int i = 0; i < enemycount; i++) {
        Enemy *e = &enemies[i];

        if (rand() % 100 < 3) {
            int opt[4], count = 0;

            for (int d = 0; d < 4; d++) {
                int nx = e->gx + dirs[d][0];
                int ny = e->gy + dirs[d][1];
                if (IsPath(nx,ny)) opt[count++] = d;
            }

            if (count > 0)
                e->dir = opt[rand() % count];
        }

        int tx = e->gx + dirs[e->dir][0];
        int ty = e->gy + dirs[e->dir][1];

        if (IsPath(tx,ty)) {
            Vector2 target = {tx*TILE+TILE/2, ty*TILE+TILE/2};
            Vector2 d = Vector2Normalize(Vector2Subtract(target, e->pos));
            e->pos = Vector2Add(e->pos, Vector2Scale(d, e->speed * 60 * dt));

            if (Vector2Distance(e->pos, target) < 2.0f) {
                e->gx = tx;
                e->gy = ty;
                e->pos = target;
            }
        }

        if (Vector2Distance(e->pos, player.pos) < TILE * 0.5f) {
            PlaySound(dead);
            player.lives--;
            player.gx = 1;
            player.gy = 1;
            player.pos = (Vector2){TILE*1.5f, TILE*1.5f};

            if (player.lives <= 0)
                gameover = true;
        }
    }
}
int main() {
    srand(time(NULL));
    InitWindow(800, 600, "Escape The Maze - Shreejeet");
    InitAudioDevice();
    Texture2D background = LoadTexture("image.jpg");
    Texture2D stone = LoadTexture("stone.jpg");
    dead = LoadSound("dying.mp3");
    win = LoadSound("win.mp3");
    SetTargetFPS(60);
    W = GetScreenWidth() / TILE;
    H = GetScreenHeight() / TILE;
    AllocateMaze();
    InitMaze();
    SpawnEnemies(enemycount);
    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        if (!won && !gameover)
            timeleft -= dt;
        if (timeleft <= 0 && !won) {
            timeleft = 0;
            gameover = true;
        }
        if (IsKeyPressed(KEY_ENTER) && (won || gameover)) {
            won = false;
            gameover = false;
            InitMaze();
            SpawnEnemies(enemycount);
        }
        if (!won && !gameover) {
            UpdatePlayer(dt);
            UpdateEnemies(dt);
        }
        BeginDrawing();
        ClearBackground(BLUE);
        DrawTexture(background, 0, 0, WHITE);

        for (int y = 0; y < H; y++){
            for (int x = 0; x < W; x++){
                if (maze[y][x] == WALL) {
                DrawTexture(stone, x * TILE, y * TILE, WHITE);
}}}


        DrawRectangle(exitpos.x - TILE/2, exitpos.y - TILE/2, TILE, TILE, GREEN);
        for (int i = 0; i < enemycount; i++){
            DrawCircleV(enemies[i].pos, TILE*0.3f, enemies[i].color);}
        DrawCircleV(player.pos, TILE * 0.35f, BLUE);
        DrawCircleLines(player.pos.x, player.pos.y, TILE * 0.35f, YELLOW);
        DrawText(TextFormat("Lives: %d", player.lives), 10, 10, 20, WHITE);
        DrawText(TextFormat("Time Left: %.1f", timeleft), 10, 35, 20,
                 (timeleft < 10 ? RED : YELLOW));
        if (won) {
            
            DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.6f));
            DrawText("YOU WIN!", GetScreenWidth()/2 - 120, GetScreenHeight()/2 - 40, 50, YELLOW);
            DrawText("Press Enter to Restart", GetScreenWidth()/2 - 150, GetScreenHeight()/2 + 20, 30, WHITE);
            DrawText("Press Esc to exit", GetScreenWidth()/2-150, GetScreenHeight()/2 +60, 30, WHITE );
            
        }
        if (gameover) {
            DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.85f));
            DrawText("GAME OVER", GetScreenWidth()/2 - 180, GetScreenHeight()/2 - 60, 60, RED);
            DrawText("Press Enter to Restart", GetScreenWidth()/2 - 150, GetScreenHeight()/2 + 20, 30, WHITE);
            
        }
        EndDrawing();
    }
    UnloadTexture(background);
    UnloadTexture(stone);
    UnloadSound(dead);
    UnloadSound(win);
    CloseAudioDevice();

    for (int i = 0; i < H; i++) free(maze[i]);
    free(maze);

    CloseWindow();
    return 0;
}
