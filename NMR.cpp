#include <GLFW/glfw3.h>
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <vector>
#include <iostream>

// Estructura para una flor
struct Flower {
    glm::vec2 position; 
    float growthProgress; // 0.0 (semilla) a 1.0 (flor completa)
    bool messageRevealed;
};

std::vector<Flower> flowers;
const char* hiddenMessage = "Eres la persona más especial que he conocido. 🌼";

void mouseClickCallback(GLFWwindow* window, int button, int action, int mods) {
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
        // Obtener posición del mouse y verificar si se hizo clic en una flor
        double x, y;
        glfwGetCursorPos(window, &x, &y);
        // Lógica para detectar colisión (simplificada)
        for (auto& flower : flowers) {
            if (/* condición de colisión */) {
                flower.messageRevealed = true;
                std::cout << hiddenMessage << std::endl; // O mostrar en pantalla
            }
        }
    }
}

void renderFlower(const Flower& flower) {
    // Dibujar tallo (línea verde)
    glColor3f(0.0f, 0.6f, 0.0f);
    glLineWidth(3.0f);
    glBegin(GL_LINES);
    glVertex2f(flower.position.x, flower.position.y);
    glVertex2f(flower.position.x, flower.position.y - 0.3f * flower.growthProgress);
    glEnd();

    // Dibujar pétalos (círculo amarillo)
    glColor3f(1.0f, 0.9f, 0.0f);
    const int numSegments = 20;
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(flower.position.x, flower.position.y); // Centro
    for (int i = 0; i <= numSegments; i++) {
        float angle = i * 2.0f * glm::pi<float>() / numSegments;
        float dx = cos(angle) * 0.05f * flower.growthProgress;
        float dy = sin(angle) * 0.05f * flower.growthProgress;
        glVertex2f(flower.position.x + dx, flower.position.y + dy);
    }
    glEnd();
}

int main() {
    // Inicializar ventana OpenGL (similar al código anterior)
    // ...

    // Crear 10 flores en posiciones aleatorias
    for (int i = 0; i < 10; i++) {
        flowers.push_back({
            glm::vec2((rand() % 1000)/500.0f - 1.0f, // X: [-1, 1]
                     (rand() % 500)/500.0f - 0.5f),  // Y: [-0.5, 0.5]
            0.0f, // Crecimiento inicial
            false // Mensaje oculto
        });
    }

    glfwSetMouseButtonCallback(window, mouseClickCallback);

    // Bucle principal
    while (!glfwWindowShouldClose(window)) {
        // Actualizar lógica (hacer crecer las flores hasta 1.0)
        for (auto& flower : flowers) {
            if (flower.growthProgress < 1.0f) flower.growthProgress += 0.001f;
        }

        // Renderizar
        glClearColor(0.9f, 0.6f, 0.4f, 1.0f); // Color de atardecer
        glClear(GL_COLOR_BUFFER_BIT);

        for (const auto& flower : flowers) {
            renderFlower(flower);
        }

        // Dibujar mensaje si una flor está revelada
        // (Usar OpenGL para texto o overlays con GLFW/FreeType)

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    return 0;
}