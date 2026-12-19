import glfw
import numpy as np
from OpenGL.GL import *
from OpenGL.GLUT import *
import math
import time
import pygame  # Agregamos pygame para la música

# Configuración inicial
WIDTH, HEIGHT = 800, 600
flowers = []
hearts = []
hidden_message = "Eres especial"

# Matriz 8x8 para la forma del corazón
heart_shape = [
    [0, 1, 1, 0, 0, 1, 1, 0],
    [1, 1, 1, 1, 1, 1, 1, 1],
    [1, 1, 1, 1, 1, 1, 1, 1],
    [0, 1, 1, 1, 1, 1, 1, 0],
    [0, 0, 1, 1, 1, 1, 0, 0],
    [0, 0, 0, 1, 1, 0, 0, 0],
    [0, 0, 0, 0, 0, 0, 0, 0],
    [0, 0, 0, 0, 0, 0, 0, 0]
]

class Flower:
    def __init__(self):
        self.position = np.random.uniform(-0.8, 0.8, 2)
        self.growth = 0.0
        self.is_growing = False

class Heart:
    def __init__(self):
        self.x = np.random.uniform(-1.0, 1.0)
        self.y = -1.0
        self.speed = np.random.uniform(0.5, 1.5)
        self.size = np.random.uniform(0.05, 0.1)

def init_glut():
    glutInit()

def draw_text(x, y, text, color=(0, 0, 0)):
    glColor3f(*color)
    glWindowPos2f(x, y)
    for c in text:
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, ord(c))

def mouse_button_callback(window, button, action, mods):
    if button == glfw.MOUSE_BUTTON_LEFT and action == glfw.PRESS:
        x, y = glfw.get_cursor_pos(window)
        x_gl = (x / WIDTH) * 2 - 1
        y_gl = 1 - (y / HEIGHT) * 2
        for flower in flowers:
            if not flower.is_growing:
                distance = np.linalg.norm(flower.position - np.array([x_gl, y_gl]))
                if distance < 0.05:
                    flower.is_growing = True

def draw_hearts(hearts):
    for heart in hearts:
        size = heart.size
        block_size = size / 8
        x_offset = heart.x - size / 2
        y_offset = heart.y + size / 2

        # Dibujar bloques rojos
        glColor3f(1.0, 0.0, 0.0)
        for i in range(8):
            for j in range(8):
                if heart_shape[i][j] == 1:
                    x = x_offset + j * block_size
                    y = y_offset - i * block_size
                    glBegin(GL_QUADS)
                    glVertex2f(x, y)
                    glVertex2f(x + block_size, y)
                    glVertex2f(x + block_size, y - block_size)
                    glVertex2f(x, y - block_size)
                    glEnd()

        # Dibujar contorno negro alrededor del corazón
        glColor3f(0.0, 0.0, 0.0)
        glLineWidth(1)
        glBegin(GL_LINE_LOOP)
        glVertex2f(x_offset, y_offset)  # Esquina superior izquierda
        glVertex2f(x_offset + 2 * block_size, y_offset)  # Lóbulo izquierdo
        glVertex2f(x_offset + 4 * block_size, y_offset - 2 * block_size)  # Punto inferior
        glVertex2f(x_offset + 6 * block_size, y_offset)  # Lóbulo derecho
        glVertex2f(x_offset + 8 * block_size, y_offset)  # Esquina superior derecha
        glVertex2f(x_offset + 6 * block_size, y_offset - 2 * block_size)  # Lóbulo derecho
        glVertex2f(x_offset + 4 * block_size, y_offset - 4 * block_size)  # Punto inferior
        glVertex2f(x_offset + 2 * block_size, y_offset - 2 * block_size)  # Lóbulo izquierdo
        glEnd()

def draw_petals(flower):
    glColor3f(1.0, 0.9, 0.0)
    angle_step = 2 * math.pi / 8
    base_radius = 0.05 * flower.growth
    petal_width = 0.15
    for i in range(8):
        angle = i * angle_step
        left_angle = angle - petal_width
        right_angle = angle + petal_width
        center = (flower.position[0], flower.position[1])
        left_base = (center[0] + math.cos(left_angle) * base_radius, 
                     center[1] + math.sin(left_angle) * base_radius)
        right_base = (center[0] + math.cos(right_angle) * base_radius, 
                      center[1] + math.sin(right_angle) * base_radius)
        glBegin(GL_TRIANGLES)
        glVertex2f(center[0], center[1])
        glVertex2f(left_base[0], left_base[1])
        glVertex2f(right_base[0], right_base[1])
        glEnd()

def draw_flower(flower):
    if flower.is_growing:
        glColor3f(0.0, 0.6, 0.2)
        glLineWidth(4)
        glBegin(GL_LINES)
        glVertex2f(flower.position[0], flower.position[1])
        glVertex2f(flower.position[0], flower.position[1] - 0.5 * flower.growth)
        glEnd()
        draw_petals(flower)
    glColor3f(0.4, 0.2, 0.0)
    glPointSize(10)
    glBegin(GL_POINTS)
    glVertex2f(flower.position[0], flower.position[1])
    glEnd()

def main():
    if not glfw.init():
        return
    window = glfw.create_window(WIDTH, HEIGHT, "Flores Amarillas 💛", None, None)
    if not window:
        glfw.terminate()
        return
    glfw.make_context_current(window)
    glfw.set_mouse_button_callback(window, mouse_button_callback)
    init_glut()
    glClearColor(0.7, 0.4, 1.0, 1.0)
    glOrtho(-1, 1, -1, 1, -1, 1)
    
    global flowers, hearts
    flowers = [Flower() for _ in range(7)]
    hearts = [Heart() for _ in range(20)]
    last_time = time.time()
    
    while not glfw.window_should_close(window):
        glClear(GL_COLOR_BUFFER_BIT)
        current_time = time.time()
        delta_time = current_time - last_time
        last_time = current_time
        
        for heart in hearts:
            heart.y += heart.speed * delta_time
            if heart.y > 1.0:
                heart.y = -1.0
                heart.x = np.random.uniform(-1.0, 1.0)
                heart.speed = np.random.uniform(0.5, 1.5)
        
        draw_hearts(hearts)
        
        for flower in flowers:
            if flower.is_growing and flower.growth < 1.0:
                flower.growth += delta_time * 0.6
        
        for flower in flowers:
            draw_flower(flower)
        
        text = "click it"
        text_width = len(text) * 10
        x = (WIDTH - text_width) / 2
        y = 20
        draw_text(x, y, text, color=(0, 0, 0))
        
        for flower in flowers:
            if flower.is_growing and flower.growth >= 1.0:
                x = int((flower.position[0] + 1) * WIDTH / 2 - 40)
                y = int((1 - flower.position[1]) * HEIGHT / 2 + 20)
                draw_text(x, y, hidden_message, color=(0, 0, 0))
        
        glfw.swap_buffers(window)
        glfw.poll_events()
    glfw.terminate()

if __name__ == "__main__":
    main()