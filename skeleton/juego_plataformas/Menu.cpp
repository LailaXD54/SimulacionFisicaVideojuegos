#include "Menu.h"

void Intro::init(PxPhysics* p, PxScene* s) {
    Pantalla::init(p, s);
    crearBoton(0, 0, MENU, Vector4(0.2f, 0.8f, 0.2f, 1));
}

void MenuNiveles::init(PxPhysics* p, PxScene* s) {
    Pantalla::init(p, s);
    for (int i = 0; i < 6; ++i) {
        bool abierto = i < _desbloqueados;
        float x = (i % 3 - 1) * 7.0f, y = i < 3 ? 2.5f : -2.5f;
        crearBoton(x, y, abierto ? i + 1 : NADA,
                   abierto ? Vector4(1, 0.85f, 0, 1) : Vector4(0.5f, 0.5f, 0.5f, 1));
        numero(i + 1, x, y);
    }
}
