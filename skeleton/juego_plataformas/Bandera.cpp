#include "Bandera.h"

void Bandera::construir() {
    _figuras.clear();
    // La cápsula viene tumbada: se gira para ponerla de pie
    figura(PxCapsuleGeometry(0.15f, _mit.y), _pos, Vector4(0.8f, 0.8f, 0.8f, 1),
           PxQuat(PxHalfPi, PxVec3(0, 0, 1)));
    for (int i = 0; i < 8; ++i)
        figura(PxBoxGeometry(0.8f * (1 - i / 8.0f), 0.08f, 0.1f),
               _pos + PxVec3(0, _mit.y + 0.16f * i, 0), Vector4(0.9f, 0.1f, 0.1f, 1));
}
