#pragma once
#include <memory>
#include "Figura.h"
#include "../Vector3D.h"

class Jugador {
public:
    static constexpr float R = 0.6f;
    explicit Jugador(Vector3D inicio) : _inicio(inicio) { reiniciar(); }
    void mover(float t, bool cenital);
    void cambiarForma() { cubo = !cubo; construir(); }
    void reiniciar();
    void apoyar(float techo) { pos.y = techo + R; vy = 0; enSuelo = true; }
    void impulsar(Vector3D v);
    float masa() const { return cubo ? 3.0f : 1.0f; }
    void colocar(const Vista& v) { _figura->pos = pos.toPxVec3(); _figura->colocar(v); }

    Vector3D pos;
    float vy = 0, baseAnterior = 0;
    bool cubo = false, enSuelo = false, muerto = false;
private:
    void construir();
    Vector3D _inicio;
    float _vx = 0, _vz = 0; // impulso de los vectores
    float _ux = 0, _uz = 0; // velocidad con inercia de la esfera
    std::unique_ptr<Figura> _figura;
};
