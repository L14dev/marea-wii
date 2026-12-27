# Marea 1.1.0 Alpha 2 · Canales y catálogo GX

**El iPhone controla el menú de Marea.** Puedes ver los canales instalados, solicitar que se abra uno y consultar la biblioteca de Wii y GameCube. El catálogo es de solo lectura. Esta aplicación independiente no inicia juegos ni controla la interfaz de USB Loader GX instalada. Al salir al menú original de Wii o a un canal, el teléfono pierde el control. Si solo tienes el iPhone, cancela cualquier aviso de salida con B.

## Actualizar la SD

1. Apaga la Wii. Copia únicamente `apps/marea-menu-alpha2/` del ZIP a `SD:/apps/`. Comprueba que existe `SD:/apps/marea-menu-alpha2/boot.dol`. Conserva la estable, la Alpha 1, tu carpeta de USB Loader GX y `SD:/marea-private/`. Si tienes HTTPS preparado, conserva el perfil del iPhone. No hay que instalar un WAD ni regenerar certificados.
2. Conecta el disco antes de arrancar. Abre **Marea PAN 1.1.0-alpha2** en Homebrew Channel. La lectura de la biblioteca se realiza una vez, antes de iniciar Bluetooth. `WPAD TEST PASS` indica que se superó una autoprueba con entradas simuladas. Si aparece `WPAD TEST ERROR`, anota solo el número y pulsa RESET.
3. En el iPhone, abre Ajustes → Bluetooth → **Marea PAN**. Usa el PIN de la TV si lo pide. Escanea el QR actual y abre Safari. Mantén privados el PIN, la dirección de sesión y el QR. El control táctil funciona por HTTP. La inclinación requiere HTTPS de confianza y permiso para usar los sensores.
4. Toca **Catálogo GX** y pulsa **A**. Elige una fila y pulsa **A** para ver la ficha, su ID y el origen. **B** vuelve un nivel, **HOME** vuelve al principio. Prueba también la cruceta. **−/+** cambian de página. Con **Inclinación** activada, pulsa **Centrar**, inclina hacia un lado y vuelve al centro antes del paso siguiente.
5. Para comprobar el aviso de salida sin salir, elige **Menú Wii**, pulsa **A** y después **B**. Solo si dispones de otro mando, mantén **+** durante 1,5 segundos en el aviso para solicitar el cambio de título. Una interrupción de más de 300 ms entre muestras cancela la pulsación larga. Tras más de 750 ms sin datos se restablece el menú y se espera una entrada sin botones.
6. Pulsa RESET en la Wii para volver a Homebrew. Para retirar la prueba, apaga la consola y borra únicamente `SD:/apps/marea-menu-alpha2/`.

## Qué aparece en la biblioteca

- Marea busca `apps/usbloader_gx/cache/WII.cache` y `apps/usbloader_gx/cache/GAMECUBE.cache` en `sd:` y `usb:` si libfat los ha montado. Se admite el formato 1282 utilizado por USB Loader GX r1283. Solo se leen identificadores y títulos; se ignoran las rutas internas. **Cache GX** indica que el título figura en esa lista, aunque el disco ya no esté conectado.
- También se reconocen nombres como `wbfs/Título [ID1234]/ID1234.wbfs`, `wbfs/ID1234.wbfs` y `games/Título [ID1234]/game.iso`. **SD** o **USB** indica que se encontró un archivo con ese nombre. Marea no comprueba su contenido. Los ID deben tener seis letras mayúsculas o cifras. Se agrupan duplicados por plataforma e ID.
- Si la lista está vacía, revisa los nombres y las rutas predeterminadas, el formato FAT y la conexión del disco. Reinicia Marea después de hacer cambios. El lector no monta particiones WBFS ni NTFS. Las rutas personalizadas de GX no se importan. El límite es de 2048 títulos, 2048 registros leídos por caché y 4096 entradas examinadas por carpeta. Se simplifican los caracteres fuera de ASCII para la fuente de TV.

La lectura de la biblioteca no modifica los juegos ni las cachés. Igual que en la Alpha 1, HTTPS consume las semillas de un solo uso de `marea-private`. Al confirmar la salida, las funciones normales de lanzamiento de libogc pueden actualizar los indicadores de arranque de la consola.

## Alcance técnico

La pantalla del iPhone muestra la selección que devuelve la Wii. Los toques viajan como coordenadas y botón 1 por el WPAD local de Marea. El selector de canales conserva la confirmación de salida y excluye los accesos de GX con códigos UNEO y ULNR. El catálogo nunca se usa como destino de arranque. No se instalan ni parchean IOS, cIOS, boot2 o System Menu.

La navegación de la lista adapta a C las ramas `LISTMODE` de `GuiScrollbar` de Dimok, con su aviso de licencia en `LICENSE-GX-scroll.txt`. Es una adaptación independiente y no oficial. La prueba de desarrollo descarga [USB Loader GX r1283](https://github.com/wiidev/usbloadergx/tree/e25c4f3501ed957b7db73f79c51fdf00715ab2e2) y compila por separado `UpdatePads`, `GuiTrigger` y tres métodos de `GuiScrollbar` con el WPAD local, geometría de prueba y entradas simuladas. Ese DOL de laboratorio omite el arranque y el cargador de GX, carece de BTstack y se excluye del ZIP.

El [arranque habitual de GX](https://github.com/wiidev/usbloadergx/blob/e25c4f3501ed957b7db73f79c51fdf00715ab2e2/source/StartUpProcess.cpp) incluye operaciones sobre IOS y posibles recargas. El menú original de Wii sustituye el ejecutable que mantiene PAN y sirve la página. Los detalles de ese límite están en [WPAD 1.1](https://github.com/L14dev/marea-wii/blob/main/docs/WPAD-1.1.md). La lectura del almacenamiento real, el enlace iPhone–Wii y el cambio de título con esta alpha requieren pruebas en consola.
