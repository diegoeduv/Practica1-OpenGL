#ifndef GEOMETRY_H
#define GEOMETRY_H

#include <vector>
#include <cmath>

/**
 * @namespace Geometry
 * @brief Funciones para generar vértices de figuras geométricas en OpenGL.
 *
 * Incluye utilidades para crear triángulos, cuadrados, círculos y hexágonos.
 */
namespace Geometry {

    /**
     * @brief Genera los vértices de un triángulo.
     * @return Vector de posiciones (x, y, z) de los vértices.
     */
    inline std::vector<float> makeTriangle() {
        return {
            -0.8f,  0.2f, 0.0f,
            -0.5f,  0.7f, 0.0f,
            -0.2f,  0.2f, 0.0f
        };
    }

    /**
     * @brief Genera los vértices de un cuadrado usando TRIANGLE_STRIP.
     * @return Vector de posiciones (x, y, z) de los vértices.
     */
    inline std::vector<float> makeSquare() {
        return {
             0.2f,  0.2f, 0.0f,
             0.7f,  0.2f, 0.0f,
             0.2f,  0.7f, 0.0f,
             0.7f,  0.7f, 0.0f
        };
    }

    /**
     * @brief Genera los vértices de un círculo usando TRIANGLE_FAN.
     * @param segments Número de segmentos para aproximar el círculo.
     * @param cx Centro x.
     * @param cy Centro y.
     * @param r Radio.
     * @return Vector de posiciones (x, y, z) de los vértices.
     */
    inline std::vector<float> makeCircle(int segments=64, float cx=-0.5f, float cy=-0.5f, float r=0.28f) {
        std::vector<float> v;
        v.reserve((segments+2)*3);
        v.insert(v.end(), {cx, cy, 0.0f});
        for (int i=0;i<=segments;++i){
            float ang = (float)i/segments * 2.0f * M_PI;
            v.push_back(cx + std::cos(ang)*r);
            v.push_back(cy + std::sin(ang)*r);
            v.push_back(0.0f);
        }
        return v;
    }

    /**
     * @brief Genera los vértices de un hexágono usando TRIANGLE_FAN.
     * @param sides Número de lados (por defecto 6).
     * @param cx Centro x.
     * @param cy Centro y.
     * @param r Radio.
     * @return Vector de posiciones (x, y, z) de los vértices.
     */
    inline std::vector<float> makeHex(int sides=6, float cx=0.5f, float cy=-0.5f, float r=0.25f) {
        std::vector<float> v;
        v.reserve((sides+2)*3);
        v.insert(v.end(), {cx, cy, 0.0f});
        for (int i=0;i<=sides;++i){
            float ang = (float)i/sides * 2.0f * M_PI + M_PI/6.0f;
            v.push_back(cx + std::cos(ang)*r);
            v.push_back(cy + std::sin(ang)*r);
            v.push_back(0.0f);
        }
        return v;
    }

}

#endif
