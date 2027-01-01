#include <windows.h>
#include "Jugador.h"
#include "../Practica5/SistemaSolidoRigido.h"

static bool pulsada(int k) { return (GetAsyncKeyState(k) & 0x8000) != 0; }

void Jugador::construir() {
    if (cubo) _figura = std::make_unique<Figura>(PxBoxGeometry(R, R, R), pos.toPxVec3(), Vector4(0.9f, 0.1f, 0.1f, 1));
    else _figura = std::make_unique<Figura>(PxSphereGeometry(R), pos.toPxVec3(), Vector4(0.1f, 0.4f, 0.9f, 1));
}

void Jugador::reiniciar() {
    pos = _inicio;
    vy = _vx = _vz = 0;
    cubo = muerto = false;
    construir();
}

void Jugador::impulsar(Vector3D v) {
    _vx = v.x / masa(); // a más masa, menos velocidad
    _vz = v.z / masa();
    if (v.y != 0) vy = v.y / masa();
}

void Jugador::mover(float t, bool cenital) {
    const float rapidez = cubo ? 5.0f : 9.0f;
    float x = 0, z = 0;
    if (pulsada(VK_LEFT)) x -= rapidez;
    if (pulsada(VK_RIGHT)) x += rapidez;
    if (pulsada(VK_SPACE) && enSuelo) vy = cubo ? 9.0f : 13.0f;
    if (cenital && pulsada(VK_UP)) z -= rapidez;
    if (cenital && pulsada(VK_DOWN)) z += rapidez;

    if (!cubo) { // esfera: hielo
        const float ACELERAR = 5.0f, DESLIZAR = 1.2f;
        _ux += (x - _ux) * PxMin((x != 0 ? ACELERAR : DESLIZAR) * t, 1.0f);
        _uz += (z - _uz) * PxMin((z != 0 ? ACELERAR : DESLIZAR) * t, 1.0f);
        x = _ux;
        z = _uz;
    }
    else { // cubo: responde al instante
        _ux = x;
        _uz = z;
    }

    baseAnterior = pos.y - R;
    vy -= 28.0f * t;
    pos += Vector3D(x + _vx, vy, z + _vz) * t;

    float freno = PxMax(0.0f, 1.0f - (enSuelo ? 4.0f : 1.0f) * t);
    _vx *= freno;
    _vz *= freno;
    enSuelo = false;
    if (pos.y < -12 || PxAbs(pos.x) > 15 || PxAbs(pos.z) > 9) muerto = true;
}
