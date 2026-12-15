#ifndef ARBOL_H
#define ARBOL_H

#include <raylib.h>
#include <string>

struct Nodo{
    int valor;
    Nodo* izquierdo;
    Nodo*derecho;
    
    //Para raylib
    float X, Y, escala;
    bool dibujarPop;
    
};

int altura(Nodo* raiz){
    if(raiz == nullptr) return -1;
    int izq = altura(raiz->izquierdo);
    int der = altura(raiz->derecho);

    return (izq > der ? izq:der) + 1;
}

int factorEquilibrio(Nodo* raiz){
    if(raiz == nullptr) return 0;
    return altura(raiz->izquierdo) - altura(raiz->derecho);
}

Nodo* rotarDerecha(Nodo* y){
    if(y == nullptr || y->izquierdo == nullptr) return y;
    Nodo* x = y->izquierdo;
    Nodo* temp = x->derecho;

    x->derecho = y;
    y->izquierdo = temp;
    return x;
}

Nodo* rotarIzquierda(Nodo* x){
    if(x == nullptr || x->derecho == nullptr) return x;
    Nodo* y = x->derecho;
    Nodo* temp = y->izquierdo;

    y->izquierdo = x;
    x->derecho = temp;
    return y;
}

Nodo* balancearArbol(Nodo* raiz, int clave){
    int factor = factorEquilibrio(raiz);

    //Caso II
    if(factor > 1 && raiz->izquierdo != nullptr && clave < raiz->izquierdo->valor){
        return rotarDerecha(raiz);
    }

    //CASO DD
    if(factor < -1 && raiz->derecho != nullptr && clave > raiz->derecho->valor){
        return rotarIzquierda(raiz);
    }

    //Caso ID
    if(factor > 1 && raiz->izquierdo != nullptr && clave > raiz->izquierdo->valor){
        raiz->izquierdo = rotarIzquierda(raiz->izquierdo);
        return rotarDerecha(raiz);
    }

    //Caso DI
    if(factor < -1 && raiz->derecho != nullptr && clave < raiz->derecho->valor){
        raiz->derecho = rotarDerecha(raiz->derecho);
        return rotarIzquierda(raiz);
    }
    return raiz;
}

Nodo* crearNodo(int clave){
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

Nodo* insertar(Nodo* raiz, int clave){
    if(raiz == nullptr){
        return crearNodo(clave);
    }
    
    if(clave < raiz->valor){
        raiz->izquierdo = insertar(raiz->izquierdo, clave);
    }else if(clave > raiz->valor){
        raiz->derecho = insertar(raiz->derecho, clave);
    }else{
        return raiz;
    }

    return balancearArbol(raiz, clave);
}

Nodo* eliminar(Nodo* raiz , int clave, bool menorMayor){
    if(raiz == nullptr) return raiz;

    if(clave < raiz->valor){
        raiz->izquierdo = eliminar(raiz->izquierdo, clave, menorMayor);
    }else if(clave > raiz->valor){
        raiz->derecho = eliminar(raiz->derecho, clave, menorMayor);
    }else{
        //Caso 1: Nodo hoja
        if(raiz->izquierdo == nullptr && raiz->derecho == nullptr){
            delete raiz;
            return nullptr;
        }

        //Caso 2: Nodo con un hijo
        if(raiz->izquierdo == nullptr){
            Nodo* aux = raiz->derecho;
            delete raiz;
            return aux;
        }
        if(raiz->derecho == nullptr){
            Nodo* aux = raiz->izquierdo;
            delete raiz;
            return aux;
        }

        //Caso 3: Nodo con dos hijos
        if(menorMayor){
            Nodo* predecesor = raiz->izquierdo;
            while(predecesor->derecho != nullptr) predecesor = predecesor->derecho;
            raiz->valor = predecesor->valor;
            raiz->izquierdo = eliminar(raiz->izquierdo, predecesor->valor, menorMayor);
        }else{
            Nodo* sucesor = raiz->derecho;
            while(sucesor->izquierdo != nullptr) sucesor = sucesor->izquierdo;
            raiz->valor = sucesor->valor;
            raiz->derecho = eliminar(raiz->derecho, sucesor->valor, menorMayor);
        }

    }

    if(raiz == nullptr) return nullptr;
    int factor = factorEquilibrio(raiz);

    if(factor > 1){
        if(factorEquilibrio(raiz->izquierdo) < 0){
            raiz->izquierdo = rotarIzquierda(raiz->izquierdo);
        }
        return rotarDerecha(raiz);
    }

    if(factor < -1){
        if(factorEquilibrio(raiz->derecho) > 0){
            raiz->derecho = rotarDerecha(raiz->derecho);
        }
        return rotarIzquierda(raiz);
    }
    return raiz;
}

void preorden(Nodo* raiz, Nodo* arreglo[], int& cantidad, int maxCapacidad){
    if(raiz == nullptr || cantidad >= maxCapacidad) return;
    arreglo[cantidad++] = raiz;
    preorden(raiz->izquierdo, arreglo, cantidad, maxCapacidad);
    preorden(raiz->derecho, arreglo, cantidad, maxCapacidad);
}

void inorden(Nodo* raiz, Nodo* arreglo[], int& cantidad, int maxCapacidad){
    if(raiz == nullptr || cantidad >= maxCapacidad) return;
    inorden(raiz->izquierdo, arreglo, cantidad, maxCapacidad);
    if(cantidad < maxCapacidad){
        arreglo[cantidad++] = raiz;
    }
    inorden(raiz->derecho, arreglo, cantidad, maxCapacidad);
}

void postorden(Nodo* raiz, Nodo* arreglo[], int& cantidad, int maxCapacidad){
    if(raiz == nullptr || cantidad >= maxCapacidad) return;
    postorden(raiz->izquierdo, arreglo, cantidad, maxCapacidad);
    postorden(raiz->derecho, arreglo, cantidad, maxCapacidad);
    if(cantidad < maxCapacidad){
        arreglo[cantidad++] = raiz;
    }
}

void liberar(Nodo* raiz){
    if(raiz == nullptr) return;
    liberar(raiz->izquierdo);
    liberar(raiz->derecho);
    delete raiz;
}

void animacionArbol(Nodo* raiz, float x, float y, float sepX, float sepY){
    if(raiz == nullptr) return;

    raiz->X = x;
    raiz->Y = y;

    if(raiz->dibujarPop){
        raiz->escala += GetFrameTime() * 2.0f;
        if(raiz->escala >= 1.15f){
            raiz->escala = 1.0f;
            raiz->dibujarPop = false;
        }
    }

    float siguienteSep = sepX * 0.6f;
    if(siguienteSep < 35.0f) siguienteSep = 35.0f;

    if(raiz->izquierdo != nullptr)
    animacionArbol(raiz->izquierdo, x - sepX, y + sepY, siguienteSep, sepY);
    if(raiz->derecho != nullptr)
    animacionArbol(raiz->derecho, x + sepX, y + sepY, siguienteSep, sepY);
}

void dibujarNodo(Nodo* nodo, bool resaltado){
    if(nodo == nullptr) return;
    float tamBase = 50.0f;
    float tam = tamBase * nodo->escala;
    float posX = nodo->X - tam * 0.5f;
    float posY = nodo->Y - tam * 0.5f;

    int tamFuente = (int)(24.0f * nodo->escala);
    if(tamFuente < 4) tamFuente = 4;
    
    const char* textoMostrar = TextFormat("%d", nodo->valor);
    int anchoTexto = MeasureText(textoMostrar, tamFuente);
    int textoX = (int)(posX + (tam - anchoTexto) * 0.5f);
    int textoY = (int)(posY + (tam - tamFuente) * 0.5f);

    Color relleno = resaltado ? GOLD : SKYBLUE;
    Color borde = resaltado ? ORANGE : DARKBLUE;

    DrawRectangle((int)posX, (int)posY, (int)tam, (int)tam, relleno);
    DrawRectangleLines((int)posX, (int)posY, (int)tam, (int)tam, borde);
    DrawText(textoMostrar, textoX, textoY, tamFuente, BLACK);
}

void dibujarArbolGrafico(Nodo* raiz, Nodo* nodoResaltado = nullptr) {
    if (raiz == nullptr) return;

    if (raiz->izquierdo != nullptr) {
        DrawLine((int)raiz->X, (int)raiz->Y, (int)raiz->izquierdo->X, (int)raiz->izquierdo->Y, DARKGRAY);
        dibujarArbolGrafico(raiz->izquierdo, nodoResaltado);
    }
    if (raiz->derecho != nullptr) {
        DrawLine((int)raiz->X, (int)raiz->Y, (int)raiz->derecho->X, (int)raiz->derecho->Y, DARKGRAY);
        dibujarArbolGrafico(raiz->derecho, nodoResaltado);
    }

    dibujarNodo(raiz, raiz == nodoResaltado);
}
#endif // ARBOL_H
