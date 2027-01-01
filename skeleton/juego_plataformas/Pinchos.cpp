#include "Pinchos.h"

// Tres conos hechos con discos (cajas) cada vez más estrechos
void Pinchos::construir() {
    _figuras.clear();
    const int N = 8;
    float ancho = _mit.x / 3, alto = _mit.y * 2 / N;
    for (int c = -1; c <= 1; ++c)
        for (int i = 0; i < N; ++i) {
            float r = ancho * (1 - (i + 0.5f) / N);
            figura(PxBoxGeometry(r, alto / 2, r),
                   _pos + PxVec3(c * ancho * 2, -_mit.y + (i + 0.5f) * alto, 0),
                   Vector4(0.3f, 0.3f, 0.35f, 1));
        }
}
