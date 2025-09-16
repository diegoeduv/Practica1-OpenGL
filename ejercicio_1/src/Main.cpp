/**
 * @file Main.cpp
 * @brief Programa principal para ejecutar batallas y torneos entre monstruos.
 *
 * Permite al usuario elegir entre ejecutar batallas individuales desde archivo o un torneo completo.
 */
#include <iostream>
#include "../include/Batalla.h"
#include "../include/Torneo.h"

/**
 * @brief Función principal del programa.
 *
 * Muestra un menú al usuario para ejecutar batallas individuales o un torneo,
 * lee los datos desde archivos y guarda los resultados en archivos de salida.
 * @return 0 si la ejecución fue exitosa.
 */
int main() {
    int opcion;
    std::cout << "1. Ejecutar batallas desde archivo\n";
    std::cout << "2. Ejecutar torneo\n";
    std::cout << "Seleccione opcion: ";
    std::cin >> opcion;

    if (opcion == 1) {
        std::ifstream entrada("../input/batallas.txt");
        std::ofstream salida("../output/resultados.txt");

        char tipo1, tipo2, tipoBatalla;
        std::string nombre1, nombre2;
        int f1,a1,i1,f2,a2,i2;

        while (entrada >> tipo1 >> nombre1 >> f1 >> a1 >> i1
                       >> tipo2 >> nombre2 >> f2 >> a2 >> i2 >> tipoBatalla) {
            Monstruo* m1 = crearMonstruo(tipo1, nombre1, f1, a1, i1);
            Monstruo* m2 = crearMonstruo(tipo2, nombre2, f2, a2, i2);
            Batalla b(m1, m2, tipoBatalla);
            b.ejecutar(salida);
        }
        std::cout << "Resultados guardados en output/resultados.txt\n";
    }
    else if (opcion == 2) {
        Torneo t;
        t.cargarParticipantes("../input/torneo.txt");
        t.ejecutar("../output/resultados_torneo.txt");
        std::cout << "Resultados guardados en output/resultados_torneo.txt\n";
    }
    else {
        std::cout << "Opción inválida.\n";
    }

    return 0;
}
