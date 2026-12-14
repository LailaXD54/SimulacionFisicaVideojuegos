#include "TorbellinoSR.h"

TorbellinoSR::TorbellinoSR(Vector3 centro, float intensidad, float intensidadUP, float k1,float k2)
{
	_centro = centro;
	_intensidad = intensidad;
    _intensidadUp = intensidadUP;
    _k1 = k1;
    _k2 = k2;
}

void TorbellinoSR::updateForce(SolidoRigido* solido)
{
    PxRigidDynamic* actor = solido->comprobarDinamico();
    if (!actor) return;

    Vector3 vel = Vector3{ -(solido->getPosicion().z - _centro.z), _intensidadUp - (solido->getPosicion().y - _centro.y),solido->getPosicion().x - _centro.x } * _intensidad;

    Vector3 diff = vel - actor->getLinearVelocity();
    
    Vector3 F = diff * _k1 + diff * diff.magnitude() * _k2;
    actor->addForce(F);
}