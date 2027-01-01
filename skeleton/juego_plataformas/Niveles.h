#pragma once
#include <memory>
#include <vector>
#include "Objeto.h"

// Rellena el jugador y los objetos. Devuelve false si el nivel no existe todavía
bool cargarNivel(int nivel, std::unique_ptr<Jugador>& jugador,
                 std::vector<std::unique_ptr<Objeto>>& objetos);
