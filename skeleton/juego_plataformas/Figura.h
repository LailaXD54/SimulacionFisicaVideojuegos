#pragma once
#include "../RenderUtils.hpp"
#include "../Practica5/SistemaSolidoRigido.h"

// Convierte coordenadas del juego a la pantalla, en 2D (de lado) o cenital
struct Vista {
    PxVec3 centro{ PxZero };
    PxQuat base{ PxIdentity };
    bool cenital = false;
    void iniciar();
    PxQuat giro() const;
    PxVec3 punto(const PxVec3& p) const { return centro + giro().rotate(p); }
};

// Un dibujo (sin colisión) que se libera solo
class Figura {
public:
    Figura(const PxGeometry& geo, PxVec3 pos, Vector4 color, PxQuat rot = PxQuat(PxIdentity));
    ~Figura() { _item->release(); }
    Figura(const Figura&) = delete;
    void colocar(const Vista& v) { _pose = PxTransform(v.punto(pos), v.giro() * _rot); }
    PxVec3 pos;
private:
    PxQuat _rot;
    PxTransform _pose{ PxIdentity };
    RenderItem* _item;
};
