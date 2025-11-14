#include "Carriage.h" // Подключаем заголовочный файл с объявлением класса
#include "imgui.h"    // Для отрисовки (предполагается, что используешь ImGui)
#include "arkanoid_impl.h"
#include "arkanoid_impl.h"
#include "arkanoid.h"
#include <GLFW/glfw3.h>

void ArkanoidImpl::demo_update_carriage(ImGuiIO& io, ArkanoidDebugData& debug_data, float elapsed)
{
    // Определим скорость каретки
    float speed = 10.0f;

    // Обрабатываем ввод с клавиатуры для движения влево/вправ
    if (io.KeysDown[GLFW_KEY_A])  // Нажата клавиша "A" — двигаем влево
        posX -= speed * elapsed;

    if (io.KeysDown[GLFW_KEY_D])  // Нажата клавиша "D" — двигаем вправо
        posX += speed * elapsed;

    // Ограничиваем движение каретки в пределах экрана
    posX = std::max(0.0f, std::min(posX, io.DisplaySize.x - carriage_width));  // Пример ограничения, используя ширину экрана и каретки
}

void ArkanoidImpl::demo_draw_carriage(ImGuiIO& io, ImDrawList& draw_list)
{
    // Позиция каретки на экране
    Vect screen_pos = Vect(posX, posY) * demo_world_to_screen;

    // Размеры каретки
    float screen_width = carriage_width * demo_world_to_screen.x;
    float screen_height = carriage_height * demo_world_to_screen.y;

    // Отрисовываем каретку
    draw_list.AddRectFilled(screen_pos, screen_pos + Vect(screen_width, screen_height), ImColor(255, 255, 255));
}