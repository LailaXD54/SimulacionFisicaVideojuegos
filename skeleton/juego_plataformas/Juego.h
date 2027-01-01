#pragma once
#include "Pantalla.h"
#include "Objeto.h"

class Juego : public Pantalla {
public:
    explicit Juego(int nivel) : _nivel(nivel) {}
    void init(PxPhysics* p, PxScene* s) override;
    void update(float t) override;
    void keyPress(unsigned char key) override;
    void cleanup() override;
private:
    int _nivel;
    std::unique_ptr<Jugador> _jugador;
    std::vector<std::unique_ptr<Objeto>> _objetos;
};
