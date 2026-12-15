#ifndef INTERFAZ_H
#define INTERFAZ_H

#include <raylib.h>
#include <raygui.h>
#include <cstdlib>
#include "Arbol.h"

#define ANCHO_VENTANA 1000
#define ALTO_VENTANA 600

bool GuiRadioButton(Rectangle bounds, const char *text, bool active) {
    // Detectar clic sobre el círculo o su texto
    if (CheckCollisionPointRec(GetMousePosition(), bounds) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        active = true;
    }

    float radio = bounds.height / 2.0f;
    Vector2 centro = { bounds.x + radio, bounds.y + radio };

    // Círculo exterior y punto interior si está activo
    DrawCircleLines((int)centro.x, (int)centro.y, radio, active ? DARKBLUE : GRAY);
    if (active) {
        DrawCircle((int)centro.x, (int)centro.y, radio * 0.55f, SKYBLUE);
    }

    // Texto a la derecha del círculo
    DrawText(text, (int)(bounds.x + bounds.height + 8), (int)(bounds.y + (bounds.height - 15) / 2), 15, DARKGRAY);
    return active;
}

float calcularAltoPanel(int cantidadFilas, float margenSup, float margenInf, float altoFila, float espacioFila) {
    if (cantidadFilas <= 0) {
        return margenSup + margenInf;
    }
    return margenSup + (cantidadFilas * altoFila) + ((cantidadFilas - 1) * espacioFila) + margenInf;
}

float filaY(float yPanel, int indiceFila, float margenSup, float altoFila, float espacioFila) {
    return yPanel + margenSup + indiceFila * (altoFila + espacioFila);
}



void dibujarCuadroNodo(int numero){
    // Propiedades del cuadro y su valor
    float posX = 360.0f;
    float posY = 10.0f;
    float tamano = 50.0f;
    int tamanoFuente = 32;

    //Dibujar
    const char* textoMostrar = TextFormat("%d", numero);
    int anchoTexto = MeasureText(textoMostrar, tamanoFuente);
    int textoX = (int)(posX + (tamano - anchoTexto) / 2.0f);
    int textoY = (int)(posY + (tamano - tamanoFuente) / 2.0f);

    DrawRectangle((int)posX, (int)posY, (int)tamano, (int)tamano, SKYBLUE);
    DrawRectangleLines((int)posX, (int)posY, (int)tamano, (int)tamano, DARKBLUE);
    DrawText(textoMostrar, textoX, textoY, tamanoFuente, BLACK);
}

void mostrarInterfaz(){
    char textoInsertar[95] = "Insertar nodo...";
    bool insertarEditMode = false;
    bool insertarPlaceholder = true;

    char textoEliminar[95] = "Eliminar nodo...";
    bool eliminarEditMode = false;
    bool eliminarPlaceholder = true;

    char textoBuscar[95] = "Buscar valor...";
    bool buscarEditMode = false;
    bool buscarPlaceholder = true;

    bool busquedaProfundidad = false;
    int opcionBusqueda = 0;
    int tipoRecorrido = 0;

    Nodo* raiz = nullptr;

    // Parámetros de diseño dinámico de paneles
    float panelX = 10.0f;
    float panelAncho = 330.0f;
    float margenSup = 22.0f;
    float margenInf = 12.0f;
    float altoFila = 32.0f;
    float espacioFila = 8.0f;
    float separacionPaneles = 14.0f;

    int filasOperaciones = 2; // Insertar, Eliminar
    int filasBusqueda = 3;    // Caja+botón, Profundidad, Anchura
    int filasRecorridos = 3;   // Preorden, Inorden, Postorden
    int filasInformacion = 1; // Información adicional (si es necesario)

    InitWindow(ANCHO_VENTANA, ALTO_VENTANA, "Arbol Binario");
    SetTargetFPS(60);
    GuiSetStyle(DEFAULT, TEXT_SIZE, 15);

    while (!WindowShouldClose()) {
        float yOperaciones = 10.0f;
        float altoOperaciones = calcularAltoPanel(filasOperaciones, margenSup, margenInf, altoFila, espacioFila);

        float yBusqueda = yOperaciones + altoOperaciones + separacionPaneles;
        float altoBusqueda = calcularAltoPanel(filasBusqueda, margenSup, margenInf, altoFila, espacioFila);

        float yRecorridos = yBusqueda + altoBusqueda + separacionPaneles;
        float altoRecorridos = calcularAltoPanel(filasRecorridos, margenSup, margenInf, altoFila, espacioFila);

        float yInformacion = yRecorridos + altoRecorridos + separacionPaneles;
        float altoInformacion = calcularAltoPanel(filasInformacion, margenSup, margenInf, altoFila, espacioFila);

        animacionArbol(raiz, 675.0f, 80.0f, 150.0f, 85.0f);
        BeginDrawing();
            ClearBackground(RAYWHITE);
            DrawRectangle(0, 0, GetScreenWidth() - 650, GetScreenHeight(), Fade(LIGHTGRAY, 0.3f));
            DrawLine(GetScreenWidth() - 650, 0, GetScreenWidth() - 650, GetScreenHeight(), Fade(LIGHTGRAY, 0.6f));
            // --- PANEL OPERACIONES ---
            GuiGroupBox((Rectangle){ panelX, yOperaciones, panelAncho, altoOperaciones }, "Operaciones");

            float yOp0 = filaY(yOperaciones, 0, margenSup, altoFila, espacioFila);
            if (insertarEditMode && insertarPlaceholder) {
                textoInsertar[0] = '\0';
                insertarPlaceholder = false;
            }
            if (GuiTextBox((Rectangle){ 20, yOp0, 200, altoFila }, textoInsertar, sizeof(textoInsertar), insertarEditMode)) {
                insertarEditMode = !insertarEditMode;
                if (insertarEditMode) {
                    eliminarEditMode = false;
                    buscarEditMode = false;
                }
            }
            if (!insertarEditMode && textoInsertar[0] == '\0') {
                TextCopy(textoInsertar, "Insertar nodo...");
                insertarPlaceholder = true;
            }
            if (GuiButton((Rectangle){ 230, yOp0, 100, altoFila }, "Insertar")) {
                if (!insertarPlaceholder && textoInsertar[0] != '\0') {
                    int numero = atoi(textoInsertar);
                    raiz = insertar(raiz, numero);
                    textoInsertar[0] = '\0';
                    insertarPlaceholder = true;
                    TextCopy(textoInsertar, "Insertar nodo...");
                }
            }

            float yOp1 = filaY(yOperaciones, 1, margenSup, altoFila, espacioFila);
            if (eliminarEditMode && eliminarPlaceholder) {
                textoEliminar[0] = '\0';
                eliminarPlaceholder = false;
            }
            if (GuiTextBox((Rectangle){ 20, yOp1, 200, altoFila }, textoEliminar, sizeof(textoEliminar), eliminarEditMode)) {
                eliminarEditMode = !eliminarEditMode;
                if (eliminarEditMode) {
                    insertarEditMode = false;
                    buscarEditMode = false;
                }
            }
            if (!eliminarEditMode && textoEliminar[0] == '\0') {
                TextCopy(textoEliminar, "Eliminar nodo...");
                eliminarPlaceholder = true;
            }
            GuiButton((Rectangle){ 230, yOp1, 100, altoFila }, "Eliminar");

            // --- PANEL BUSQUEDA ---
            GuiGroupBox((Rectangle){ panelX, yBusqueda, panelAncho, altoBusqueda }, "Busqueda");

            float yBus0 = filaY(yBusqueda, 0, margenSup, altoFila, espacioFila);
            if (buscarEditMode && buscarPlaceholder) {
                textoBuscar[0] = '\0';
                buscarPlaceholder = false;
            }
            if (GuiTextBox((Rectangle){ 20, yBus0, 200, altoFila }, textoBuscar, sizeof(textoBuscar), buscarEditMode)) {
                buscarEditMode = !buscarEditMode;
                if (buscarEditMode) {
                    insertarEditMode = false;
                    eliminarEditMode = false;
                }
            }
            if (!buscarEditMode && textoBuscar[0] == '\0') {
                TextCopy(textoBuscar, "Buscar valor...");
                buscarPlaceholder = true;
            }
            GuiButton((Rectangle){ 230, yBus0, 100, altoFila }, "Buscar");

            float yBus1 = filaY(yBusqueda, 1, margenSup, altoFila, espacioFila);
            if (GuiRadioButton((Rectangle){ 20, yBus1 + 6, 20, 20 }, "Profundidad", busquedaProfundidad)) {
                busquedaProfundidad = true;
            }

            float yBus2 = filaY(yBusqueda, 2, margenSup, altoFila, espacioFila);
            if (GuiRadioButton((Rectangle){ 20, yBus2 + 6, 20, 20 }, "Anchura", !busquedaProfundidad)) {
                busquedaProfundidad = false;
            }

            // --- PANEL RECORRIDOS ---
            GuiGroupBox((Rectangle){ panelX, yRecorridos, panelAncho, altoRecorridos }, "Recorridos");

            float yRec0 = filaY(yRecorridos, 0, margenSup, altoFila, espacioFila);
            if (GuiRadioButton((Rectangle){ 20, yRec0 + 6, 20, 20 }, "Preorden", tipoRecorrido == 0)) {
                tipoRecorrido = 0;
            }

            float yRec1 = filaY(yRecorridos, 1, margenSup, altoFila, espacioFila);
            if (GuiRadioButton((Rectangle){ 20, yRec1 + 6, 20, 20 }, "Inorden", tipoRecorrido == 1)) {
                tipoRecorrido = 1;
            }

            float yRec2 = filaY(yRecorridos, 2, margenSup, altoFila, espacioFila);
            if (GuiRadioButton((Rectangle){ 20, yRec2 + 6, 20, 20 }, "Postorden", tipoRecorrido == 2)) {
                tipoRecorrido = 2;
            }

            GuiButton((Rectangle){ 230, yRec1, 100, altoFila }, "Recorrer");

            //Panel de informacion
            GuiGroupBox((Rectangle){ panelX, yInformacion, panelAncho, altoInformacion }, "Información");
            

            dibujarArbolGrafico(raiz, nullptr);
        EndDrawing();
    }
    liberar(raiz);
    CloseWindow();
    return ;
}

#endif // INTERFAZ_H
