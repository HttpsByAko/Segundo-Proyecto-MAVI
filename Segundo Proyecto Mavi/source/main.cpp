#ifndef NDEBUG
#include <vld.h> // Visual Leak Detector, útil en modo Debug para detectar fugas de memoria
#endif

#include "raylib.h"

int main(void)
{
    // Ventana y Titulo
    int ancho_ventana = 1024;
    int alto_ventana = 768;
    InitWindow(ancho_ventana, alto_ventana, "La esfera viajera");
    int contador_rebotes = 0; //lo anoto aca

    //FPS
    SetTargetFPS(60);

    //Colores
    Color fondo = { 15, 15, 15};
    Color texto = WHITE;
    Color panel = { 200, 200, 200, 125 };


    //colores de la esfera
    Color color1 = { 255, 0, 0, 125 };
    Color color2 = { 255, 127.5, 0, 125 };
    Color color3 = { 255, 255, 0, 125 };
    //cambiador de colores de la esfera
    Color colorines[3] = { color1, color2, color3 };
    int indice_color = 0;
    Color clor_esfera = colorines[indice_color];


    // Variables de la esfera
    Vector2 posicion = { 512, 384 }; 
    Vector2 velocidad = { 75, 75 };
    bool rebotando = false;
    float radio = 75;     


    //Ventana
    while (!WindowShouldClose())
    {
        float delta = GetFrameTime(); //dejo esto por aca

        //Tocar Space cambia el bool Rebotando
        if (IsKeyPressed(KEY_SPACE))
        {
            rebotando = !rebotando;
        }

        //Ifs de movimiento

        if (rebotando)
        {
            posicion.x += velocidad.x * delta;
            posicion.y += velocidad.y * delta;

            //rebote horizontal
            if (posicion.x + radio >= ancho_ventana || posicion.x - radio <= 0)
            {
                velocidad.x *= -1;
                contador_rebotes++;

                // Cambiar color
                indice_color = (indice_color + 1) % 3;
                clor_esfera = colorines[indice_color];
            }

            //rebote vertical
            if (posicion.y + radio >= alto_ventana || posicion.y - radio <= 0)
            {
                velocidad.y *= -1;
                contador_rebotes++;

                // Cambiar color
                indice_color = (indice_color + 1) % 3;
                clor_esfera = colorines[indice_color];
            }
        }

        BeginDrawing();
        ClearBackground(fondo);

        // Circulo
        DrawCircleV(posicion, radio, clor_esfera );

        //Panel de Datoss
        //DrawRectangle();
        DrawRectangle(20, 27, 240, 75, panel);
          DrawText("Resolucion: 1024 x 786", 25, 30, 20, texto);
          DrawText(TextFormat("Rebotes: %d", contador_rebotes), 25, 55, 20, texto);
          DrawText(TextFormat("Posicion: (%.1f, %.1f)", posicion.x, posicion.y), 25, 80, 20, texto);

        EndDrawing();
    }

    // Cerramos la ventana y liberamos recursos
    CloseWindow();

    return 0;
}

