#define RAYGUI_IMPLEMENTATION
#include <raylib.h>
#include <raygui.h>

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

int main() {
    const int anchoVentana = 1000;
    const int altoVentana = 600;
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
    
    InitWindow(anchoVentana, altoVentana, "Arbol Binario");
    SetTargetFPS(60);
    GuiSetStyle(DEFAULT, TEXT_SIZE, 15);
    
    // Propiedades del cuadro y su valor
    float posX = 100.0f;
    float posY = 250.0f;
    float tamano = 100.0f;
    int numero = 42;
    int tamanoFuente = 32;
    bool mostrarCuadro = false;

    while (!WindowShouldClose()) {
        // 2. Calcular coordenadas centradas para el n�mero
        const char* textoNumero = TextFormat("%d", numero);
        int anchoTexto = MeasureText(textoNumero, tamanoFuente);

        int textoX = (int)(posX + (tamano - anchoTexto) / 2.0f);
        int textoY = (int)(posY + (tamano - tamanoFuente) / 2.0f);

        // 3. Dibujar
        BeginDrawing();
            ClearBackground(RAYWHITE);
            DrawRectangle(0, 0, GetScreenWidth() - 650, GetScreenHeight(), Fade(LIGHTGRAY, 0.3f));
            DrawLine(GetScreenWidth() - 650, 0, GetScreenWidth() - 650, GetScreenHeight(), Fade(LIGHTGRAY, 0.6f));
            GuiGroupBox((Rectangle){10, 10, 330, 105 }, "Operaciones");
            // Si el usuario entra a editar y aún está el mensaje guía, lo limpiamos
            if (insertarEditMode && insertarPlaceholder) {
                textoInsertar[0] = '\0';
                insertarPlaceholder = false;
            }

            if (GuiTextBox((Rectangle){20, 30, 200, 32 }, textoInsertar, sizeof(textoInsertar), insertarEditMode)) {
                insertarEditMode = !insertarEditMode;
            }

            // Si sale de editar y dejó el campo vacío, volvemos a mostrar el mensaje guía
            if (!insertarEditMode && textoInsertar[0] == '\0') {
                TextCopy(textoInsertar, "Insertar nodo...");
                insertarPlaceholder = true;
            }

            if(GuiButton((Rectangle){230, 30, 100, 32 }, "Insertar")){
                //Dibujar el cuadro y el número debajo el grupo de recorridos
                mostrarCuadro = true;
                if (!insertarPlaceholder && textoInsertar[0] != '\0') {
                    numero = atoi(textoInsertar);
                }
            }

            //Para eliminar nodo
            if (eliminarEditMode && eliminarPlaceholder) {
                textoEliminar[0] = '\0';
                eliminarPlaceholder = false;
            }

            if (GuiTextBox((Rectangle){20, 70, 200, 32 }, textoEliminar, sizeof(textoEliminar), eliminarEditMode)) {
                eliminarEditMode = !eliminarEditMode;
            }

            // Si sale de editar y dejó el campo vacío, volvemos a mostrar el mensaje guía
            if (!eliminarEditMode && textoEliminar[0] == '\0') {
                TextCopy(textoEliminar, "Eliminar nodo...");
                eliminarPlaceholder = true;
            }

            GuiButton((Rectangle){230, 70, 100, 32 }, "Eliminar");

            GuiGroupBox((Rectangle){10, 130, 330, 120 }, "Busqueda");
            if(buscarEditMode && buscarPlaceholder) {
                textoBuscar[0] = '\0';
                buscarPlaceholder = false;
            }

            if (GuiTextBox((Rectangle){20, 150, 200, 32 }, textoBuscar, sizeof(textoBuscar), buscarEditMode)) {
                buscarEditMode = !buscarEditMode;
            }

            // Si sale de editar y dejó el campo vacío, volvemos a mostrar el mensaje guía
            if (!buscarEditMode && textoBuscar[0] == '\0') {
                TextCopy(textoBuscar, "Buscar valor...");
                buscarPlaceholder = true;
            }

            GuiButton((Rectangle){230, 150, 100, 32 }, "Buscar");

            if(GuiRadioButton((Rectangle){20, 190, 20, 20}, "Profundidad", busquedaProfundidad)) {
                busquedaProfundidad = true;
            }
            if(GuiRadioButton((Rectangle){20, 220, 20, 20}, "Anchura", !busquedaProfundidad)) {
                busquedaProfundidad = false;
            }

            GuiGroupBox((Rectangle){10, 260, 330, 120 }, "Recorridos");
            if(GuiRadioButton((Rectangle){20, 280, 20, 20}, "Preorden", tipoRecorrido == 0)) {
                tipoRecorrido = 0;
            }
            if(GuiRadioButton((Rectangle){20, 310, 20, 20}, "Inorden", tipoRecorrido == 1)) {
                tipoRecorrido = 1;
            }
            if(GuiRadioButton((Rectangle){20, 340, 20, 20}, "Postorden", tipoRecorrido == 2)) {
                tipoRecorrido = 2;
            }
            GuiButton((Rectangle){230, 305, 100, 32 }, "Recorrer");

            if (mostrarCuadro) {
                const char* textoMostrar = TextFormat("%d", numero);
                int anchoTexto = MeasureText(textoMostrar, tamanoFuente);
                int textoX = (int)(posX + (tamano - anchoTexto) / 2.0f);
                int textoY = (int)(posY + (tamano - tamanoFuente) / 2.0f);

                DrawRectangle((int)posX, (int)posY, (int)tamano, (int)tamano, SKYBLUE);
                DrawRectangleLines((int)posX, (int)posY, (int)tamano, (int)tamano, DARKBLUE);
                DrawText(textoMostrar, textoX, textoY, tamanoFuente, BLACK);
            }
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
