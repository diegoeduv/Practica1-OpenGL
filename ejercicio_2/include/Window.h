#ifndef WINDOW_H
#define WINDOW_H

/**
 * @class Window
 * @brief Encapsula la creación y gestión de una ventana GLFW con contexto OpenGL.
 *
 * Esta clase inicializa GLFW y GLEW, crea una ventana y gestiona el ciclo de vida de la misma.
 */
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <stdexcept>

class Window {

public:
    /**
     * @brief Puntero al objeto de ventana GLFW.
     */
    GLFWwindow* handle = nullptr;
    /**
     * @brief Ancho de la ventana.
     */
    unsigned width;
    /**
     * @brief Alto de la ventana.
     */
    unsigned height;

    /**
     * @brief Constructor. Inicializa GLFW, GLEW y crea la ventana.
     * @param w Ancho de la ventana.
     * @param h Alto de la ventana.
     * @param title Título de la ventana.
     * @throws std::runtime_error si falla la inicialización o creación de la ventana.
     */
    Window(unsigned w, unsigned h, const char* title): width(w), height(h) {
        if (!glfwInit()) throw std::runtime_error("glfwInit falló");
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR,3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR,3);
        glfwWindowHint(GLFW_OPENGL_PROFILE,GLFW_OPENGL_CORE_PROFILE);
        handle = glfwCreateWindow((int)w, (int)h, title, nullptr, nullptr);
        if (!handle) {
            glfwTerminate();
            throw std::runtime_error("No se pudo crear la ventana GLFW");
        }
        glfwMakeContextCurrent(handle);
        glfwSetFramebufferSizeCallback(handle, [](GLFWwindow*, int W, int H){
            glViewport(0,0,W,H);
        });

        if (glewInit() != GLEW_OK) {
            glfwDestroyWindow(handle);
            glfwTerminate();
            throw std::runtime_error("glewInit falló");
        }
    }

    /**
     * @brief Destructor. Libera los recursos terminando GLFW.
     */
    ~Window() {

        glfwTerminate();
    }

    /**
     * @brief Indica si la ventana debe cerrarse.
     * @return true si la ventana debe cerrarse.
     */
    bool shouldClose() const { return glfwWindowShouldClose(handle); }

    /**
     * @brief Procesa los eventos de la ventana.
     */
    void poll() const { glfwPollEvents(); }

    /**
     * @brief Intercambia los buffers de la ventana.
     */
    void swap() const { glfwSwapBuffers(handle); }
};

#endif
