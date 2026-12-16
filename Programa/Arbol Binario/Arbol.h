#ifndef ARBOL_H
#define ARBOL_H

#include <raylib.h>
#include <string>

struct Nodo {
    int valor;
    Nodo* izquierdo;
    Nodo* derecho;

    // Para raylib
    float X, Y, escala;
    bool dibujarPop;
};

int altura(Nodo* raiz) {
    if (raiz == nullptr) return -1;
    int izq = altura(raiz->izquierdo);
    int der = altura(raiz->derecho);

    return (izq > der ? izq : der) + 1;
}

int factorEquilibrio(Nodo* raiz) {
    if (raiz == nullptr) return 0;
    return altura(raiz->izquierdo) - altura(raiz->derecho);
}

Nodo* rotarDerecha(Nodo* y) {
    if (y == nullptr || y->izquierdo == nullptr) return y;
    Nodo* x = y->izquierdo;
    Nodo* temp = x->derecho;

    x->derecho = y;
    y->izquierdo = temp;
    return x;
}

Nodo* rotarIzquierda(Nodo* x) {
    if (x == nullptr || x->derecho == nullptr) return x;
    Nodo* y = x->derecho;
    Nodo* temp = y->izquierdo;

    y->izquierdo = x;
    x->derecho = temp;
    return y;
}

Nodo* balancearArbol(Nodo* raiz, int clave) {
    int factor = factorEquilibrio(raiz);

    // Caso II
    if (factor > 1 && raiz->izquierdo != nullptr && clave < raiz->izquierdo->valor) {
        return rotarDerecha(raiz);
    }

    // CASO DD
    if (factor < -1 && raiz->derecho != nullptr && clave > raiz->derecho->valor) {
        return rotarIzquierda(raiz);
    }

    // Caso ID
    if (factor > 1 && raiz->izquierdo != nullptr && clave > raiz->izquierdo->valor) {
        raiz->izquierdo = rotarIzquierda(raiz->izquierdo);
        return rotarDerecha(raiz);
    }

    // Caso DI
    if (factor < -1 && raiz->derecho != nullptr && clave < raiz->derecho->valor) {
        raiz->derecho = rotarDerecha(raiz->derecho);
        return rotarIzquierda(raiz);
    }
    return raiz;
}

Nodo* crearNodo(int clave) {
    Nodo* nuevo = new Nodo();
    nuevo->valor = clave;
    nuevo->izquierdo = nullptr;
    nuevo->derecho = nullptr;
    nuevo->X = 0;
    nuevo->Y = 0;
    nuevo->escala = 0.2f;
    nuevo->dibujarPop = true;

    return nuevo;
}

Nodo* insertar(Nodo* raiz, int clave) {
    if (raiz == nullptr) {
        return crearNodo(clave);
    }

    if (clave < raiz->valor) {
        raiz->izquierdo = insertar(raiz->izquierdo, clave);
    } else if (clave > raiz->valor) {
        raiz->derecho = insertar(raiz->derecho, clave);
    } else {
        return raiz;
    }

    return balancearArbol(raiz, clave);
}

Nodo* buscarNodo(Nodo* raiz, int clave) {
    if (raiz == nullptr || raiz->valor == clave) return raiz;
    if (clave < raiz->valor) return buscarNodo(raiz->izquierdo, clave);
    return buscarNodo(raiz->derecho, clave);
}

void busquedaProfundidad(Nodo* raiz, int clave, Nodo* ruta[], int &cantidad, int maxCapacidad, bool &encontrado) {
    if (raiz == nullptr || encontrado || cantidad >= maxCapacidad) return;

    ruta[cantidad++] = raiz;
    if (raiz->valor == clave) {
        encontrado = true;
        return;
    }

    busquedaProfundidad(raiz->izquierdo, clave, ruta, cantidad, maxCapacidad, encontrado);
    busquedaProfundidad(raiz->derecho, clave, ruta, cantidad, maxCapacidad, encontrado);
}

void busquedaAnchura(Nodo* raiz, int clave, Nodo* ruta[], int& cantidad, int maxCap, bool& encontrado) {
    if (raiz == nullptr) return;

    Nodo* cola[256];
    int frente = 0;
    int finalCola = 0;
    cola[finalCola++] = raiz;

    while (frente < finalCola && cantidad < maxCap) {
        Nodo* actual = cola[frente++];
        ruta[cantidad++] = actual;

        if (actual->valor == clave) {
            encontrado = true;
            return;
        }

        if (actual->izquierdo != nullptr && finalCola < 256) {
            cola[finalCola++] = actual->izquierdo;
        }
        if (actual->derecho != nullptr && finalCola < 256) {
            cola[finalCola++] = actual->derecho;
        }
    }
}

Nodo* obtenerPredecesor(Nodo* nodo) {
    if (nodo == nullptr || nodo->izquierdo == nullptr) return nullptr;
    Nodo* actual = nodo->izquierdo;
    while (actual->derecho != nullptr) actual = actual->derecho;
    return actual;
}

Nodo* obtenerSucesor(Nodo* nodo) {
    if (nodo == nullptr || nodo->derecho == nullptr) return nullptr;
    Nodo* actual = nodo->derecho;
    while (actual->izquierdo != nullptr) actual = actual->izquierdo;
    return actual;
}

Nodo* eliminar(Nodo* raiz, int clave, bool menorMayor) {
    if (raiz == nullptr) return raiz;

    if (clave < raiz->valor) {
        raiz->izquierdo = eliminar(raiz->izquierdo, clave, menorMayor);
    } else if (clave > raiz->valor) {
        raiz->derecho = eliminar(raiz->derecho, clave, menorMayor);
    } else {
        // Caso 1: Nodo hoja
        if (raiz->izquierdo == nullptr && raiz->derecho == nullptr) {
            delete raiz;
            return nullptr;
        }

        // Caso 2: Nodo con un hijo
        if (raiz->izquierdo == nullptr) {
            Nodo* aux = raiz->derecho;
            delete raiz;
            return aux;
        }
        if (raiz->derecho == nullptr) {
            Nodo* aux = raiz->izquierdo;
            delete raiz;
            return aux;
        }

        // Caso 3: Nodo con dos hijos
        if (menorMayor) {
            Nodo* predecesor = raiz->izquierdo;
            while (predecesor->derecho != nullptr) predecesor = predecesor->derecho;
            raiz->valor = predecesor->valor;
            raiz->escala = 0.2f;
            raiz->dibujarPop = true; // Efecto pop al reemplazar el valor
            raiz->izquierdo = eliminar(raiz->izquierdo, predecesor->valor, menorMayor);
        } else {
            Nodo* sucesor = raiz->derecho;
            while (sucesor->izquierdo != nullptr) sucesor = sucesor->izquierdo;
            raiz->valor = sucesor->valor;
            raiz->escala = 0.2f;
            raiz->dibujarPop = true; // Efecto pop al reemplazar el valor
            raiz->derecho = eliminar(raiz->derecho, sucesor->valor, menorMayor);
        }
    }

    if (raiz == nullptr) return nullptr;
    int factor = factorEquilibrio(raiz);

    if (factor > 1) {
        if (factorEquilibrio(raiz->izquierdo) < 0) {
            raiz->izquierdo = rotarIzquierda(raiz->izquierdo);
        }
        return rotarDerecha(raiz);
    }

    if (factor < -1) {
        if (factorEquilibrio(raiz->derecho) > 0) {
            raiz->derecho = rotarDerecha(raiz->derecho);
        }
        return rotarIzquierda(raiz);
    }
    return raiz;
}

void preorden(Nodo* raiz, Nodo* arreglo[], int& cantidad, int maxCapacidad) {
    if (raiz == nullptr || cantidad >= maxCapacidad) return;
    arreglo[cantidad++] = raiz;
    preorden(raiz->izquierdo, arreglo, cantidad, maxCapacidad);
    preorden(raiz->derecho, arreglo, cantidad, maxCapacidad);
}

void inorden(Nodo* raiz, Nodo* arreglo[], int& cantidad, int maxCapacidad) {
    if (raiz == nullptr || cantidad >= maxCapacidad) return;
    inorden(raiz->izquierdo, arreglo, cantidad, maxCapacidad);
    if (cantidad < maxCapacidad) {
        arreglo[cantidad++] = raiz;
    }
    inorden(raiz->derecho, arreglo, cantidad, maxCapacidad);
}

void postorden(Nodo* raiz, Nodo* arreglo[], int& cantidad, int maxCapacidad) {
    if (raiz == nullptr || cantidad >= maxCapacidad) return;
    postorden(raiz->izquierdo, arreglo, cantidad, maxCapacidad);
    postorden(raiz->derecho, arreglo, cantidad, maxCapacidad);
    if (cantidad < maxCapacidad) {
        arreglo[cantidad++] = raiz;
    }
}

void liberar(Nodo* raiz) {
    if (raiz == nullptr) return;
    liberar(raiz->izquierdo);
    liberar(raiz->derecho);
    delete raiz;
}

void animacionArbol(Nodo* raiz, float x, float y, float sepX, float sepY) {
    if (raiz == nullptr) return;

    raiz->X = x;
    raiz->Y = y;

    if (raiz->dibujarPop) {
        raiz->escala += GetFrameTime() * 2.0f;
        if (raiz->escala >= 1.15f) {
            raiz->escala = 1.0f;
            raiz->dibujarPop = false;
        }
    }

    float siguienteSep = sepX * 0.5f;

    if (raiz->izquierdo != nullptr)
        animacionArbol(raiz->izquierdo, x - sepX, y + sepY, siguienteSep, sepY);
    if (raiz->derecho != nullptr)
        animacionArbol(raiz->derecho, x + sepX, y + sepY, siguienteSep, sepY);
}

// tipoResaltado: 0 = normal, 1 = amarillo (actual/reemplazo), 2 = rojo (no coincide/eliminar), 3 = verde (encontrado)
void dibujarNodo(Nodo* nodo, int tipoResaltado) {
    if (nodo == nullptr) return;
    float tamBase = 50.0f;
    float tam = tamBase * nodo->escala;
    float posX = nodo->X - tam * 0.5f;
    float posY = nodo->Y - tam * 0.5f;

    int tamFuente = (int)(24.0f * nodo->escala);
    if (tamFuente < 4) tamFuente = 4;

    const char* textoMostrar = TextFormat("%d", nodo->valor);
    int anchoTexto = MeasureText(textoMostrar, tamFuente);
    int textoX = (int)(posX + (tam - anchoTexto) * 0.5f);
    int textoY = (int)(posY + (tam - tamFuente) * 0.5f);

    Color relleno = SKYBLUE;
    Color borde = DARKBLUE;

    if (tipoResaltado == 1) {
        relleno = GOLD;
        borde = ORANGE;
    } else if (tipoResaltado == 2) {
        relleno = (Color){ 255, 110, 110, 255 };
        borde = RED;
    } else if (tipoResaltado == 3) {
        relleno = (Color){ 110, 230, 130, 255 };
        borde = DARKGREEN;
    }

    DrawRectangle((int)posX, (int)posY, (int)tam, (int)tam, relleno);
    DrawRectangleLines((int)posX, (int)posY, (int)tam, (int)tam, borde);
    DrawText(textoMostrar, textoX, textoY, tamFuente, BLACK);
}

bool esNodoDescartado(Nodo* nodo, Nodo* ruta[], int cantidad) {
    if (ruta == nullptr || cantidad <= 0) return false;
    for (int i = 0; i < cantidad; i++) {
        if (ruta[i] == nodo) return true;
    }
    return false;
}

void dibujarArbolGrafico(
    Nodo* raiz,
    Nodo* nodoAmarillo = nullptr,
    Nodo* nodoRojo = nullptr,
    Nodo* nodoVerde = nullptr,
    Nodo* rutaDescartados[] = nullptr,
    int cantDescartados = 0
) {
    if (raiz == nullptr) return;

    if (raiz->izquierdo != nullptr) {
        DrawLine((int)raiz->X, (int)raiz->Y, (int)raiz->izquierdo->X, (int)raiz->izquierdo->Y, DARKGRAY);
        dibujarArbolGrafico(raiz->izquierdo, nodoAmarillo, nodoRojo, nodoVerde, rutaDescartados, cantDescartados);
    }
    if (raiz->derecho != nullptr) {
        DrawLine((int)raiz->X, (int)raiz->Y, (int)raiz->derecho->X, (int)raiz->derecho->Y, DARKGRAY);
        dibujarArbolGrafico(raiz->derecho, nodoAmarillo, nodoRojo, nodoVerde, rutaDescartados, cantDescartados);
    }

    int estado = 0;
    if (raiz == nodoVerde) {
        estado = 3;
    } else if (raiz == nodoAmarillo) {
        estado = 1;
    } else if (raiz == nodoRojo || esNodoDescartado(raiz, rutaDescartados, cantDescartados)) {
        estado = 2;
    }

    dibujarNodo(raiz, estado);
}

#endif // ARBOL_H
