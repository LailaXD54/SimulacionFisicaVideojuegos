#include "Bandera.h"

void Bandera::construir() {
    _figuras.clear();
    figura(PxCapsuleGeometry(0.15f, _mit.y), _pos, Vector4(0.8f, 0.8f, 0.8f, 1),
        PxQuat(PxHalfPi, PxVec3(0, 0, 1)));

    const int N = 10;
    const float ALTO = 1.4f, LARGO = 1.8f;
    for (int i = 0; i < N; ++i) {
        float f = (i + 0.5f) / N;
        float ancho = LARGO * (1 - PxAbs(2 * f - 1)); // máximo en el centro
        figura(PxBoxGeometry(ancho / 2, ALTO / (2 * N), 0.1f),
            _pos + PxVec3(0.15f + ancho / 2, _mit.y - f * ALTO, 0),
            Vector4(0.9f, 0.1f, 0.1f, 1));
    }
}
