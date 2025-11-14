#pragma once

#include "arkanoid.h"
#include <imgui.h>
#include <random> 


#define USE_ARKANOID_IMPL


struct Brick {
    Vect position;
    Vect size;
    bool alive = true;
    ImColor color;
    int score_value;

    Brick(Vect pos, Vect sz, ImColor col, int scr);
};

class BricksManager {
public:
    void generateBricks(const Vect& world_size,
        int columns, int rows,
        float columns_padding, float rows_padding);

    void drawBricks(ImDrawList& draw_list, const Vect& world_to_screen) const;

    bool handleBrickCollisions(Vect& ball_position,
        float ball_radius,
        Vect& ball_velocity,
        int& score);

    size_t count() const { return bricks.size(); }
    bool allDestroyed() const { return bricks.empty(); }

private:
    std::vector<Brick> bricks;
    std::vector<ImColor> generateRandomColors(int count) const;
};