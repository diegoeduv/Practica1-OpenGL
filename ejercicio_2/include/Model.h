#ifndef MODEL_H
#define MODEL_H
#include <GL/glew.h>
#include <vector>

/**
 * @struct Mesh
 * @brief Representa una malla simple para renderizado en OpenGL.
 *
 * Permite cargar vértices, dibujar la malla y liberar recursos. Es un struct en vez de una clase ya que facilita la llamada a las funciones al trabajar con 4 figuras diferentes.
 */
struct Model {
    /**
     * @brief Identificador del Vertex Array Object (VAO).
     */
    GLuint VAO=0;
    /**
     * @brief Identificador del Vertex Buffer Object (VBO).
     */
    GLuint VBO=0;
    /**
     * @brief Número de vértices a dibujar.
     */
    GLsizei count=0;
    /**
     * @brief Modo de dibujo (GL_TRIANGLES, GL_TRIANGLE_STRIP, etc).
     */
    GLenum mode=GL_TRIANGLES;

    /**
     * @brief Carga los vértices en la GPU y configura el VAO/VBO.
     * @param vertices Vector de posiciones (x, y, z) de los vértices.
     * @param drawMode Modo de dibujo de OpenGL.
     */
    void upload(const std::vector<float>& vertices, GLenum drawMode) {
        mode = drawMode;
        count = static_cast<GLsizei>(vertices.size()/3);
        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);
        glBindVertexArray(VAO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)(vertices.size()*sizeof(float)), vertices.data(), GL_STATIC_DRAW);
        glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,3*sizeof(float),(void*)0);
        glEnableVertexAttribArray(0);
        glBindVertexArray(0);
    }

    /**
     * @brief Dibuja la malla usando el modo configurado.
     */
    void draw() const {
        glBindVertexArray(VAO);
        glDrawArrays(mode, 0, count);
        glBindVertexArray(0);
    }

    /**
     * @brief Libera los recursos de la malla (VAO y VBO).
     */
    void destroy() {
        if (VBO) glDeleteBuffers(1,&VBO);
        if (VAO) glDeleteVertexArrays(1,&VAO);
        VBO = VAO = 0;
    }

};

#endif
