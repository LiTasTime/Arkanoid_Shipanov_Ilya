#include "arkanoid_impl.h"
#include <GLFW/glfw3.h>

#include "imgui.h"     

bool game_over = false;
bool game_won = false;
int score = 0;

#ifdef USE_ARKANOID_IMPL
Arkanoid* create_arkanoid()
{
    return new ArkanoidImpl();
}
#endif

void ArkanoidImpl::reset(const ArkanoidSettings &settings)
{
    score = 0; // reset the score

    bricks_columns = settings.bricks_columns_count; 
    bricks_rows = settings.bricks_rows_count;       
    bricks_columns_padding = settings.bricks_columns_padding; 
    bricks_rows_padding = settings.bricks_rows_padding;
    
    world_size.x = settings.world_size[0];
    world_size.y = settings.world_size[1];
    

    ball_initial_speed = settings.ball_speed;
    ball_radius = settings.ball_radius;
    ball_velocity = Vect(0.0f, -ball_initial_speed);
    
    carriage_speed = settings.carriage_speed;
    carriage_width = settings.carriage_width;  
    
    //Carriage start position
    posX = world_size.x * 0.5f - carriage_width * 0.5f;  
    posY = world_size.y - carriage_height - 10.0f;  

    // Ball Start position
    ball_position.x = posX + carriage_width * 0.5f;  
    ball_position.y = posY - ball_radius - 10.0f;    

    bricks_initialized = false;
}

void ArkanoidImpl::update(ImGuiIO& io, ArkanoidDebugData& debug_data, float elapsed)
{
    if (!bricks_initialized)
    {
        // Generate Bricks from Bricks.cpp
        bricks_manager.generateBricks(world_size, bricks_columns, bricks_rows, bricks_columns_padding, bricks_rows_padding);
        bricks_initialized = true;
    }

    update_ball(io, debug_data, elapsed);
    update_carriage(io, elapsed); 

}

void ArkanoidImpl::draw(ImGuiIO& io, ImDrawList& draw_list)
{

    draw_ball(io, draw_list);
    if (game_over) drawGameOverScreen(io); 
    if (game_won) drawVictoryScreen(io);
    draw_carriage(io, draw_list); 
    bricks_manager.drawBricks(draw_list, world_to_screen);

    // Score Drawing
    ImGui::SetNextWindowPos(ImVec2(10, 10));
    ImGui::Begin("ScoreWindow", nullptr,
        ImGuiWindowFlags_NoTitleBar |
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoSavedSettings);

    ImGui::TextColored(ImVec4(1, 1, 0, 1), "Score: %d   ", score);

    ImGui::End();

    
}



void ArkanoidImpl::update_ball(ImGuiIO& io, ArkanoidDebugData& debug_data, float elapsed)
{
    world_to_screen = Vect(io.DisplaySize.x / world_size.x, io.DisplaySize.y / world_size.y);

    // process user input for ball test
    if (io.KeysDown[GLFW_KEY_H])
        ball_velocity.x -= 1.0f;

    if (io.KeysDown[GLFW_KEY_K])
        ball_velocity.x += 1.0f;

    if (io.KeysDown[GLFW_KEY_U])
        ball_velocity.y -= 1.0f;

    if (io.KeysDown[GLFW_KEY_J])
        ball_velocity.y += 1.0f;

    if (io.KeysDown[GLFW_KEY_ESCAPE])
        ball_velocity = Vect(0.0f, 0.0f);

    if (game_over)
        return; 
    
    // update ball position according its velocity and elapsed time
    ball_position += ball_velocity * elapsed;

    if(ball_position.x < ball_radius)
    {
        ball_position.x += (ball_radius - ball_position.x) * 2.0f;
        ball_velocity.x *= -1.0f;
        
        add_debug_hit(debug_data, Vect(0, ball_position.y), Vect(1, 0));
    }
    else if(ball_position.x > (world_size.x - ball_radius))
    {
        ball_position.x -= (ball_position.x - (world_size.x - ball_radius)) * 2.0f;
        ball_velocity.x *= -1.0f;
        
        add_debug_hit(debug_data, Vect(world_size.x, ball_position.y), Vect(-1, 0));
    }

    if(ball_position.y < ball_radius)
    {
        ball_position.y += (ball_radius - ball_position.y) * 2.0f;
        ball_velocity.y *= -1.0f;

        add_debug_hit(debug_data, Vect(ball_position.x, 0), Vect(0, 1));
    }
    else if(ball_position.y > (world_size.y - ball_radius))
    {
        ball_position.y -= (ball_position.y - (world_size.y - ball_radius)) * 2.0f;
        ball_velocity.y *= -1.0f;

        add_debug_hit(debug_data, Vect(ball_position.x, world_size.y), Vect(0, -1));
    }
    else if (ball_position.y > posY + carriage_height - 5) // if ball touching the floor is Game Over
    {
        game_over = true; 
        ball_velocity = Vect(0.0f, 0.0f); 
    }

    
    if (ball_velocity.y > 0 &&  // AABB checking
        ball_position.y + ball_radius >= posY &&  
        ball_position.y - ball_radius <= posY + carriage_height &&
        ball_position.x + ball_radius >= posX &&  
        ball_position.x - ball_radius <= posX + carriage_width)
    {
        // For changing speed every time touching
        hit_counter++;
        
        printf("Hit #%d\n", hit_counter);
        float ball_speed = sqrtf(ball_velocity.x * ball_velocity.x + ball_velocity.y * ball_velocity.y);
        printf("Ball speed: %.2f\n", ball_speed);
        printf("Carriage speed: %.2f\n\n", carriage_speed);

        if (hit_counter % 2 == 1) 
        {
            // Odd hits: 1, 3, 5...
            // Only ball speed +1
            float speed = sqrtf(ball_velocity.x * ball_velocity.x + ball_velocity.y * ball_velocity.y);
            speed += 2.0f;
            ball_velocity = (ball_velocity / (speed - 2.0f)) * speed; 
        }
        else 
        {
            // Even hits: 2, 4, 6...
            // Carriage speed +1 and ball +1
            carriage_speed += 1.0f;
            float speed = sqrtf(ball_velocity.x * ball_velocity.x + ball_velocity.y * ball_velocity.y);
            speed += 2.0f;
            ball_velocity = (ball_velocity / (speed - 2.0f)) * speed;
        }
    
        // Put the ball on top of the carriage
        ball_position.y = posY - ball_radius;

        // Calculate the point of impact relative to the carriage (0 - left edge, 1 - right)
        float hit_point = (ball_position.x - posX) / carriage_width;

        // Define impact zones (5 zones) each zone is diffrent angle
        const float zone_step = 1.0f / 7.0f; 
        float angle_degrees = 90.0f;  

        if (hit_point < zone_step) {               
            angle_degrees = 165.0f;
        }
        else if (hit_point < 2 * zone_step) {        
            angle_degrees = 150.0f;
        }
        else if (hit_point < 3 * zone_step) {        
            angle_degrees = 135.0f;
        }
        else if (hit_point < 4 * zone_step) {        
            int random_direction = rand() % 3; // Random direction if the center
            switch (random_direction) {
            case 0: angle_degrees = 97.0f; break;  
            case 1: angle_degrees = 83.0f; break;  
            case 2: angle_degrees = 90.0f; break;  
            }
        }
        else if (hit_point < 5 * zone_step) {        
            angle_degrees = 45.0f;
        }
        else if (hit_point < 6 * zone_step) {        
            angle_degrees = 30.0f;
        }
        else {                                     
            angle_degrees = 15.0f;
        }

        // Convering
        const float angle = angle_degrees * (3.14 / 180.0f);

        // Save the speed
        float speed = sqrtf(ball_velocity.x * ball_velocity.x +
            ball_velocity.y * ball_velocity.y);

        
        ball_velocity.x = speed * cosf(angle);
        ball_velocity.y = -speed * sinf(angle); 

        // Logging
        add_debug_hit(debug_data, Vect(ball_position.x, posY), Vect(0, -1));


    }
    
    if (bricks_manager.handleBrickCollisions(
        ball_position,
        ball_radius,
        ball_velocity,
        score) &&
        bricks_manager.allDestroyed())
    {
        game_won = true;
    }
    
}



void ArkanoidImpl::draw_ball(ImGuiIO& io, ImDrawList& draw_list)
{
    Vect screen_pos = ball_position * world_to_screen;
    float screen_radius = ball_radius * world_to_screen.x;
    draw_list.AddCircleFilled(screen_pos, screen_radius, ImColor(400, 255, 100));
        
}

void ArkanoidImpl::add_debug_hit(ArkanoidDebugData& debug_data, const Vect& world_pos, const Vect& normal)
{
    ArkanoidDebugData::Hit hit;
    hit.screen_pos = world_pos * world_to_screen;
    hit.normal = normal;
    debug_data.hits.push_back(std::move(hit));


}

// carriage Logic
void ArkanoidImpl::update_carriage(ImGuiIO& io, float elapsed)
{
    if (game_over)
        return; 
    
    if (io.KeysDown[GLFW_KEY_A])  
        posX -= carriage_speed * elapsed;   

    if (io.KeysDown[GLFW_KEY_D]) 
        posX += carriage_speed * elapsed;  

    // Borders
    if (posX < 0.0f) posX = 0.0f;  // Left
    if (posX > world_size.x - carriage_width)  posX = world_size.x - carriage_width;  // Righ
}


void ArkanoidImpl::draw_carriage(ImGuiIO& io, ImDrawList& draw_list)
{
    
    Vect screen_paddle_pos = Vect(posX, posY) * world_to_screen;
    Vect screen_paddle_size = Vect(carriage_width, carriage_height) * world_to_screen;

    
    draw_list.AddRectFilled(screen_paddle_pos, screen_paddle_pos + screen_paddle_size, ImColor(255, 255, 0));
}


void ArkanoidImpl::drawGameOverScreen(ImGuiIO& io)
{
    ImGui::SetNextWindowPos(ImVec2(io.DisplaySize.x * 0.5f, io.DisplaySize.y * 0.4f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(300, 150));

    ImGui::Begin("Game Over", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove);

    ImGui::Text("Your score: %d", score);
    ImGui::Spacing();

    // Button Restart
    if (ImGui::Button("Restart", ImVec2(120, 40)))
    {
        Restart();

    }

    ImGui::Spacing();

    // Button Exit
    if (ImGui::Button("Exit", ImVec2(120, 40)))
    {
        exit(0); 
    }

    ImGui::End();
}





void ArkanoidImpl::drawVictoryScreen(ImGuiIO& io)
{
    ImGui::SetNextWindowPos(ImVec2(io.DisplaySize.x * 0.5f, io.DisplaySize.y * 0.4f),ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(300, 150));

    ImGui::Begin("Victory!", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove);

    ImGui::Text("You Win! Congratulations!");
    ImGui::Text("Your score: %d", score);

    ball_velocity = Vect(0.0f, 0.0f);

    ImGui::Spacing();

    if (ImGui::Button("Restart", ImVec2(120, 40)))
    {
        Restart();
    }

    ImGui::SameLine();

    if (ImGui::Button("Exit", ImVec2(120, 40)))
    {
        exit(0);
    }

    ImGui::End();
}

void ArkanoidImpl::Restart()
{
    // reset the game rule
    game_over = false;
    game_won = false;

    // carriage position
    posX = world_size.x * 0.5f - carriage_width * 0.5f;
    posY = world_size.y - carriage_height - 10.0f;

    // ball position and vector
    ball_position.x = posX + carriage_width * 0.5f;
    ball_position.y = posY - ball_radius - 10.0f;
    ball_velocity = Vect(0.0f, -ball_initial_speed);
    carriage_speed = 200.0f;

    // Bricks
    if (!bricks_initialized)
    {
        
        bricks_manager.generateBricks(world_size, bricks_columns, bricks_rows, bricks_columns_padding, bricks_rows_padding);
        
    }

   
    bricks_initialized = false;

    score = 0;

    printf("Game restarted!\n");
}
