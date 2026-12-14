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

* **Raylib + Raygui**
  
  **1.** Para la instalacion de `Raylib`, hay que abrir una terminal de `MSYS2`(En este caso se usara el entorno `UCRT64`).
  ![alt text](images/UCRT64.png)

  **2.** En la terminal, ejecutar el siguiente comando:
  ```bash
  pacman -S mingw-w64-ucrt-x86_64-raylib
  ```
  ![alt text](images/Comando2.png)
  Esto comenzara a descargar todas las librerias necesarias para el diseño grafico.
  