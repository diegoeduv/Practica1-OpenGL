#ifndef SHADER_H
#define SHADER_H

/**
 * @class Shader
 * @brief Encapsula la gestión de shaders OpenGL (vertex y fragment).
 *
 * Permite cargar, compilar, enlazar y usar programas de shaders, así como establecer uniformes.
 */
#include <GL/glew.h>
#include <string>
#include <fstream>
#include <stdexcept>

class Shader {
    /**
     * @brief Identificador del programa de shader OpenGL.
     */
    GLuint program_ = 0;

    /**
     * @brief Lee el contenido de un archivo y lo retorna como string.
     * @param path Ruta del archivo.
     * @return Contenido del archivo.
     * @throws std::runtime_error si no se puede abrir el archivo.
     */
    static std::string readFile(const std::string& path) {
        std::ifstream file(path, std::ios::binary);
        if (!file) throw std::runtime_error("No se pudo abrir: " + path);

        // Mover puntero al final para conocer el tamaño
        file.seekg(0, std::ios::end);
        std::size_t size = file.tellg();
        std::string buffer(size, '\0');

        // Regresar al inicio y leer todo
        file.seekg(0);
        file.read(&buffer[0], size);

        return buffer;
    }

    /**
     * @brief Compila un shader de tipo dado a partir de su código fuente.
     * @param type Tipo de shader (GL_VERTEX_SHADER o GL_FRAGMENT_SHADER).
     * @param src Código fuente GLSL.
     * @return Identificador del shader compilado.
     * @throws std::runtime_error si la compilación falla.
     */
    static GLuint compile(GLenum type, const std::string& src) {
        GLuint id = glCreateShader(type);
        const char* c = src.c_str();
        glShaderSource(id, 1, &c, NULL);
        glCompileShader(id);
        GLint ok; glGetShaderiv(id, GL_COMPILE_STATUS, &ok);
        if (!ok) {
            char log[2048]; glGetShaderInfoLog(id, 2048, NULL, log);
            std::string kind = (type == GL_VERTEX_SHADER ? "VERTEX" : "FRAGMENT");
            throw std::runtime_error("Compilación " + kind + " falló:\n" + std::string(log));
        }
        return id;
    }

public:
    /**
     * @brief Constructor por defecto. No carga ningún shader.
     */
    Shader() = default;

    /**
     * @brief Constructor. Carga, compila y enlaza los shaders desde archivos.
     * @param vertPath Ruta al archivo de shader de vértices.
     * @param fragPath Ruta al archivo de shader de fragmentos.
     * @throws std::runtime_error si falla la compilación o el enlace.
     */
    Shader(const std::string& vertPath, const std::string& fragPath) {
        std::string vsrc = readFile(vertPath);
        std::string fsrc = readFile(fragPath);
        GLuint vs = compile(GL_VERTEX_SHADER, vsrc);
        GLuint fs = compile(GL_FRAGMENT_SHADER, fsrc);
        program_ = glCreateProgram();
        glAttachShader(program_, vs);
        glAttachShader(program_, fs);
        glLinkProgram(program_);
        GLint ok; glGetProgramiv(program_, GL_LINK_STATUS, &ok);
        glDeleteShader(vs);
        glDeleteShader(fs);
        if (!ok) {
            char log[2048]; glGetProgramInfoLog(program_, 2048, nullptr, log);
            throw std::runtime_error(std::string("Linkeo falló:\n") + log);
        }
    }

    /**
     * @brief Destructor. Libera el programa de shader.
     */
    ~Shader() { if (program_) glDeleteProgram(program_); }

    /**
     * @brief Activa el programa de shader para su uso.
     */
    void use() const { glUseProgram(program_); }

    /**
     * @brief Obtiene el identificador del programa de shader.
     * @return GLuint del programa.
     */
    GLuint id() const { return program_; }

    /**
     * @brief Establece un uniforme vec3 en el shader.
     * @param name Nombre del uniforme (en este caso estaremos reemplazando "uColor").
     * @param x Componente x.
     * @param y Componente y.
     * @param z Componente z.
     *
     * Utilizamos las funciones de glGetUniformLocation para poder establecer nuevos valores en el shader de fragmento para poder solo utilizar un solo archivo .frag en lugar de definir uno para cada color que queramos definir.
     * Investigue sobre las funciones glGetUniformLocation y glUniform3f.
     * glGetUniformLocation obtiene la ubicación de un uniforme en el programa de shaders dado su nombre.
     * glUniform3f establece el valor de un uniforme vec3 en el shader activo.
     */
    void setVec3(const char* name, float x, float y, float z) const {
        GLint loc = glGetUniformLocation(program_, name);
        glUniform3f(loc, x, y, z);
    }
};

#endif
