#pragma once
#include <memory>
#include <vector>
#include "Figura.h"
#include "Jugador.h"
#include <PxPhysics.h>
#include "../core.hpp"

// Base de todo lo que hay en un nivel. mit = mitad del tamaño
class Objeto {
public:
    Objeto(physx::PxVec3 pos, physx::PxVec3 mit) : _pos(pos), _mit(mit) {}
    virtual ~Objeto() = default;
    virtual void tocar(Jugador& j) = 0;
    virtual void reiniciar() {}
    virtual void tecla(unsigned char, Jugador&) {}
    virtual bool completado() const { return false;}
    void colocar(const Vista& v) { for (auto& f : _figuras) f->colocar(v); }
    void setPosicion(physx::PxVec3 p) { _pos = p; construir(); }
    void setTamano(physx::PxVec3 m) { _mit = m; construir(); }
protected:
    virtual void construir() = 0;
    void figura(const physx::PxGeometry& g, physx::PxVec3 p, Vector4 c, physx::PxQuat r = physx::PxQuat(physx::PxIdentity)) {
        _figuras.push_back(std::make_unique<Figura>(g, p, c, r));
    }
    bool alineado(const Jugador& j) const;
    bool toca(const Jugador& j) const;
    bool aterriza(const Jugador& j, float techo) const;
    physx::PxVec3 _pos, _mit;
    std::vector<std::unique_ptr<Figura>> _figuras;
};
