#include "Bricks.h"
#include <algorithm>
#include <cmath>
#include <stdio.h>

Brick::Brick(Vect pos, Vect sz, ImColor col, int scr)
    : position(pos), size(sz), color(col), score_value(scr) {}

std::vector<ImColor> BricksManager::generateRandomColors(int count) const {
    
    const std::vector<ImColor> base_colors = {
        ImColor(255, 105, 180),  // Pink
        ImColor(135, 206, 250), // Blue
        ImColor(255, 165, 0), // Orange
        ImColor(147, 112, 219), // Violet
        ImColor(64, 224, 208), // Turquoise
        ImColor(220, 20, 60), // Scarlet
        ImColor(50, 205, 50), // Lime
        ImColor(240, 230, 140) // Khaki
    };

    std::vector<ImColor> colors;
    std::sample(
        base_colors.begin(),
        base_colors.end(),
        std::back_inserter(colors),
        count,
        std::mt19937{ std::random_device{}() }
    );

    return colors;
}


void BricksManager::generateBricks(const Vect& world_size,
    int columns, int rows,
    float columns_padding, float rows_padding) {
    bricks.clear();
    
    const float horizontal_margin = world_size.x * 0.025f;
    const float available_width = world_size.x - 2 * horizontal_margin;

    const float brick_width = (available_width - (columns - 1) * columns_padding) / columns;
    const float brick_height = world_size.y * 0.04f;

    
    auto colors = generateRandomColors(rows);
    std::shuffle(colors.begin(), colors.end(), std::mt19937(std::random_device{}()));

    for (int row = 0; row < rows; ++row) {
        const float y = rows_padding + row * (brick_height + rows_padding);
        const ImColor color = colors[row % 5];
        const int brickScore = (row + 1) * 10;

        for (int col = 0; col < columns; ++col) {
            const float x = horizontal_margin + col * (brick_width + columns_padding);
            bricks.emplace_back(
                Vect(x, y),
                Vect(brick_width, brick_height),
                color,
                brickScore
            );
        }
    }
    printf("Generated %zu bricks\n", bricks.size());
}

void BricksManager::drawBricks(ImDrawList& draw_list, const Vect& world_to_screen) const {
    for (const auto& brick : bricks) {
        if (!brick.alive) continue;

        const Vect screen_min = brick.position * world_to_screen;
        const Vect screen_max = (brick.position + brick.size) * world_to_screen;

        draw_list.AddRectFilled(
            ImVec2(screen_min.x, screen_min.y),
            ImVec2(screen_max.x, screen_max.y),
            brick.color,
            3.0f
        );
    }
}

bool BricksManager::handleBrickCollisions(Vect& ball_position,
    float ball_radius,
    Vect& ball_velocity,
    int& score) {
    bool collision_happened = false;
    static size_t last_brick_count = bricks.size();

    for (auto& brick : bricks) {
        if (!brick.alive) continue;

        const Vect brick_min = brick.position;
        const Vect brick_max = brick.position + brick.size;
        const Vect ball_min = ball_position - Vect(ball_radius);
        const Vect ball_max = ball_position + Vect(ball_radius);

        if (ball_max.x > brick_min.x &&
            ball_min.x < brick_max.x &&
            ball_max.y > brick_min.y &&
            ball_min.y < brick_max.y)
        {
            const float overlaps[] = {
                ball_max.x - brick_min.x,
                brick_max.x - ball_min.x,
                ball_max.y - brick_min.y,
                brick_max.y - ball_min.y
            };

            size_t min_index = 0;
            float min_overlap = overlaps[0];
            for (size_t i = 1; i < 4; ++i) {
                if (overlaps[i] < min_overlap) {
                    min_overlap = overlaps[i];
                    min_index = i;
                }
            }

            switch (min_index) {
            case 0:
                ball_position.x -= min_overlap;
                ball_velocity.x = -std::abs(ball_velocity.x);
                break;
            case 1:
                ball_position.x += min_overlap;
                ball_velocity.x = std::abs(ball_velocity.x);
                break;
            case 2:
                ball_position.y -= min_overlap;
                ball_velocity.y = -std::abs(ball_velocity.y);
                break;
            case 3:
                ball_position.y += min_overlap;
                ball_velocity.y = std::abs(ball_velocity.y);
                break;
            }

            score += brick.score_value;
            brick.alive = false;
            collision_happened = true;
            break;
        }
    }

    if (collision_happened) {
        bricks.erase(
            std::remove_if(bricks.begin(), bricks.end(),
                [](const Brick& b) { return !b.alive; }),
            bricks.end()
        );

        if (last_brick_count != bricks.size()) {
            printf("Bricks: %zu\n", bricks.size());
            last_brick_count = bricks.size();
        }
    }

    return collision_happened;
}