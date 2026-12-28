#include "Objeto.h"

bool Objeto::alineado(const Jugador& j) const {
    return physx::PxAbs(j.pos.x - _pos.x) < _mit.x + Jugador::R * 0.8f && physx::PxAbs(j.pos.z - _pos.z) < _mit.z;
}
bool Objeto::toca(const Jugador& j) const {
    physx::PxVec3 d = j.pos.toPxVec3() - _pos;
    const float r = Jugador::R * 0.8f;
    return physx::PxAbs(d.x) < _mit.x + r && physx::PxAbs(d.y) < _mit.y + r && physx::PxAbs(d.z) < _mit.z + r;
}
bool Objeto::aterriza(const Jugador& j, float techo) const {
    return alineado(j) && j.vy <= 0 && j.baseAnterior >= techo - 0.05f && j.pos.y - Jugador::R <= techo;
}
