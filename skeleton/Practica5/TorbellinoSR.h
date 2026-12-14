#pragma once
#include "GeneradorFuerzaSR.h"

// Campo de velocidades que gira en torno al eje Y que pasa por _centro, mas un empuje hacia arriba.
class TorbellinoSR : public GeneradorFuerzaSR {
public:
	TorbellinoSR(Vector3 centro = Vector3(0.0f, 0.0f, 0.0f), float intensidad = 50.0f, float intensidadUP=0.0f, float k1 = 0.0f, float k2 = 0.0f);

	void updateForce(SolidoRigido* solido) override;

	void setCentro(Vector3 c) { _centro = c; }
    void setIntensidad(float i) { _intensidad = i; }
	void setUp(float i) { _intensidadUp = i; }
	void setK1(float i) { _k1 = i; }
	void setK2(float i) { _k2 = i; }


protected:
	Vector3 _centro;
	float _intensidad;
	float _intensidadUp;
	float _k1;
	float _k2;
};
