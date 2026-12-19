import glfw
import numpy as np
from OpenGL.GL import *

# Configuración inicial
WIDTH, HEIGHT = 800, 600
flowers = []
hidden_message = "Eres la persona más especial que he conocido. 🌼"

class Flower:
    def __init__(self):
        self.position = np.random.uniform(-0.9, 0.9, 2)
        self.growth = 0.0
        self.revealed = False

def mouse_button_callback(window, button, action, mods):
    if button == glfw.MOUSE_BUTTON_LEFT and action == glfw.PRESS:
        x, y = glfw.get_cursor_pos(window)
        # Convertir coordenadas a OpenGL (-1 a 1)
        x = (x / WIDTH) * 2 - 1
        y = 1 - (y / HEIGHT) * 2
        
        for flower in flowers:
            distance = np.linalg.norm(flower.position - np.array([x, y]))
            if distance < 0.1 and flower.growth >= 0.95:
                flower.revealed = True
                print(hidden_message)

def draw_flower(flower):
    # Tallo
    glColor3f(0.0, 0.6, 0.0)
    glLineWidth(3)
    glBegin(GL_LINES)
    glVertex2f(flower.position[0], flower.position[1])
    glVertex2f(flower.position[0], flower.position[1] - 0.3 * flower.growth)
    glEnd()

    # Pétalos
    glColor3f(1.0, 0.9, 0.0)
    glBegin(GL_TRIANGLE_FAN)
    glVertex2f(flower.position[0], flower.position[1])  # Centro
    for angle in np.linspace(0, 2*np.pi, 20):
        dx = np.cos(angle) * 0.05 * flower.growth
        dy = np.sin(angle) * 0.05 * flower.growth
        glVertex2f(flower.position[0] + dx, flower.position[1] + dy)
    glEnd()

    # Mensaje revelado
    if flower.revealed:
        glColor3f(1.0, 1.0, 1.0)
        glWindowPos2f(int((flower.position[0] + 1) * WIDTH/2 - 50), 
                     int((1 - flower.position[1]) * HEIGHT/2))
        for c in hidden_message:
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, ord(c))

def main():
    # Inicializar GLFW
    if not glfw.init():
        return

    # Crear ventana
    window = glfw.create_window(WIDTH, HEIGHT, "Flores para ti 🌼", None, None)
    if not window:
        glfw.terminate()
        return

    glfw.make_context_current(window)
    glfw.set_mouse_button_callback(window, mouse_button_callback)

    # Configurar OpenGL
    glOrtho(-1, 1, -1, 1, -1, 1)  # Sistema de coordenadas normalizado

    # Crear flores
    global flowers
    flowers = [Flower() for _ in range(15)]

    # Bucle principal
    while not glfw.window_should_close(window):
        glClearColor(0.9, 0.6, 0.4, 1.0)  # Color de fondo atardecer
        glClear(GL_COLOR_BUFFER_BIT)

        # Actualizar crecimiento
        for flower in flowers:
            if flower.growth < 1.0:
                flower.growth += 0.005

        # Dibujar flores
        for flower in flowers:
            draw_flower(flower)

        glfw.swap_buffers(window)
        glfw.poll_events()

    glfw.terminate()

if __name__ == "__main__":
    main()