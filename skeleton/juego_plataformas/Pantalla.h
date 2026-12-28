#pragma once
#include <memory>
#include <vector>
#include "Figura.h"

const int GANADO = -2, NADA = -1, MENU = 0;

// Base de todas las pantallas: botones y bolas que se disparan
class Pantalla {
public:
    virtual ~Pantalla() = default;
    virtual void init(PxPhysics* physics, PxScene* scene);
    virtual void update(float t);
    virtual void keyPress(unsigned char key);
    virtual void cleanup();
    int destino() const { return _destino; }
protected:
    void crearBoton(float x, float y, int destino, Vector4 color);
    void numero(int n, float x, float y);
    int _destino = NADA;
    Vista _vista;
private:
    void disparar();
    struct Boton { SolidoRigido* solido; int destino; };
    std::vector<Boton> _botones;
    std::vector<std::unique_ptr<Figura>> _letras;
    std::unique_ptr<SistemaSolidoRigido> _sistema;
    PxPhysics* _physics = nullptr;
    PxScene* _scene = nullptr;
};
