#pragma once

inline bool& vista2D() {
    static bool activa = false;
    return activa;
}