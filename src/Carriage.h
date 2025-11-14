// ArkanoidImpl.h (или Carriage.h)
#pragma once
#include "imgui.h"
#include "arkanoid.h" // Подключаем ArkanoidSettings

class ArkanoidImpl {
public:
    // Позиция каретки
    float posX = 0.0f;  // Начальная позиция X
    float posY = 500.0f; // Начальная позиция Y

    // Размеры каретки
    float carriage_width = 100.0f;  // Ширина каретки
    float carriage_height = 20.0f;  // Высота каретки

    // Конструктор с передачей настроек
    ArkanoidImpl(const ArkanoidSettings& settings)
    {
        carriage_width = settings.carriage_width;  // Используем значение из настроек
        carriage_height = settings.carriage_width_min; // Если нужно другое значение
    }

    // Функции для обновления и отрисовки
    void demo_update_carriage(ImGuiIO& io, ArkanoidDebugData& debug_data, float elapsed);
    void demo_draw_carriage(ImGuiIO& io, ImDrawList& draw_list);
};