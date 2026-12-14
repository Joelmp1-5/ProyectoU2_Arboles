A continuacion, se presenta la configuración del entorno de desarrollo y compilación en C++ para la construccion de una interfaz gráfica destinada a dibujar y animar estructuras de árbol binario. 

 
## Arquitectura del entorno
- **Entorno de desarrollo:** Code::Blocks (Windows)
- **Entorno de compilación:** MSYS2 (`UCRT64`)
- **Librerías gráficas:** `raylib` y `raygui`
---
## Instalaciones Necesarias
* **MSYS2**
   
  **1.** [Descargar el instalador](https://github.com/msys2/msys2-installer/releases/download/2026-11-20/msys2-x86_64-20261120.exe)
  
  **2.** Ejecutar el instalador e indique la carpeta de instalación que desee. La instalación de MSYS2 requiere Windows 10/11. Una vez terminada la instalacion, dar click en `Finish`
  ![alt text](images/image.png)

  **3.** Ahora MSYS2 está listo y se abrirá una terminal para el entorno UCRT64.
  ![alt text](image.png)

  **4.** En la terminal, ejecutar el siguiente comando:
  ```bash
  pacman -S mingw-w64-ucrt-x86_64-raylib mingw-w64-ucrt-x86_64-gcc
  ```