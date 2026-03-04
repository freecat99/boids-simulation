#include "raylib.h"
#include <raymath.h>
#include <cstddef>
#include <cstdlib>
#include <ctime>
#include <iostream>

/////////////////////
//// Constants
const int SCREEN_WIDTH = 1280;
const int SCREEN_HEIGHT = 720;
const std::size_t NUM_BOIDS = 500;

const float BOID_RADIUS = 6.f;
const float BOID_DIAMETER = 2.f* BOID_RADIUS;
const float BOID_SEARCH_SEPARATION_RADIUS_SQUARED = 30*30;
const float BOID_SEARCH_VISIBLE_RADIUS_SQUARED = 50*50;

const float SEPARATION_FACTOR = 0.8f;
const float ALIGNMENT_FACTOR = 0.1f;
const float COHESION_FACTOR = 0.4f;



/////////////////////
//// Utilities
inline float decimal() noexcept{
    
    return static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
};

Vector2 RotateAround(Vector2 point, Vector2 origin, float angle) {
    float s = sinf(angle);
    float c = cosf(angle);
    float dx = point.x - origin.x;
    float dy = point.y - origin.y;
    return {
        origin.x + dx * c - dy * s,
        origin.y + dx * s + dy * c
    };
}


struct Boid{
    
    Vector2 position;
    Vector2 velocity;
    
};



int main(void)
{
    srand(time(NULL));

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "boids");

    struct Boid boids[NUM_BOIDS];
    std::size_t i,j;

    for(i=0; i<NUM_BOIDS; i++){
        boids[i].position = {
            .x = decimal() * SCREEN_WIDTH,
            .y = decimal() * SCREEN_HEIGHT
        };
        boids[i].velocity = {
            .x = decimal() * 40.f - 20.f,
            .y = decimal() * 40.f - 20.f
        }; 
    }

    SetTargetFPS(30);   

    while (!WindowShouldClose())    
    {

        const float dt = GetFrameTime();

        for(i=0; i<NUM_BOIDS; i++){
            Boid &b = boids[i];

            float neighboring_boids = 0;

            Vector2 separation =   { 0, 0 };
            Vector2 sum_position = { 0, 0 };
            Vector2 sum_velocity = { 0, 0 };

            for (j = 0; j < NUM_BOIDS; ++j) {
                if (i == j) continue;

                Boid& other = boids[j];
                const float distance_squared = Vector2DistanceSqr(b.position, other.position);
                if (distance_squared < BOID_SEARCH_SEPARATION_RADIUS_SQUARED)
                {
                    separation.x += b.position.x - other.position.x;
                    separation.y += b.position.y - other.position.y;
                }
                else if (distance_squared < BOID_SEARCH_VISIBLE_RADIUS_SQUARED)
                {
                    ++neighboring_boids;

                    sum_position.x += other.position.x;
                    sum_position.y += other.position.y;

                    sum_velocity.x += other.velocity.x;
                    sum_velocity.y += other.velocity.y;
                }
            }

            // separation
            b.velocity.x += separation.x * SEPARATION_FACTOR;
            b.velocity.y += separation.y * SEPARATION_FACTOR;
            
            if (neighboring_boids > 0)
            {
                // alignment
                b.velocity.x += (sum_velocity.x / neighboring_boids - b.velocity.x) * ALIGNMENT_FACTOR;
                b.velocity.y += (sum_velocity.y / neighboring_boids - b.velocity.y) * ALIGNMENT_FACTOR;

                // cohesion
                b.velocity.x += (sum_position.x / neighboring_boids - b.position.x) * COHESION_FACTOR;
                b.velocity.y += (sum_position.y / neighboring_boids - b.position.y) * COHESION_FACTOR;
            }
            
            
            //changes position of boid based of its velocity
            b.velocity = Vector2ClampValue(b.velocity, 20.f, 100.f);
            b.position.x += b.velocity.x * dt;
            b.position.y += b.velocity.y * dt;
            
            
            //sets position of boid incase of passing out of screen
            if (b.position.x < 0)                b.position.x = SCREEN_WIDTH - BOID_DIAMETER;
            else if (b.position.x > SCREEN_WIDTH) b.position.x = BOID_DIAMETER;

            if (b.position.y < 0)                b.position.y = SCREEN_HEIGHT - BOID_DIAMETER;
            else if (b.position.y > SCREEN_HEIGHT) b.position.y = BOID_DIAMETER;

            /* 
            if(b.position.x<=0){
                b.velocity.x *= -1;
                b.position.x = 0;
            }else if((b.position.x + BOID_RADIUS)>=SCREEN_WIDTH){
                b.velocity.x *= -1;
                b.position.x = SCREEN_WIDTH;
            }else if(b.position.y<=0){
                b.velocity.y *= -1;
                b.position.y = 0;
            }else if((b.position.y + BOID_RADIUS)>=SCREEN_HEIGHT){
                b.velocity.y *= -1;
                b.position.y = SCREEN_HEIGHT;
            }  
            */

            /* const float WALL_MARGIN = 50.f;
            const float WALL_FORCE = 2000.f;

            if (b.position.x < WALL_MARGIN)
                b.velocity.x += WALL_FORCE * dt;

            if (b.position.x > SCREEN_WIDTH - WALL_MARGIN)
                b.velocity.x -= WALL_FORCE * dt;

            if (b.position.y < WALL_MARGIN)
                b.velocity.y += WALL_FORCE * dt;

            if (b.position.y > SCREEN_HEIGHT - WALL_MARGIN)
                b.velocity.y -= WALL_FORCE * dt;
            
            b.position.x = Clamp(b.position.x, 0.f, (float)SCREEN_WIDTH);
            b.position.y = Clamp(b.position.y, 0.f, (float)SCREEN_HEIGHT); */
        }


        BeginDrawing();

            ClearBackground(BLACK);

            for(i=0; i<NUM_BOIDS; i++){
                const Boid& b = boids[i];
                //DrawCircle(b.position.x, b.position.y, BOID_RADIUS, SKYBLUE);
                /* 
                const float angle = atan2f(b.velocity.x, b.velocity.y); 
                const float TIP_LENGTH  = BOID_DIAMETER;   // how far the tip sticks out
                const float BASE_SPREAD = 2.5f;

                Vector2 tip   = { b.position.x + cosf(angle) * TIP_LENGTH,
                                b.position.y + sinf(angle) * TIP_LENGTH };
                Vector2 left  = { b.position.x + cosf(angle + BASE_SPREAD) * BOID_RADIUS,
                                b.position.y + sinf(angle + BASE_SPREAD) * BOID_RADIUS };
                Vector2 right = { b.position.x + cosf(angle - BASE_SPREAD) * BOID_RADIUS,
                                b.position.y + sinf(angle - BASE_SPREAD) * BOID_RADIUS };

                DrawTriangle(tip, right, left, SKYBLUE);
                */

                float angle = atan2f(b.velocity.y, b.velocity.x) + PI / 2.0f;

                // define triangle in local space (pointing upward, centered on position)
                Vector2 tip    = { b.position.x, b.position.y - BOID_DIAMETER};
                Vector2 left   = { b.position.x - BOID_RADIUS,  b.position.y + BOID_RADIUS };
                Vector2 right  = { b.position.x + BOID_RADIUS,  b.position.y + BOID_RADIUS };

                // rotate all three vertices around the boid's position
                tip   = RotateAround(tip,   b.position, angle);
                left  = RotateAround(left,  b.position, angle);
                right = RotateAround(right, b.position, angle);

                DrawTriangle(tip, left, right, SKYBLUE);

                //std::cout<<"  "<<b.position.x<<"-"<<b.position.y;
                //void DrawCircle(int centerX, int centerY, float radius, Color color);   
                //void DrawTriangle(Vector2 v1, Vector2 v2, Vector2 v3, Color color);    (vertex in counter-clockwise order!)
            }

        EndDrawing();
    }

    CloseWindow();        

    return 0;
}
