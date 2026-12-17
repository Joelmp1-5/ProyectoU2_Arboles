#ifndef INTERFAZ_H
#define INTERFAZ_H

#include <raylib.h>
#include <raygui.h>
#include <cstdlib>
#include "Arbol.h"

#define ANCHO_VENTANA 1300
#define ALTO_VENTANA 600

bool DibujarRadioButton(Rectangle bounds, const char *text, bool active) {
    if (CheckCollisionPointRec(GetMousePosition(), bounds) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        active = true;
    }

    float radio = bounds.height / 2.0f;
    Vector2 centro = { bounds.x + radio, bounds.y + radio };

    DrawCircleLines((int)centro.x, (int)centro.y, radio, active ? DARKBLUE : GRAY);
    if (active) {
        DrawCircle((int)centro.x, (int)centro.y, radio * 0.55f, SKYBLUE);
    }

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

void dibujarRecuadroRecorrido(
    Nodo* nodos[],
    int total,
    int tipoRecorrido,
    int indiceActivo,
    bool animando,
    bool& visible,
    float anchoSidebar,
    float anchoPanelArbol,
    float& scrollX,
    bool& arrastrandoScroll,
    float& offsetArrastre
) {
    if (!visible) return;

    float margen = 20.0f;
    float altoCaja = 88.0f;
    Rectangle caja = {
        anchoSidebar + margen,
        (float)GetScreenHeight() - (altoCaja + 15.0f),
        anchoPanelArbol - (margen * 2.0f),
        altoCaja
    };

    // Fondo y borde del recuadro
    DrawRectangleRec(caja, Fade(SKYBLUE, 0.22f));
    DrawRectangleLinesEx(caja, 2.0f, DARKBLUE);

    const char* titulo = "Preorden (RID):";
    if (tipoRecorrido == 1) titulo = "Inorden (IRD):";
    else if (tipoRecorrido == 2) titulo = "Postorden (IDR):";

    DrawText(titulo, (int)caja.x + 15, (int)caja.y + 10, 18, DARKBLUE);

    // Boton para cerrar el recuadro cuando ya no se necesite
    if (GuiButton((Rectangle){ caja.x + caja.width - 32, caja.y + 8, 24, 24 }, "X")) {
        visible = false;
        arrastrandoScroll = false;
        return;
    }

    if (total == 0) {
        DrawText("El arbol esta vacio.", (int)caja.x + 15, (int)caja.y + 38, 18, DARKGRAY);
        return;
    }

    // Mientras anima, muestra hasta el nodo actual; al terminar, muestra todo el recorrido
    int cantidadAMostrar = animando ? (indiceActivo + 1) : total;
    if (cantidadAMostrar > total) cantidadAMostrar = total;

    float paddingX = 15.0f;
    Rectangle areaTexto = {
        caja.x + paddingX,
        caja.y + 34.0f,
        caja.width - (paddingX * 2.0f),
        32.0f
    };

    // Calcular ancho total del contenido a dibujar
    int anchoFlecha = MeasureText("->", 16);
    float anchoTotalContenido = 0.0f;
    for (int i = 0; i < cantidadAMostrar; i++) {
        const char* numTxt = TextFormat("%d", nodos[i]->valor);
        anchoTotalContenido += (float)MeasureText(numTxt, 20) + 6.0f;
        if (i < cantidadAMostrar - 1) {
            anchoTotalContenido += (float)anchoFlecha + 6.0f;
        }
    }
    anchoTotalContenido += 12.0f; // Margen final derecho

    float maxScroll = anchoTotalContenido - areaTexto.width;
    if (maxScroll < 0.0f) maxScroll = 0.0f;

    // Auto-scroll hacia la derecha mientras anima para seguir al nodo actual
    if (animando && maxScroll > 0.0f) {
        scrollX = maxScroll;
    }

    // Scroll con la rueda del raton si el cursor esta sobre el recuadro
    Vector2 mouse = GetMousePosition();
    if (maxScroll > 0.0f && CheckCollisionPointRec(mouse, caja)) {
        float wheel = GetMouseWheelMove();
        if (wheel != 0.0f) {
            scrollX -= wheel * 45.0f;
        }
    }

    // Limitar scrollX a los bounds validos
    if (scrollX < 0.0f) scrollX = 0.0f;
    if (scrollX > maxScroll) scrollX = maxScroll;

    // --- DIBUJO DEL TEXTO RECORTADO DENTRO DEL AREA ---
    BeginScissorMode((int)areaTexto.x, (int)areaTexto.y, (int)areaTexto.width, (int)areaTexto.height);

    int posX = (int)(areaTexto.x - scrollX);
    int posY = (int)(areaTexto.y + 4.0f);

    for (int i = 0; i < cantidadAMostrar; i++) {
        const char* numTxt = TextFormat("%d", nodos[i]->valor);
        int anchoNum = MeasureText(numTxt, 20);

        // Resaltar solo el nodo actual mientras la animacion sigue activa
        if (animando && i == indiceActivo) {
            DrawRectangle(posX - 4, posY - 2, anchoNum + 8, 24, GOLD);
            DrawRectangleLines(posX - 4, posY - 2, anchoNum + 8, 24, ORANGE);
        }

        DrawText(numTxt, posX, posY, 20, BLACK);
        posX += anchoNum + 6;

        if (i < cantidadAMostrar - 1) {
            DrawText("->", posX, posY + 2, 16, GRAY);
            posX += anchoFlecha + 6;
        }
    }

    EndScissorMode();

    // --- BARRA DE DESPLAZAMIENTO HORIZONTAL (SCROLLBAR) ---
    if (maxScroll > 0.0f) {
        Rectangle track = {
            caja.x + paddingX,
            caja.y + caja.height - 16.0f,
            caja.width - (paddingX * 2.0f),
            10.0f
        };

        float proporcion = areaTexto.width / anchoTotalContenido;
        float thumbW = track.width * proporcion;
        if (thumbW < 36.0f) thumbW = 36.0f;

        float rangoThumb = track.width - thumbW;
        float thumbX = track.x + (scrollX / maxScroll) * rangoThumb;
        Rectangle thumb = { thumbX, track.y, thumbW, track.height };

        // Interaccion con mouse para arrastrar o hacer clic en el carril
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            if (CheckCollisionPointRec(mouse, thumb)) {
                arrastrandoScroll = true;
                offsetArrastre = mouse.x - thumb.x;
            } else if (CheckCollisionPointRec(mouse, track)) {
                float nuevoThumbX = mouse.x - (thumbW * 0.5f);
                if (nuevoThumbX < track.x) nuevoThumbX = track.x;
                if (nuevoThumbX > track.x + rangoThumb) nuevoThumbX = track.x + rangoThumb;
                scrollX = ((nuevoThumbX - track.x) / rangoThumb) * maxScroll;
                arrastrandoScroll = true;
                offsetArrastre = thumbW * 0.5f;
            }
        }

        if (arrastrandoScroll) {
            if (IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {
                float nuevoThumbX = mouse.x - offsetArrastre;
                if (nuevoThumbX < track.x) nuevoThumbX = track.x;
                if (nuevoThumbX > track.x + rangoThumb) nuevoThumbX = track.x + rangoThumb;
                scrollX = ((nuevoThumbX - track.x) / rangoThumb) * maxScroll;
            } else {
                arrastrandoScroll = false;
            }
        }

        // Dibujo del carril y del thumb
        DrawRectangleRounded(track, 0.5f, 6, Fade(GRAY, 0.35f));
        Color colorThumb = (arrastrandoScroll || CheckCollisionPointRec(mouse, thumb)) ? DARKBLUE : Fade(BLUE, 0.75f);
        DrawRectangleRounded(thumb, 0.5f, 6, colorThumb);
    } else {
        arrastrandoScroll = false;
    }
}

void mostrarInterfaz() {
    char textoInsertar[95] = "Insertar nodo...";
    bool insertarEditMode = false;
    bool insertarPlaceholder = true;

    char textoEliminar[95] = "Eliminar nodo...";
    bool eliminarEditMode = false;
    bool eliminarPlaceholder = true;

    char textoBuscar[95] = "Buscar valor...";
    bool buscarEditMode = false;
    bool buscarPlaceholder = true;

    bool busqProfundidad = false;
    int tipoRecorrido = 0;

    Nodo* raiz = nullptr;
    char mensajeInfo[128] = "Listo.";

    // Estados para ventana emergente y animacion de eliminacion
    bool mostrarPopupEliminar = false;
    int valorAEliminar = 0;
    bool usarPredecesor = true; // true = mayor de los menores, false = menor de los mayores

    int faseAnimEliminar = 0;
    float timerAnimEliminar = 0.0f;
    Nodo* nodoObjetivoAnim = nullptr;
    Nodo* nodoReemplazoAnim = nullptr;

    // Estados para la animacion de busqueda
    Nodo* rutaBusqueda[256];
    int totalPasosBusqueda = 0;
    int pasoActualBusqueda = 0;
    float timerBusqueda = 0.0f;
    bool animandoBusqueda = false;
    bool busquedaEncontrada = false;
    bool mostrarTodosRojosBusqueda = false;
    int valorBuscado = 0;
    Nodo* nodoVisitandoAnim = nullptr;
    Nodo* nodoEncontradoAnim = nullptr;

    // Variables de estado para el recorrido, su recuadro y el scrollbar
    Nodo* nodosRecorrido[256];
    int totalRecorrido = 0;
    int tipoRecorridoMostrado = 0;
    bool mostrarRecuadro = false;
    bool animandoRecorrido = false;
    int indiceAnimRecorrido = 0;
    float timerRecorrido = 0.0f;
    float scrollRecorridoX = 0.0f;
    bool arrastrandoScrollRecorrido = false;
    float offsetArrastreScroll = 0.0f;

    // Parámetros de diseño de paneles
    float anchoSidebar = 350.0f;
    float panelX = 10.0f;
    float panelAncho = 330.0f;
    float margenSup = 22.0f;
    float margenInf = 12.0f;
    float altoFila = 32.0f;
    float espacioFila = 8.0f;
    float separacionPaneles = 14.0f;

    int filasOperaciones = 2; // Insertar, Eliminar
    int filasBusqueda = 3;    // Caja+botón, Profundidad, Anchura
    int filasRecorridos = 3;  // Preorden, Inorden, Postorden
    int filasInformacion = 1; // Mensajes / recorridos

    InitWindow(ANCHO_VENTANA, ALTO_VENTANA, "Arbol Binario");
    SetTargetFPS(60);
    GuiSetStyle(DEFAULT, TEXT_SIZE, 15);

    int fondoOriginal = GuiGetStyle(DEFAULT, BACKGROUND_COLOR);
    int bordeOriginal = GuiGetStyle(DEFAULT, BORDER_COLOR_NORMAL);
    int lineaOriginal = GuiGetStyle(DEFAULT, LINE_COLOR);

    while (!WindowShouldClose()) {
        float yOperaciones = 10.0f;
        float altoOperaciones = calcularAltoPanel(filasOperaciones, margenSup, margenInf, altoFila, espacioFila);

        float yBusqueda = yOperaciones + altoOperaciones + separacionPaneles;
        float altoBusqueda = calcularAltoPanel(filasBusqueda, margenSup, margenInf, altoFila, espacioFila);

        float yRecorridos = yBusqueda + altoBusqueda + separacionPaneles;
        float altoRecorridos = calcularAltoPanel(filasRecorridos, margenSup, margenInf, altoFila, espacioFila);

        float yInformacion = yRecorridos + altoRecorridos + separacionPaneles;
        float altoInformacion = calcularAltoPanel(filasInformacion, margenSup, margenInf, altoFila, espacioFila);

        // Centro exacto del segundo panel (panel derecho)
        float anchoPanelArbol = GetScreenWidth() - anchoSidebar;
        float centroArbolX = anchoSidebar + anchoPanelArbol * 0.5f;

        int h = altura(raiz);
        float sepY = (h > 4) ? 68.0f : 85.0f;

        float altoDisponibleArbol = GetScreenHeight() - 105.0f;

        float inicioArbolY = (altoDisponibleArbol * 0.45f) - (h * sepY * 0.5f);
        if (inicioArbolY < 45.0f) inicioArbolY = 45.0f;

        float sepXInicial = 0.0f;
        if (h > 0) {
            float radioMaxArbol = (anchoPanelArbol * 0.5f) - 40.0f;
            float factorSuma = 2.0f - (1.0f / (float)(1 << (h - 1)));
            float sepMaximaSegura = radioMaxArbol / factorSuma;

            float espacioMinHojas = 58.0f;
            float sepIdeal = espacioMinHojas * (float)(1 << (h - 1));

            sepXInicial = (sepIdeal < sepMaximaSegura) ? sepIdeal : sepMaximaSegura;
        }

        // --- ACTUALIZACION DE ANIMACION DE ELIMINACION ---
        if (faseAnimEliminar > 0) {
            timerAnimEliminar -= GetFrameTime();

            if (faseAnimEliminar == 1 && timerAnimEliminar <= 0.0f) {
                if (nodoObjetivoAnim != nullptr &&
                    nodoObjetivoAnim->izquierdo != nullptr &&
                    nodoObjetivoAnim->derecho != nullptr) {

                    nodoReemplazoAnim = usarPredecesor
                        ? obtenerPredecesor(nodoObjetivoAnim)
                        : obtenerSucesor(nodoObjetivoAnim);

                    TextCopy(mensajeInfo, usarPredecesor
                        ? TextFormat("Reemplazo (Predecesor): %d", nodoReemplazoAnim->valor)
                        : TextFormat("Reemplazo (Sucesor): %d", nodoReemplazoAnim->valor));

                    faseAnimEliminar = 2;
                    timerAnimEliminar = 0.85f;
                } else {
                    raiz = eliminar(raiz, valorAEliminar, true);
                    TextCopy(mensajeInfo, TextFormat("Eliminado: %d", valorAEliminar));
                    faseAnimEliminar = 0;
                    nodoObjetivoAnim = nullptr;
                    nodoReemplazoAnim = nullptr;
                }
            } else if (faseAnimEliminar == 2 && timerAnimEliminar <= 0.0f) {
                raiz = eliminar(raiz, valorAEliminar, usarPredecesor);
                TextCopy(mensajeInfo, TextFormat("Eliminado %d (%s)",
                    valorAEliminar, usarPredecesor ? "Predecesor" : "Sucesor"));

                faseAnimEliminar = 0;
                nodoObjetivoAnim = nullptr;
                nodoReemplazoAnim = nullptr;
            }
        }

        // --- ACTUALIZACION DE ANIMACION DE BUSQUEDA ---
        if (animandoBusqueda) {
            timerBusqueda -= GetFrameTime();

            if (timerBusqueda <= 0.0f) {
                pasoActualBusqueda++;

                if (pasoActualBusqueda < totalPasosBusqueda) {
                    nodoVisitandoAnim = rutaBusqueda[pasoActualBusqueda];
                    TextCopy(mensajeInfo, TextFormat("%s: evaluando %d",
                        busqProfundidad ? "DFS" : "BFS", nodoVisitandoAnim->valor));
                    timerBusqueda = 0.50f;
                } else {
                    animandoBusqueda = false;
                    nodoVisitandoAnim = nullptr;

                    if (busquedaEncontrada && totalPasosBusqueda > 0) {
                        nodoEncontradoAnim = rutaBusqueda[totalPasosBusqueda - 1];
                        nodoEncontradoAnim->escala = 0.2f;
                        nodoEncontradoAnim->dibujarPop = true;
                        mostrarTodosRojosBusqueda = false;
                        TextCopy(mensajeInfo, TextFormat("Encontrado %d (%d pasos)",
                            valorBuscado, totalPasosBusqueda));
                    } else {
                        nodoEncontradoAnim = nullptr;
                        mostrarTodosRojosBusqueda = true;
                        TextCopy(mensajeInfo, TextFormat("%d no existe (%d pasos)",
                            valorBuscado, totalPasosBusqueda));
                    }
                }
            }
        }

        // --- ACTUALIZACION DE ANIMACION DEL RECORRIDO (SIN BUCLE) ---
        Nodo* nodoResaltadoRecorrido = nullptr;
        if (mostrarRecuadro && animandoRecorrido && totalRecorrido > 0) {
            timerRecorrido += GetFrameTime();
            if (timerRecorrido >= 0.65f) { // Avanza de nodo cada 0.65 segundos
                timerRecorrido = 0.0f;
                indiceAnimRecorrido++;
                if (indiceAnimRecorrido >= totalRecorrido) {
                    animandoRecorrido = false; // Termina la animacion sin repetir
                    TextCopy(mensajeInfo, "Recorrido finalizado");
                }
            }
            if (animandoRecorrido) {
                nodoResaltadoRecorrido = nodosRecorrido[indiceAnimRecorrido];
            }
        }

        animacionArbol(raiz, centroArbolX, inicioArbolY, sepXInicial, sepY);

        BeginDrawing();
            ClearBackground(RAYWHITE);

            // --- PANELES CONTENEDORES SIN TITULO Y CON BORDE GRIS ---
            int colorBordeGris = ColorToInt(LIGHTGRAY);
            GuiSetStyle(DEFAULT, BORDER_COLOR_NORMAL, colorBordeGris);
            GuiSetStyle(DEFAULT, LINE_COLOR, colorBordeGris);

            GuiSetStyle(DEFAULT, BACKGROUND_COLOR, ColorToInt(Fade(LIGHTGRAY, 0.2f)));
            GuiPanel((Rectangle){ 0, 0, anchoSidebar, (float)GetScreenHeight() }, nullptr);

            GuiSetStyle(DEFAULT, BACKGROUND_COLOR, ColorToInt(RAYWHITE));
            GuiPanel((Rectangle){ anchoSidebar, 0, anchoPanelArbol, (float)GetScreenHeight() }, nullptr);

            GuiSetStyle(DEFAULT, BACKGROUND_COLOR, fondoOriginal);
            GuiSetStyle(DEFAULT, BORDER_COLOR_NORMAL, bordeOriginal);
            GuiSetStyle(DEFAULT, LINE_COLOR, lineaOriginal);

            // Bloquear controles laterales mientras hay ventana emergente o animacion activa
            if (mostrarPopupEliminar || faseAnimEliminar > 0 || animandoBusqueda || animandoRecorrido) GuiLock();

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
                    nodoEncontradoAnim = nullptr;
                    mostrarTodosRojosBusqueda = false;
                    mostrarRecuadro = false; // Ocultar recorrido anterior si cambia el arbol
                    animandoRecorrido = false;
                    arrastrandoScrollRecorrido = false;
                    totalPasosBusqueda = 0;
                    pasoActualBusqueda = 0;
                    int numero = atoi(textoInsertar);
                    raiz = insertar(raiz, numero);
                    TextCopy(mensajeInfo, TextFormat("Insertado: %d", numero));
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
            if (GuiButton((Rectangle){ 230, yOp1, 100, altoFila }, "Eliminar")) {
                if (!eliminarPlaceholder && textoEliminar[0] != '\0') {
                    nodoEncontradoAnim = nullptr;
                    mostrarTodosRojosBusqueda = false;
                    mostrarRecuadro = false; // Ocultar recorrido anterior si cambia el arbol
                    animandoRecorrido = false;
                    arrastrandoScrollRecorrido = false;
                    totalPasosBusqueda = 0;
                    pasoActualBusqueda = 0;
                    int numero = atoi(textoEliminar);
                    Nodo* objetivo = buscarNodo(raiz, numero);

                    if (objetivo == nullptr) {
                        TextCopy(mensajeInfo, TextFormat("Nodo %d no encontrado", numero));
                    } else {
                        valorAEliminar = numero;
                        nodoObjetivoAnim = objetivo;

                        if (objetivo->izquierdo != nullptr && objetivo->derecho != nullptr) {
                            mostrarPopupEliminar = true;
                            TextCopy(mensajeInfo, TextFormat("Nodo %d tiene 2 hijos", numero));
                        } else {
                            faseAnimEliminar = 1;
                            timerAnimEliminar = 0.65f;
                            TextCopy(mensajeInfo, TextFormat("Eliminando nodo %d...", numero));
                        }
                    }

                    textoEliminar[0] = '\0';
                    eliminarPlaceholder = true;
                    TextCopy(textoEliminar, "Eliminar nodo...");
                }
            }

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

            if (GuiButton((Rectangle){ 230, yBus0, 100, altoFila }, "Buscar")) {
                if (!buscarPlaceholder && textoBuscar[0] != '\0') {
                    if (raiz == nullptr) {
                        TextCopy(mensajeInfo, "El arbol esta vacio");
                    } else {
                        valorBuscado = atoi(textoBuscar);
                        totalPasosBusqueda = 0;
                        pasoActualBusqueda = 0;
                        busquedaEncontrada = false;
                        mostrarTodosRojosBusqueda = false;
                        mostrarRecuadro = false; // Ocultar recorrido si inicia busqueda
                        animandoRecorrido = false;
                        arrastrandoScrollRecorrido = false;
                        nodoVisitandoAnim = nullptr;
                        nodoEncontradoAnim = nullptr;

                        if (busqProfundidad) {
                            busquedaProfundidad(raiz, valorBuscado, rutaBusqueda, totalPasosBusqueda, 256, busquedaEncontrada);
                        } else {
                            busquedaAnchura(raiz, valorBuscado, rutaBusqueda, totalPasosBusqueda, 256, busquedaEncontrada);
                        }

                        if (totalPasosBusqueda > 0) {
                            animandoBusqueda = true;
                            nodoVisitandoAnim = rutaBusqueda[0];
                            timerBusqueda = 0.50f;
                            TextCopy(mensajeInfo, TextFormat("%s: evaluando %d",
                                busqProfundidad ? "DFS" : "BFS", nodoVisitandoAnim->valor));
                        }
                    }
                    textoBuscar[0] = '\0';
                    buscarPlaceholder = true;
                    TextCopy(textoBuscar, "Buscar valor...");
                }
            }

            float yBus1 = filaY(yBusqueda, 1, margenSup, altoFila, espacioFila);
            if (DibujarRadioButton((Rectangle){ 20, yBus1 + 6, 20, 20 }, "Profundidad", busqProfundidad)) {
                busqProfundidad = true;
            }

            float yBus2 = filaY(yBusqueda, 2, margenSup, altoFila, espacioFila);
            if (DibujarRadioButton((Rectangle){ 20, yBus2 + 6, 20, 20 }, "Anchura", !busqProfundidad)) {
                busqProfundidad = false;
            }

            // --- PANEL RECORRIDOS ---
            GuiGroupBox((Rectangle){ panelX, yRecorridos, panelAncho, altoRecorridos }, "Recorridos");

            float yRec0 = filaY(yRecorridos, 0, margenSup, altoFila, espacioFila);
            if (DibujarRadioButton((Rectangle){ 20, yRec0 + 6, 20, 20 }, "Preorden", tipoRecorrido == 0)) {
                tipoRecorrido = 0;
            }

            float yRec1 = filaY(yRecorridos, 1, margenSup, altoFila, espacioFila);
            if (DibujarRadioButton((Rectangle){ 20, yRec1 + 6, 20, 20 }, "Inorden", tipoRecorrido == 1)) {
                tipoRecorrido = 1;
            }

            float yRec2 = filaY(yRecorridos, 2, margenSup, altoFila, espacioFila);
            if (DibujarRadioButton((Rectangle){ 20, yRec2 + 6, 20, 20 }, "Postorden", tipoRecorrido == 2)) {
                tipoRecorrido = 2;
            }

            if (GuiButton((Rectangle){ 230, yRec1, 100, altoFila }, "Recorrer")) {
                // Limpiar resaltados previos de busqueda/eliminacion
                nodoEncontradoAnim = nullptr;
                mostrarTodosRojosBusqueda = false;
                totalPasosBusqueda = 0;
                pasoActualBusqueda = 0;

                totalRecorrido = 0;
                tipoRecorridoMostrado = tipoRecorrido;
                scrollRecorridoX = 0.0f;
                arrastrandoScrollRecorrido = false;

                if (tipoRecorrido == 0) {
                    preorden(raiz, nodosRecorrido, totalRecorrido, 256);
                    TextCopy(mensajeInfo, "Mostrando Preorden (RID)");
                } else if (tipoRecorrido == 1) {
                    inorden(raiz, nodosRecorrido, totalRecorrido, 256);
                    TextCopy(mensajeInfo, "Mostrando Inorden (IRD)");
                } else if (tipoRecorrido == 2) {
                    postorden(raiz, nodosRecorrido, totalRecorrido, 256);
                    TextCopy(mensajeInfo, "Mostrando Postorden (IDR)");
                }
                indiceAnimRecorrido = 0;
                timerRecorrido = 0.0f;
                mostrarRecuadro = true;
                animandoRecorrido = (totalRecorrido > 0);
            }

            // --- PANEL DE INFORMACION ---
            GuiGroupBox((Rectangle){ panelX, yInformacion, panelAncho, altoInformacion }, "Informacion");
            float yInfo0 = filaY(yInformacion, 0, margenSup, altoFila, espacioFila);
            GuiLabel((Rectangle){ 20, yInfo0, 310, altoFila }, mensajeInfo);

            GuiUnlock();

            // --- DIBUJO DEL ARBOL EN EL SEGUNDO PANEL ---
            Nodo* nodoAmarillo = animandoBusqueda
                ? nodoVisitandoAnim
                : (animandoRecorrido ? nodoResaltadoRecorrido : nodoReemplazoAnim);

            Nodo** listaRojos = nullptr;
            int cantRojos = 0;

            if (animandoBusqueda) {
                listaRojos = rutaBusqueda;
                cantRojos = pasoActualBusqueda; // Todos los ya evaluados antes del actual quedan en rojo
            } else if (mostrarTodosRojosBusqueda) {
                listaRojos = rutaBusqueda;
                cantRojos = totalPasosBusqueda; // Todos los nodos visitados en rojo si no se encontro
            }

            dibujarArbolGrafico(raiz, nodoAmarillo, nodoObjetivoAnim, nodoEncontradoAnim, listaRojos, cantRojos);

            // --- RECUADRO INFERIOR DE RECORRIDOS CON SCROLL ---
            dibujarRecuadroRecorrido(
                nodosRecorrido,
                totalRecorrido,
                tipoRecorridoMostrado,
                indiceAnimRecorrido,
                animandoRecorrido,
                mostrarRecuadro,
                anchoSidebar,
                anchoPanelArbol,
                scrollRecorridoX,
                arrastrandoScrollRecorrido,
                offsetArrastreScroll
            );

            // --- VENTANA EMERGENTE PARA NODO CON 2 HIJOS ---
            if (mostrarPopupEliminar && nodoObjetivoAnim != nullptr) {
                DrawRectangle((int)anchoSidebar, 0, (int)anchoPanelArbol, GetScreenHeight(), Fade(BLACK, 0.25f));

                float winW = 380.0f;
                float winH = 185.0f;
                float winX = centroArbolX - winW * 0.5f;
                float winY = (GetScreenHeight() * 0.5f) - winH * 0.5f;

                Nodo* pred = obtenerPredecesor(nodoObjetivoAnim);
                Nodo* suc = obtenerSucesor(nodoObjetivoAnim);

                char tituloPopup[96];
                TextCopy(tituloPopup, TextFormat("Eliminar nodo %d (2 hijos)", valorAEliminar));
                if (GuiWindowBox((Rectangle){ winX, winY, winW, winH }, tituloPopup)) {
                    mostrarPopupEliminar = false;
                    nodoObjetivoAnim = nullptr;
                    TextCopy(mensajeInfo, "Eliminacion cancelada");
                }

                GuiLabel((Rectangle){ winX + 18, winY + 34, winW - 36, 24 }, "Elige el metodo de reemplazo:");

                char textoPred[96];
                TextCopy(textoPred, TextFormat("Mayor de los menores (Predecesor: %d)", pred ? pred->valor : 0));
                if (GuiButton((Rectangle){ winX + 18, winY + 66, winW - 36, 36 }, textoPred)) {
                    usarPredecesor = true;
                    mostrarPopupEliminar = false;
                    faseAnimEliminar = 1;
                    timerAnimEliminar = 0.70f;
                    TextCopy(mensajeInfo, "Animando eliminacion por Predecesor...");
                }

                char textoSuc[96];
                TextCopy(textoSuc, TextFormat("Menor de los mayores (Sucesor: %d)", suc ? suc->valor : 0));
                if (GuiButton((Rectangle){ winX + 18, winY + 112, winW - 36, 36 }, textoSuc)) {
                    usarPredecesor = false;
                    mostrarPopupEliminar = false;
                    faseAnimEliminar = 1;
                    timerAnimEliminar = 0.70f;
                    TextCopy(mensajeInfo, "Animando eliminacion por Sucesor...");
                }
            }

        EndDrawing();
    }

    liberar(raiz);
    CloseWindow();
}

#endif // INTERFAZ_H
