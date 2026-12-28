#include "Figura.h"

void Vista::iniciar() {
    PxVec3 dir = GetCamera()->getDir().getNormalized();
    PxVec3 der = dir.cross(PxVec3(0, 1, 0)).getNormalized();
    centro = GetCamera()->getEye() + dir * 20.0f;
    base = PxQuat(PxMat33(der, der.cross(dir), -dir));
}

PxQuat Vista::giro() const {
    return cenital ? base * PxQuat(PxHalfPi, PxVec3(1, 0, 0)) : base;
}

Figura::Figura(const PxGeometry& geo, PxVec3 p, Vector4 color, PxQuat rot) : pos(p), _rot(rot) {
    _item = new RenderItem(CreateShape(geo), &_pose, color);
}
