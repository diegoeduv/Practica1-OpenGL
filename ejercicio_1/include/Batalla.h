#ifndef BATALLA_H
#define BATALLA_H
#include "Monstruo.h"
#include <cstdlib>
#include <fstream>
#include <vector>
#include <random>

/**
 * @class Batalla
 * @brief Representa una batalla entre dos monstruos.
 *
 * Permite ejecutar una batalla de tipo física, ingenio o espiritual entre dos monstruos y determinar el ganador.
 */
class Batalla {
private:
    Monstruo* m1; // Primer monstruo participante
    Monstruo* m2; // Segundo monstruo participante
    char tipoBatalla; // Tipo de batalla: 'f' (física), 'i' (ingenio), 'e' (espiritual)

    /**
     * @brief Calcula los puntos de un monstruo según el tipo de batalla.
     * @param m Referencia al monstruo.
     * @param tipo Tipo de batalla ('f', 'i', 'e').
     * @return Puntos calculados para el monstruo.
     */
    static int calcularPuntos(const Monstruo& m, char tipo) {
        switch (tipo) {
            case 'f': return m.getFuerza() + m.getAgilidad();
            case 'i': return m.getAgilidad() + m.getInteligencia();
            case 'e': return m.getFuerza() + m.getInteligencia();
        }
        return 0;
    }

public:
    /**
     * @brief Constructor. Recibe dos monstruos y el tipo de batalla.
     * @param a Primer monstruo.
     * @param b Segundo monstruo.
     * @param tipo Tipo de batalla ('f', 'i', 'e').
     */
    Batalla(Monstruo* a, Monstruo* b, char tipo)
        : m1(a), m2(b), tipoBatalla(tipo) {}

    /**
     * @brief Ejecuta la batalla y retorna el monstruo ganador.
     * @param salida Stream de salida para registrar el resultado.
     * @return Puntero al monstruo ganador.
     */
    Monstruo* ejecutar(std::ofstream& salida) {
        if (!m1 || !m2) {
            salida << "Error: monstruo nulo en batalla.\n";
            return nullptr;
        }
        std::string nombreBatalla =(tipoBatalla == 'f' ? "Física" :tipoBatalla == 'i' ? "Ingenio" : "Espiritual");

        salida << "--- Batalla " << nombreBatalla << " ---\n";
        salida << m1->getNombre() << " (" << m1->obtenerNombreTipo() << ") vs " << m2->getNombre() << " (" << m2->obtenerNombreTipo() << ")\n";

        int puntos1 = calcularPuntos(*m1, tipoBatalla);
        int puntos2 = calcularPuntos(*m2, tipoBatalla);

        int victorias1 = 0, victorias2 = 0;

        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dist(1, puntos1 + puntos2);

        for (int i = 1; i <= 3; i++) {
            int suerte = dist(gen);
            if (suerte <= puntos1) {
                salida << "Encuentro " << i << ": " << m1->getNombre() << " gana\n";
                victorias1++;
            } else {
                salida << "Encuentro " << i << ": " << m2->getNombre() << " gana\n";
                victorias2++;
            }
        }

        Monstruo* ganador = (victorias1 > victorias2) ? m1 : m2;
        salida << "Ganador de la batalla: " << ganador->getNombre() << "\n\n";
        return ganador;
    }
};

/**
 * @brief Crea un monstruo según el tipo de caracter.
 * @param tipo Carácter que representa el tipo de monstruo.
 * @param nombre Nombre del monstruo.
 * @param f Fuerza.
 * @param a Agilidad.
 * @param i Inteligencia.
 * @return Puntero al monstruo creado, o nullptr si el tipo no es válido.
 */
Monstruo* crearMonstruo(char tipo, const std::string& nombre, int f, int a, int i) {
    switch (tipo) {
        case 'O': return new Orco(nombre, f, a, i);
        case 'D': return new Dragon(nombre, f, a, i);
        case 'T': return new Troll(nombre, f, a, i);
        case 'V': return new Vampiro(nombre, f, a, i);
        case 'E': return new Esqueleto(nombre, f, a, i);
        case 'H': return new Hechicero(nombre, f, a, i);
    }
    return nullptr;
}

#endif