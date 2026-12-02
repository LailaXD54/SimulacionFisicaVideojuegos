#include "TorbellinoSR.h"

TorbellinoSR::TorbellinoSR(Vector3 centro, float intensidad)
{
	_centro = centro;
	_intensidad = intensidad;
}

void TorbellinoSR::updateForce(SolidoRigido* solido)
{
    PxRigidDynamic* actor = solido->comprobarDinamico();
    if (!actor) return;

    Vector3 eje(0.0f, 1.0f, 0.0f);
    Vector3 r = solido->getPosicion() - _centro;
    Vector3 rPerp = r - eje * r.dot(eje);
    float dist = rPerp.normalize();
    if (dist < 1e-4f) return;

    Vector3 F = _centro.cross(rPerp) * (_intensidad / (dist + 1.0f));
    actor->addForce(F, PxForceMode::eFORCE);
}