# Marea 1.1.0 Alpha 1 · Prueba de WPAD en Homebrew

**El control acaba al salir de Marea.** El objetivo de esta prueba es comprobar si una aplicación propia puede leer el mando de Safari mediante las funciones de libogc que usan las aplicaciones de Wii. El canal 0 de esta prueba existe en la memoria del DOL. La Wii conserva su propia asignación de jugadores.

## Prueba en la consola

1. Con la Wii apagada, copia `apps/marea-wpad-alpha1/` del [ZIP experimental](https://github.com/L14dev/marea-wii/releases/download/pan-1.1.0-alpha1/Marea-WPAD-1.1.0-alpha1-SD.zip) a `SD:/apps/`. Conserva las dos carpetas de la estable y `SD:/marea-private/`. El acceso SD de la 1.0.1 sigue abriendo la estable. Si ya usas HTTPS, conserva el perfil del iPhone.
2. Abre **Marea PAN 1.1.0-alpha1** directamente desde Homebrew Channel. `WPAD TEST PASS` indica que pasó la prueba interna con muestras simuladas antes de iniciar la radio. Si aparece `WPAD TEST ERROR`, apunta solo el número y pulsa RESET en la consola.
3. Conecta **Marea PAN** desde Ajustes → Bluetooth del iPhone y abre el QR nuevo en Safari. Usa el perfil Wiimote y el control táctil para la primera prueba. La etiqueta **WPAD local** aparece con las respuestas del mando. No compartas fotos del QR, PIN ni dirección de sesión.
4. Mueve el dedo por el centro y las esquinas. En la TV, `WPAD LOCAL` muestra los botones en hexadecimal y `IR` las coordenadas de 0 a 1000. X aumenta hacia la derecha e Y hacia abajo. `Filtro` muestra el puntero suavizado de libogc; puede tardar varias muestras tras un salto. Prueba A (`0008`) sobre la estrella y B (`0004`) para reiniciar. HOME (`0080`) abre el selector propio; pulsa B para cerrarlo.
5. Deja de enviar datos durante más de un segundo, por ejemplo bloqueando el móvil. Vuelve a Safari y comprueba que no quedan botones pulsados. Si el iPhone cortó PAN, reconecta Bluetooth. Con HTTPS puedes repetir las pruebas con **Movimiento** y **Centrar**.
6. Pulsa RESET para salir. Para retirar la prueba basta con borrar `SD:/apps/marea-wpad-alpha1/` con la consola apagada. No hay WAD ni instalador de sistema.

## Qué procesa la Wii

`Safari → PAN de BTstack → lwIP HTTP(S) → parse_input → mando virtual → wiiuse → WPAD → tablero y selector de Marea`

- [Transporte local](../pan/wpad/transport.c): se compila con el código de [libogc 3.2.1](https://github.com/devkitPro/libogc/tree/959871c08ed80d1a63b258bc207218623ea1b0e5/wiiuse). Un arranque propio crea las estructuras en RAM y asigna el único mando simulado al canal 0. `wiiuse_accept` y `wiiuse_handshake` realizan la negociación a través de callbacks locales. Se conservan el analizador, la cola y los lectores públicos. Se excluyen `WPAD_Init`, el emparejamiento real, el guardado de mandos, el control de la barra física y el retardo del botón de encendido.
- [Protocolo](../pan/wpad/peer.h): responde a LED, estado, lectura de siete bytes de calibración, configuración de la cámara virtual, selección de informes y confirmaciones. Solo acepta las operaciones necesarias para este mando básico. El puntero usa dos puntos sintéticos en el informe `0x33`. El móvil ya calculó el desplazamiento; la pose de la cámara es fija para evitar aplicar dos veces el giro. Los perfiles de pantalla adicionales no representan extensiones físicas conectadas a WPAD.
- [Consumidor](../pan/wpad/reader.c): `WPAD_Probe`, `WPAD_ScanPads`, `WPAD_Data`, `WPAD_ButtonsDown/Up/Held` y `WPAD_IR` leen la entrada. El tablero usa el centro IR sin suavizar para registrar toques breves. La prueba también mide el filtro de libogc, cuyo radio es de ocho píxeles de cámara. Tras más de 750 ms sin muestras se cierra el enlace local y se vacían los botones. El siguiente paquete negocia de nuevo.
- [Compilación](../pan/wpad/build.sh): el adaptador se enlaza por separado. Se descartan secciones sin uso y se comprueban los símbolos y dependencias que permanecen. Las llamadas a la configuración de posición y sensibilidad usan constantes. En la copia de compilación de `io.c` se inicializa el octavo byte de calibración, que libogc consulta aunque solicita siete. Se mantiene la excepción de enlace de `wiiuse/license_libogc.txt`.

## Alcance de las pruebas

El flujo [Marea PAN HTTPS](../.github/workflows/https.yml) compila dos variantes en `experimental/system-1.1`. La variante WPAD usa `MAREA_WPAD=1`, `MAREA_TLS=1` y el código de libogc fijado en `pan/ogc-src/`. La estable conserva su acceso SD. El paquete experimental solo incluye la aplicación y sus licencias.

| Código de arranque | Qué se comprueba en el DOL |
| --- | --- |
| 1–2 | Inicialización privada, ausencia inicial de mando, negociación y primera lectura. |
| 3–6 | A pulsado, sostenido y soltado; los 11 botones y sus transiciones. |
| 7–8 | Centro y cuatro esquinas: dos puntos IR, posición inmediata y posición filtrada. |
| 9–13 | Tiempo de espera con B pulsado, desconexión, reconexión sin teclas retenidas, ausencia de segundo mando y cierre. |
| 14 | Llamadas simuladas al manejador de URL de lwIP: rechazo de coordenadas inválidas, recoger una estrella, reiniciar y abrir y cerrar HOME. |

Dolphin ejecuta el DOL PowerPC y verifica el resultado por reconocimiento de texto y la presencia de un QR válido. No se publican pantallas de sesión. La simulación de solicitudes entra por el manejador de URL sin transmitir por Bluetooth. L14dev confirmó el funcionamiento general de la Alpha 1 en su Wii. No se han confirmado individualmente los resultados de cada prueba en hardware ni el control al cambiar de título.

## Qué impide el control del menú original

1. El adaptador Bluetooth interno está detrás de [OH1](https://wiibrew.org/wiki//dev/usb/oh1). En Marea, el bucle de [Broadway](../pan/wii.c) atiende ese adaptador, BTstack, la red, el servidor y WPAD. [IOS](https://wiibrew.org/wiki/IOS) presta servicios de dispositivo desde Starlet. No se ha identificado una interfaz de IOS de fábrica para alojar este servidor PAN y presentar sus informes como otro Wiimote.
2. [El lanzador](../pan/launcher.c) llama a [WII_ReturnToMenu o WII_LaunchTitle](https://github.com/devkitPro/libogc/blob/959871c08ed80d1a63b258bc207218623ea1b0e5/libogc/wiilaunch.c#L246-L348). [ES_LaunchTitle](https://github.com/devkitPro/libogc/blob/959871c08ed80d1a63b258bc207218623ea1b0e5/libogc/es.c#L219-L275) solicita el arranque de otro título. El nuevo ejecutable toma el lugar de Marea. Incluso dejando encendido el adaptador se perdería el código que atiende los paquetes. `ES_LaunchTitleBackground` usa la misma operación ES; libogc lo emplea para [recargar IOS](https://github.com/devkitPro/libogc/blob/959871c08ed80d1a63b258bc207218623ea1b0e5/libogc/ios.c#L252-L291). No ofrece un segundo proceso de aplicación en Broadway.
3. [Apple documenta PAN y HID](https://support.apple.com/en-us/102842) como perfiles distintos. La página de Safari envía solicitudes de red. No se ha encontrado una API web para que el teléfono anuncie un mando Bluetooth clásico con el protocolo de Wii al cerrar Marea.

Para demostrar la persistencia habría que recibir una pulsación **nueva**, posterior al cambio de título, y su liberación en el destino sin volver a iniciar Marea. También habría que comprobar la coexistencia con el mando físico y las recargas de IOS. El menú original y cada juego requieren pruebas independientes. No se ha instalado ni modificado IOS, cIOS, boot2 ni System Menu.
