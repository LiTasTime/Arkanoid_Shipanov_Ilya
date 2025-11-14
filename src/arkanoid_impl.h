#pragma once

#include "arkanoid.h"
#include "Bricks.h"

#define USE_ARKANOID_IMPL



class ArkanoidImpl : public Arkanoid
{
public:
    void reset(const ArkanoidSettings& settings) override;
    void update(ImGuiIO& io, ArkanoidDebugData& debug_data, float elapsed) override;
    void draw(ImGuiIO& io, ImDrawList& draw_list) override;



private:
    
    BricksManager bricks_manager;
    
    bool bricks_initialized = false; 

    void update_ball(ImGuiIO& io, ArkanoidDebugData& debug_data, float elapsed);
    void draw_ball(ImGuiIO& io, ImDrawList& draw_list);
    void add_debug_hit(ArkanoidDebugData& debug_data, const Vect& pos, const Vect& normal);
    
    //carriage
    void update_carriage(ImGuiIO& io, float elapsed);
    void draw_carriage(ImGuiIO& io, ImDrawList& draw_list);
    float posX = 500.0f;              
    float posY = 500.0f;              
    float carriage_width = 0.0f;      
    float carriage_height = 20.0f;    
    float carriage_speed = 0.0f;

    //Game
    void drawGameOverScreen(ImGuiIO& io);
    void drawVictoryScreen(ImGuiIO& io);
    void Restart();

    // Ball
    Vect world_size = Vect(0.0f);
    Vect world_to_screen = Vect(0.0f);
    Vect ball_position = Vect(0.0f);
    Vect ball_velocity = Vect(0.0f);
    float ball_radius = 0.0f;
    float ball_initial_speed = 0.0f;
    int hit_counter = 0;

    //Bricks data
    int bricks_columns;
    int bricks_rows;
    float bricks_columns_padding;
    float bricks_rows_padding;
        
};



