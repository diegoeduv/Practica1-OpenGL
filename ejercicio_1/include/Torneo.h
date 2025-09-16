#ifndef TORNEO_H
#define TORNEO_H
#include "Batalla.h"
#include <random>
#include <cstdlib>

/**
 * @class Torneo
 * @brief Gestiona un torneo entre monstruos, ejecutando rondas de batallas hasta encontrar un campeón.
 */
class Torneo {
private:
    std::vector<Monstruo*> participantes;

public:
    /**
     * @brief Carga los participantes del torneo desde un archivo.
     * @param archivo Ruta al archivo de entrada con los monstruos.
     */
    void cargarParticipantes(const std::string& archivo) {
        std::ifstream entrada(archivo);
        char tipo;
        std::string nombre;
        int f, a, i;
        while (entrada >> tipo >> nombre >> f >> a >> i) {
            participantes.push_back(crearMonstruo(tipo, nombre, f, a, i));
        }
    }

    /**
     * @brief Ejecuta el torneo, realizando rondas de batallas y escribiendo el resultado en un archivo.
     * @param salidaFile Ruta al archivo de salida.
     */
    void ejecutar(const std::string& salidaFile) {
        std::ofstream salida(salidaFile);
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> tipoDist(0, 2);
        std::vector<char> tipos = {'f','i','e'};

        int ronda = 1;
        while (participantes.size() > 1) {
            salida << "--- Ronda " << ronda << " ---\n";
            std::vector<Monstruo*> ganadores;

            for (size_t i = 0; i < participantes.size(); i += 2) {
                char tipoBatalla = tipos[tipoDist(gen)];
                Batalla b(participantes[i], participantes[i+1], tipoBatalla);
                Monstruo* ganador = b.ejecutar(salida);

                // Copiar ganador a nueva lista
                ganadores.push_back(crearMonstruo(
                    ganador->obtenerTipo(),
                    ganador->getNombre(),
                    ganador->getFuerza(),
                    ganador->getAgilidad(),
                    ganador->getInteligencia()
                ));
            }

            // Liberar memoria de los participantes anteriores
            for (Monstruo* m : participantes) {
                delete m;
            }
            participantes = std::move(ganadores);
            ronda++;
        }

        salida << "Campeón del torneo: " << participantes[0]->getNombre()
               << " (" << participantes[0]->obtenerNombreTipo() << ")\n";
        // Liberar memoria del campeón
        delete participantes[0];
    }
};

#endif
