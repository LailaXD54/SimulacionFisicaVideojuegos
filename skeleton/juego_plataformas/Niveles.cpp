#include "Niveles.h"
#include "Plataforma.h"
#include "Pinchos.h"
#include "Bandera.h"
#include "VectorVelocidad.h"
#include "Muelle.h"

using Objetos = std::vector<std::unique_ptr<Objeto>>;

static void nivel1(Objetos& o) {
    o.push_back(std::make_unique<Plataforma>(PxVec3(-8.5f, -5, 0), PxVec3(5.5f, 1, 2)));
    o.push_back(std::make_unique<Plataforma>(PxVec3(8.5f, -5, 0), PxVec3(5.5f, 1, 2)));
    o.push_back(std::make_unique<Pinchos>(PxVec3(0, -5, 0), PxVec3(2.4f, 1, 0.75f)));
    o.push_back(std::make_unique<Bandera>(PxVec3(10, -2, 0)));
}

static void nivel2(Objetos& o) {
    o.push_back(std::make_unique<Plataforma>(PxVec3(-9, -5, 0), PxVec3(4, 1, 2)));
    o.push_back(std::make_unique<Muelle>(PxVec3(-6, -3.6f, 0), PxVec3(1, 0.4f, 1)));
    o.push_back(std::make_unique<Plataforma>(PxVec3(8, -1, 0), PxVec3(5, 0.5f, 2)));
    o.push_back(std::make_unique<Bandera>(PxVec3(10, 1.5f, 0)));
}



bool cargarNivel(int nivel, std::unique_ptr<Jugador>& jugador, Objetos& objetos) {
    PxVec3 inicio(-10, -3.4f, 0); // cámbialo dentro del case si hace falta

    switch (nivel) {
    case 1: nivel1(objetos); break;
    case 2: nivel2(objetos); break;
    default: return false;
    }

    jugador = std::make_unique<Jugador>(inicio);
    return true;
}
