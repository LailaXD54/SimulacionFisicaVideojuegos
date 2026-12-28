#include <string>
#include "Pantalla.h"

static const PxVec3 MIT(2.0f, 1.2f, 0.1f);

void Pantalla::init(PxPhysics* physics, PxScene* scene) {
    _physics = physics;
    _scene = scene;
    _sistema = std::make_unique<SistemaSolidoRigido>(physics, scene);
    _vista.iniciar();
}

void Pantalla::update(float t) {
    _sistema->update(t);
    for (SolidoRigido* bola : _sistema->getSolidos())
        for (const Boton& b : _botones)
            if (b.destino != NADA && PxGeometryQuery::overlap(
                    PxSphereGeometry(1.0f), bola->getActor()->getGlobalPose(),
                    PxBoxGeometry(MIT), b.solido->getActor()->getGlobalPose()))
                _destino = b.destino;
}

void Pantalla::keyPress(unsigned char key) {
    if (key == 'm' || key == 'M') _destino = MENU;
    if (key == 'b' || key == 'B') disparar();
}

void Pantalla::cleanup() {
    _sistema.reset();
    for (Boton& b : _botones) delete b.solido;
    _botones.clear();
    _letras.clear();
}

void Pantalla::crearBoton(float x, float y, int destino, Vector4 color) {
    SolidoRigido* s = SistemaSolidoRigido::crearCajaEstatica(_physics, _scene,
        PxTransform(_vista.punto(PxVec3(x, y, 0)), _vista.giro()), MIT, color);
    s->getActor()->setActorFlag(PxActorFlag::eDISABLE_SIMULATION, true);
    _botones.push_back({ s, destino });
}

void Pantalla::numero(int n, float x, float y) {
    const char* seg[] = { "bc", "abged", "abgcd", "fgbc", "afgcd", "afgecd" };
    // x, y, medio ancho y medio alto de los segmentos a..g
    const float d[7][4] = { {0,0.7f,0.45f,0.1f}, 
                            {0.4f,0.35f,0.1f,0.4f}, 
                            {0.4f,-0.35f,0.1f,0.4f}, 
                            {0,-0.7f,0.45f,0.1f},
                            {-0.4f,-0.35f,0.1f,0.4f},
                            {-0.4f,0.35f,0.1f,0.4f}, 
                            {0,0,0.45f,0.1f} };
    for (char c : std::string(seg[n - 1])) {
        const float* s = d[c - 'a'];
        _letras.push_back(std::make_unique<Figura>(PxBoxGeometry(s[2], s[3], 0.1f),
            PxVec3(x + s[0], y + s[1], 0.3f), Vector4(0, 0, 0, 1)));
        _letras.back()->colocar(_vista);
    }
}

void Pantalla::disparar() {
    PxVec3 dir = GetCamera()->getDir().getNormalized();
    PxRigidDynamic* actor = _physics->createRigidDynamic(PxTransform(GetCamera()->getEye() + dir * 2.0f));
    PxShape* forma = CreateShape(PxSphereGeometry(1.0f));
    actor->attachShape(*forma);
    PxRigidBodyExt::setMassAndUpdateInertia(*actor, 20.0f);
    actor->setActorFlag(PxActorFlag::eDISABLE_GRAVITY, true);
    actor->setLinearVelocity(dir * 20.0f);
    _scene->addActor(*actor);
    RenderItem* ri = new RenderItem(forma, actor, Vector4(0.9f, 0.2f, 0.2f, 1));
    _sistema->agregar(new SolidoRigido(actor, ri, "bola", 5.0f));
}
