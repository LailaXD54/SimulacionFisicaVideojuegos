#include "Juego.h"
#include "Plataforma.h"
#include "Pinchos.h"
#include "Bandera.h"
#include "VectorVelocidad.h"
#include "Muelle.h"
#include "Niveles.h"
#include "Vista2D.h"
void Juego::init(PxPhysics* p, PxScene* s) {
    Pantalla::init(p, s);
    if (!cargarNivel(_nivel, _jugador, _objetos))
        crearBoton(0, 0, GANADO, Vector4(0.9f, 0.8f, 0.1f, 1));
}

void Juego::update(float t) {
    if (!_jugador) { Pantalla::update(t); return; }
    vista2D() = !_vista.cenital;
    _jugador->mover(t, _vista.cenital);
    for (auto& o : _objetos) o->tocar(*_jugador);
    for (auto& o : _objetos)
        if (o->completado() && !_jugador->muerto) _destino = GANADO;
    if (_jugador->muerto) {
        _jugador->reiniciar();
        for (auto& o : _objetos) o->reiniciar();
    }
    _jugador->colocar(_vista);
    for (auto& o : _objetos) o->colocar(_vista);
}

void Juego::keyPress(unsigned char key) {
    if (!_jugador || key == 'm' || key == 'M') { Pantalla::keyPress(key); return; }
    if (key == 'q' || key == 'Q') _jugador->cambiarForma();
    if (key == 'x' || key == 'X') _vista.cenital = !_vista.cenital;
    for (auto& o : _objetos) o->tecla(key, *_jugador);
}

void Juego::cleanup() {
    _objetos.clear();
    _jugador.reset();
    vista2D() = false;
    Pantalla::cleanup();
}
