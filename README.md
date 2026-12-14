## GUIA DE INSTALACION Y CONFIGURACION

A continuacion, se presenta la configuración del entorno de desarrollo y compilación en C++ para la construccion de una interfaz gráfica destinada a dibujar y animar estructuras de árbol binario.

## Arquitectura del entorno

- **Entorno de desarrollo:** Code::Blocks (Windows)
- **Entorno de compilación:** MSYS2 (`UCRT64`)
- **Librerías gráficas:** `raylib` y `raygui`

---

## Instalaciones Necesarias

* **Code::Blocks**

  ![alt text](images/CodeBlocks.png)

  **1.** [Descargar el instalador](https://sourceforge.net/projects/codeblocks/files/Binaries/25.03/Windows/codeblocks-25.03-setup.exe)

  **2.** Ejecutar el instalador e indique la carpeta de instalación que desee.
* **MSYS2**

  **1.** [Descargar el instalador](https://github.com/msys2/msys2-installer/releases/download/2026-11-20/msys2-x86_64-20261120.exe)

  **2.** Ejecutar el instalador e indique la carpeta de instalación que desee. La instalación de MSYS2 requiere Windows 10/11. Una vez terminada la instalacion, dar click en `Finish`

  ![alt text](images/MSYS2.png)

  **3.** Ahora MSYS2 está listo y se abrirá una terminal para el entorno `UCRT64`.

  **4.** En la terminal, ejecutar el siguiente comando:

  ```bash
  pacman -S mingw-w64-ucrt-x86_64-raylib mingw-w64-ucrt-x86_64-gcc
  ```

  ![alt text](images/Comando1.png)

  Esto servira para ejecutar y compilar los proyectos y archivos hechos en C++.
* **Raylib**

  **1.** Para la instalacion de `Raylib`, hay que abrir una terminal de `MSYS2`(En este caso se usara el entorno `UCRT64`).

  ![alt text](images/UCRT64.png)

  **2.** En la terminal, ejecutar el siguiente comando:

  ```bash
  pacman -S mingw-w64-ucrt-x86_64-raylib
  ```

  ![alt text](images/Comando2.png)

  Esto comenzara a descargar todas las librerias necesarias para el diseño grafico.
* **Raygui**

  **1.** [Descargar](https://github.com/raysan5/raygui/archive/refs/tags/5.0.zip) el archivo `.zip`

  **2.** Abrir el archivo descargado y buscar la carpeta `src`

  **3.** Dentro de la carpeta hay un solo archivo `raygui.h`. Copielo y peguelo en la carpeta `include`, que se encuentra dentro de la carpeta de instalacion de `MSYS2`.

  ![alt text](images/raygui.png)

---

## Configuracion de Code::Blocks

Al momento de crear la carpeta donde se ubicara el proyecto y poder hacer uso de las librerias `raylib.h` y `raygui.h`, es necesario realizar los siguientes pasos en Code::Blocks:

* Dirigirse a la pestaña `Project` y la opcion de `Build options`

* En la ventana actual, Seleccionar el nombre del proyecto, y el menu seleccionar `Linker settings`, y añadir en orden los siguiente: `raylib`, `opengl32`, `gdi32`, `winmm`. Seleccionar OK una vez realizado el proceso.

  ![alt text](images/buildoptions.png)

* En esa misma ventana, dirijase a la pestaña `Search Directories`:

  * En la seccion de `Compiler`, añadir la ubicacion de las librerias (`include`) que se instalaron en el entorno `UCRT64`
  * En la seccion de `Linker`, añadir la ubicacion de la carpeta `lib` que se instalaron en el entorno `UCRT64`
  
  <table>
    <tr>
      <td align="center">
        <img src="images/compiler.png" alt="Compiler" width="380" />
        <br />
        <sub>Compiler</sub>
      </td>
      <td align="center">
        <img src="images/linker.png" alt="Linker" width="380" />
        <br />
        <sub>Linker</sub>
      </td>
    </tr>
  </table>

* Ahora, hay que dirigirse en la pestaña `Settings` y la opcion de `Compiler`
* Estando ahi, dirigirse a la pestaña de `Toolchain Executables`, y colocar el compilador de `MSYS2` (entorno `UCRT64`), seleccionar OK una vez realizado el proceso.
  ![alt text](images/compilersettings.png)
        width="380" />
        <br />
        <sub>Linker</sub>
      </td>
    </tr>
  </table>

* Ahora, hay que dirigirse en la pestaña `Settings` y la opcion de `Compiler`
* Estando ahi, dirigirse a la pestaña de `Toolchain Executables`, y colocar el compilador de `MSYS2` (entorno `UCRT64`), seleccionar OK una vez realizado el proceso.
  ![alt text](images/compilersettings.png)

Una vez realizados todos los pasos anteriores, ya se puede compilar y ejecutar el proyecto sin problemas.

---
**Video de referencia:** [www.youtube.com/watch?v=YKd7KIlsvgI&amp;t=402s](https://www.youtube.com/watch?v=YKd7KIlsvgI&t=402s)
