#include <stdio.h>
#include <stdlib.h>
#include <raylib.h>
#include <math.h>
typedef struct {
    float mass;
    float r;
    float velx,vely;
    Vector2 position;
}Planet;
typedef struct {
    Planet** pplanet;
    int count;
}Base;
void addElement(Base *b, Planet *p);
void drawPlanet(Planet p);
void draw(Base *b);
void update(Base *b);
void updatePlanet(Planet *p);
void updatePlanetVel(Base *b, int count);// wie brauchen hier alle planeten wegen den beschleunigungen
void planetColision(Base *b, int planeti, int planetj);
Planet* createPlanet(float mass, float r, Vector2 pos, float vx, float vy);
int main(){
    const int screenWidth = 800;
    const int screenHeight = 450;
    Planet *A = createPlanet(10,10,(Vector2){200,112},0,10);
    Planet *C = createPlanet(10,10,(Vector2){600,377},0,-10);
    Base B = {NULL,0};
    addElement(&B, A);
    addElement(&B, C);
    InitWindow(screenWidth, screenHeight, "raylib [core] example - basic window");
    while (!WindowShouldClose()) // Detect window close button or ESC key
    {
        ClearBackground(RAYWHITE);
        BeginDrawing();
        update(&B);
        draw(&B);
        DrawFPS(10, 10);
        EndDrawing();
    }
    return 0;
}
void addElement(Base *b, Planet *p) {
    b->pplanet = realloc( b->pplanet, (b->count + 1) * sizeof(Planet*));
    b->pplanet[b->count++] = p;
}
void draw(Base *b){
    for (int i = 0; i < b->count; i++) {
        drawPlanet(*b->pplanet[i]);
    }
}
void drawPlanet(Planet p){
    DrawCircleV(p.position , p.r, RED);
}
Planet* createPlanet(float mass, float r, Vector2 pos, float vx, float vy) {
    Planet *p = malloc(sizeof(Planet));
    p->mass = mass;
    p->r = r;
    p->position = pos;
    p->velx = vx;
    p->vely = vy;
    return p;
}
void update(Base *b){
    
    for (int i = 0; i < b->count; i++) {
        updatePlanetVel(b, i);
        updatePlanet(b->pplanet[i]);
    }
}
void updatePlanet(Planet *p){
    float dt = GetFrameTime();
    p->position.x += p->velx*dt;
    p->position.y += p->vely*dt;
}
void updatePlanetVel(Base *b, int count){
    #define G 6.67430e4
    for (int i = 0; i < b->count; i++) {
        if (i == count) continue; // skip self
        float dx = (-b->pplanet[count]->position.x + b->pplanet[i]->position.x);
        float dy = (-b->pplanet[count]->position.y +b->pplanet[i]->position.y);
        float distance = dx*dx + dy*dy;
        if (sqrt(distance) == b->pplanet[count]->r) continue; // avoid division by zero
        if (sqrt(distance)< b->pplanet[i]->r) continue; // avoid collision
        float Force = G * b->pplanet[count]->mass * b->pplanet[i]->mass / distance;
        float accx = (Force * dx / sqrt(distance)) / b->pplanet[count]->mass;
        float accy = (Force * dy / sqrt(distance)) / b->pplanet[count]->mass;
        b->pplanet[count]->velx += accx * GetFrameTime();
        b->pplanet[count]->vely += accy * GetFrameTime();
    }
}
void planetColision(Base *b, int planeti, int planetj){
    // thies function handles the colision of two planets with the elastical collision formula
}