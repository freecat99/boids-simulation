#include "raylib.h"
#include <raymath.h>
#include <cstddef>
#include <cstdlib>
#include <ctime>

/////////////////////
//// Constants
const int SCREEN_WIDTH = 1280;
const int SCREEN_HEIGHT = 720;
const std::size_t NUM_BOIDS = 2000;

const float BOID_RADIUS = 6.f;
const float BOID_DIAMETER = 2.f* BOID_RADIUS;
const float BOID_SEARCH_SEPARATION_RADIUS_SQUARED = 20*20;
const float BOID_SEARCH_VISIBLE_RADIUS_SQUARED = 50*50;

const float SEPARATION_FACTOR = 0.7f;
const float ALIGNMENT_FACTOR = 0.3f;
const float COHESION_FACTOR = 0.3f;



/////////////////////
//// Utilities
inline float decimal() noexcept{

    return static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
};


struct Boid{
    
    Vector2 position;
    Vector2 velocity;
    
};



int main(void)
{
    srand(time(NULL));

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "boids");

    Boid boids[NUM_BOIDS];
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

    SetTargetFPS(60);   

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
            b.velocity = Vector2ClampValue(b.velocity, 20.f, 150.f);
            b.position.x += b.velocity.x * dt;
            b.position.y += b.velocity.y * dt;
            
            
            //resets position of boid incase of passing out of screen
            if(b.position.x<0) b.position.x = SCREEN_WIDTH-BOID_DIAMETER;
            else if(b.position.x>SCREEN_WIDTH) b.position.x = BOID_DIAMETER;
            else if(b.position.y<0) b.position.y = SCREEN_HEIGHT-BOID_DIAMETER;
            else if(b.position.y>SCREEN_HEIGHT) b.position.y = BOID_DIAMETER;
        }


        BeginDrawing();

            ClearBackground(BLACK);

            for(i=0; i<NUM_BOIDS; i++){
                const Boid& b = boids[i];
                DrawCircle(b.position.x, b.position.y, BOID_RADIUS, RAYWHITE);    
            }

        EndDrawing();
    }

    CloseWindow();        

    return 0;
}
