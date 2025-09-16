#include "Window.h"
#include "Shader.h"
#include "Model.h"
#include "Render.h"
#include "Geometry.h"

/**
 * @class App
 * @brief Clase principal para la visualización de figuras con OpenGL.
 *
 * Gestiona la ventana, el shader y las figuras geométricas (triángulo, cuadrado, círculo, hexágono).
 * Permite inicializar la geometría y ejecutar el ciclo principal de renderizado.
 * No utiliza dependencias directas ya que maneja el flujo de la aplicación.
 */
class App {
    static const unsigned SCR_WIDTH = 800;
    static const unsigned SCR_HEIGHT = 600;

    Window window;
    Shader shader;
    Model tri, quad, circle, hex;

public:
    /**
     * @brief Constructor de la clase App. Inicializa ventana, shader y figuras.
     */
    App(): window(SCR_WIDTH, SCR_HEIGHT, "Figuras OpenGL"),
           shader("../shaders/basic.vert","../shaders/basic.frag")
    {
        tri.upload(Geometry::makeTriangle(), GL_TRIANGLES);
        quad.upload(Geometry::makeSquare(), GL_TRIANGLE_STRIP);
        circle.upload(Geometry::makeCircle(), GL_TRIANGLE_FAN);
        hex.upload(Geometry::makeHex(), GL_TRIANGLE_FAN);
    }

    /**
     * @brief Destructor. Libera los recursos de las figuras.
     */
    ~App() {
        tri.destroy(); quad.destroy(); circle.destroy(); hex.destroy();
    }

    /**
     * @brief Ejecuta el ciclo principal de la aplicación (render loop).
     */
    void run() {
        while (!window.shouldClose()) {
            if (glfwGetKey(window.handle, GLFW_KEY_ESCAPE) == GLFW_PRESS)
                glfwSetWindowShouldClose(window.handle, 1);

            Renderer::clear(0.12f,0.13f,0.15f,1.0f);
            shader.use();

            shader.setVec3("uColor", 1.0f, 0.2f, 0.2f);
            tri.draw();

            shader.setVec3("uColor", 0.2f, 0.9f, 0.2f);
            quad.draw();

            shader.setVec3("uColor", 0.2f, 0.6f, 1.0f);
            circle.draw();

            shader.setVec3("uColor", 1.0f, 0.9f, 0.2f);
            hex.draw();

            window.swap();
            window.poll();
        }
    }
};
