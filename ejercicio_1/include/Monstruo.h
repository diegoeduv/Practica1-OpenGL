#include <string>
#include <iostream>

/**
 * @class Monstruo
 * @brief Clase base abstracta para monstruos con atributos y métodos comunes.
 *
 * Proporciona atributos básicos y métodos virtuales para obtener el tipo y nombre del monstruo.
 */
class Monstruo {
protected:
    std::string nombre;
    int fuerza;
    int agilidad;
    int inteligencia;

public:
    /**
     * @brief Constructor de Monstruo.
     * @param n Nombre del monstruo.
     * @param f Fuerza.
     * @param a Agilidad.
     * @param i Inteligencia.
     */
    Monstruo(const std::string& n, int f, int a, int i)
        : nombre(n), fuerza(f), agilidad(a), inteligencia(i) {}


    /** @brief Obtiene el nombre del monstruo. */
    std::string getNombre() const { return nombre; }
    /** @brief Obtiene la fuerza del monstruo. */
    int getFuerza() const { return fuerza; }
    /** @brief Obtiene la agilidad del monstruo. */
    int getAgilidad() const { return agilidad; }
    /** @brief Obtiene la inteligencia del monstruo. */
    int getInteligencia() const { return inteligencia; }

    /**
     * @brief Obtiene el tipo de monstruo (carácter).
     * @return Carácter que representa el tipo.
     */
    virtual char obtenerTipo() const = 0;
    /**
     * @brief Obtiene el nombre del tipo de monstruo.
     * @return Nombre del tipo.
     */
    virtual std::string obtenerNombreTipo() const = 0;
};

/**
 * @class Orco
 * @brief Clase derivada de Monstruo que representa un orco.
 */
class Orco : public Monstruo {
public:
    Orco(const std::string& n, int f, int a, int i)
        : Monstruo(n, f, a, i) {}
    char obtenerTipo() const override { return 'O'; }
    std::string obtenerNombreTipo() const override { return "Orco"; }
};

/**
 * @class Dragon
 * @brief Clase derivada de Monstruo que representa un dragón.
 */
class Dragon : public Monstruo {
public:
    Dragon(const std::string& n, int f, int a, int i)
        : Monstruo(n, f, a, i) {}
    char obtenerTipo() const override { return 'D'; }
    std::string obtenerNombreTipo() const override { return "Dragón"; }
};

/**
 * @class Troll
 * @brief Clase derivada de Monstruo que representa un troll.
 */
class Troll : public Monstruo {
public:
    Troll(const std::string& n, int f, int a, int i)
        : Monstruo(n, f, a, i) {}
    char obtenerTipo() const override { return 'T'; }
    std::string obtenerNombreTipo() const override { return "Troll"; }
};

/**
 * @class Vampiro
 * @brief Clase derivada de Monstruo que representa un vampiro.
 */
class Vampiro : public Monstruo {
public:
    Vampiro(const std::string& n, int f, int a, int i)
        : Monstruo(n, f, a, i) {}
    char obtenerTipo() const override { return 'V'; }
    std::string obtenerNombreTipo() const override { return "Vampiro"; }
};

/**
 * @class Esqueleto
 * @brief Clase derivada de Monstruo que representa un esqueleto.
 */
class Esqueleto : public Monstruo {
public:
    Esqueleto(const std::string& n, int f, int a, int i)
        : Monstruo(n, f, a, i) {}
    char obtenerTipo() const override { return 'E'; }
    std::string obtenerNombreTipo() const override { return "Esqueleto"; }
};

/**
 * @class Hechicero
 * @brief Clase derivada de Monstruo que representa un hechicero.
 */
class Hechicero : public Monstruo {
public:
    Hechicero(const std::string& n, int f, int a, int i)
        : Monstruo(n, f, a, i) {}
    char obtenerTipo() const override { return 'H'; }
    std::string obtenerNombreTipo() const override { return "Hechicero"; }
};
