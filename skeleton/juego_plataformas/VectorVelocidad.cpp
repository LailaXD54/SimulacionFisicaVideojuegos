#include "VectorVelocidad.h"

void VectorVelocidad::construir() {
    _figuras.clear();
    figura(PxBoxGeometry(_mit), _pos, Vector4(0.6f, 0.6f, 0.6f, 0.35f));
    float largo = _vel.magnitude() * 0.1f;
    if (largo <= 0) return;
    PxVec3 d = _vel.getNormalized();
    PxQuat rot(PxAtan2(d.y, d.x), PxVec3(0, 0, 1));
    // línea y punta (bolita) que muestran el vector
    figura(PxBoxGeometry(largo, 0.08f, 0.08f), _pos, Vector4(0.1f, 0.1f, 0.1f, 1), rot);
    figura(PxSphereGeometry(0.22f), _pos + d * largo, Vector4(0.1f, 0.1f, 0.1f, 1));
}
