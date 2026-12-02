#include "VientoSR.h"

VientoSR::VientoSR(Vector3 vel)
{
	_vel = vel;
}

void VientoSR::updateForce(SolidoRigido* solido)
{
	// TODO Actividad 1/2.

	PxRigidDynamic* actor = solido->comprobarDinamico();
	if (!actor) return;

	actor->addForce(_vel, PxForceMode::eFORCE);
}
