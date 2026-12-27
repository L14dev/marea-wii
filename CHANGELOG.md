# Cambios

## [1.1.0 Alpha 1 · 27 de diciembre de 2026](https://github.com/L14dev/marea-wii/releases/tag/pan-1.1.0-alpha1)

- [WPAD local](docs/WPAD-1.1.md) con libogc 3.2.1 y enlace virtual en memoria. El tablero y el selector leen botones y puntero a través de la biblioteca. La sesión termina al cambiar de título.
- Prueba al arrancar: calibración, 11 botones, centro y esquinas, pérdida de datos y reconexión, interacción con el manejador de URL. `WPAD TEST PASS` indica éxito con datos simulados. Pendiente de confirmación con Wii e iPhone.
- Paquete independiente en `apps/marea-wpad-alpha1/`. La última estable sigue siendo 1.0.1. [Compilación de ambas variantes y Dolphin](https://github.com/L14dev/marea-wii/actions/runs/52124744479).

## [1.0.1 · 27 de diciembre de 2026](https://github.com/L14dev/marea-wii/releases/tag/pan-1.0.1)

- Ajuste del giro según [WebKit para iOS](https://github.com/WebKit/WebKit/blob/main/Source/WebCore/platform/ios/DeviceMotionClientIOS.mm) y [orden de RotationRate](https://github.com/WebKit/WebKit/blob/main/Source/WebCore/dom/DeviceMotionData.h). Detección automática con selección manual, compensación de posición, inversión individual y ajuste de ejes. Un toque de cruceta mueve una casilla.
- HOME de Marea: navegación vertical, stick e inclinación con retorno al centro. La confirmación sigue requiriendo A y mantener +. El indicador de enlace local no asigna un jugador de Wii. Permanecen los límites del menú original y del control de mandos físicos.
- [Actions 52116890990](https://github.com/L14dev/marea-wii/actions/runs/52116890990) desde `80ffc25`. Pruebas simuladas de ejes y navegación, Chrome en tres tamaños, compilación, arranque y QR en Dolphin. Adjuntos públicos comparados con los de Actions. Pendiente la prueba física de 1.0.1.

## [1.0.0 estable](https://github.com/L14dev/marea-wii/releases/tag/pan-1.0.0)

- [Actions 51846056641](https://github.com/L14dev/marea-wii/actions/runs/51846056641), `0c16704`. Rutas SD independientes, versión visible corregida y pruebas del estado de reintento. Arranque y lectura del QR en Dolphin, no PAN ni acceso SD completo. Chrome con respuestas simuladas.
- L14dev confirmó el funcionamiento general de las Betas 1 a 7 en Wii real. Beta 8, Gamma y 1.0.0 quedan pendientes de prueba física. Un jugador dentro de Marea, sin WAD ni control tras cambiar de título.

## [1.0 Gamma 1](https://github.com/L14dev/marea-wii/releases/tag/pan-1.0-gamma.1)

- [Actions 51787448354](https://github.com/L14dev/marea-wii/actions/runs/51787448354), `0acc587`. Diagnóstico, reintento manual, límite periódico opcional de 30 Hz y QR tras tres segundos sin controles. Sin mediciones de batería.

## 1.0 Beta 8 · 25 de diciembre de 2026

- Tablero gráfico con actualización por casillas, 12 configuraciones locales y botones A/B compactos o a la izquierda.

- QR local en la pantalla de espera, con selección de HTTP o HTTPS. Sin servicios externos al usar el mando.
- Estado del mando local, modos de informe 0x30/31/33, indicadores de jugador y reinicio al cerrarse el enlace. Un solo jugador, sin control del menú original.
- Paquete SD y asistente independientes de Beta 7. [Pruebas y limitaciones](docs/BETA8.md).

## 1.0 Beta 7 · 25 de diciembre de 2026

- Sensores de tres ejes por PAN, calibración con comprobación de estabilidad, inversión vertical y puntero IR simulado de mayor recorrido. Informes locales 0x33 y MotionPlus, sin HID de sistema.
- Precisión en sticks y separación de X/Y respecto de 1/2. Guía inicial, transición de diálogos y tonos por acción. Redibujado de TV más frecuente y consultas en reposo más espaciadas. Sin mediciones físicas.
- Directorios SD y asistente independientes; verificación del emisor HTTPS cuando se conserva la raíz. Icono y banner propios con conversión TPL. No incluye WAD.
- [Detalles y límites](docs/BETA7.md). Se mantiene el cierre de PAN al salir de Marea.

## 1.0 Betas 1 a 6 · 24 de diciembre de 2026

- [Beta 6](docs/BETA6.md): carrusel táctil, temas, preferencias y acceso SD ligado al DOL.
- [Beta 5](docs/BETA5.md): selector y confirmación, botones e IR locales.
- [Beta 4](docs/BETA4.md): Clásico y puente externo experimental PC/ESP32.
- [Beta 3](docs/BETA3.md): calibración, reconexión y preparación de la SD.
- [Beta 2](docs/SAFARI-BLUETOOTH-PAN.md): HTTPS opcional desde la Wii.
- [Beta 1](docs/BETA.md): transiciones con coordenadas y HTTP persistente.

## 0.6 browser y 0.5-dev · 23 y 24 de diciembre de 2026

- Publicación de 0.5-dev y pruebas de Safari en 0.6. El propietario confirmó el táctil en Wii con 0.5-dev, no con Beta 7.

## 0.5-dev — 22 de diciembre de 2026

- Recuperación de fuentes y correcciones de la construcción estable en pan/.
- Planificación web a 60 Hz, una petición en vuelo y movimientos pendientes sustituidos.
- RTT observado y frecuencia de respuestas; sensibilidad guardada.
- Comprobación de permisos de orientación y movimiento.
- Fuente de compañero iOS experimental con CoreMotion y recentrado.
- Workflow independiente y validación de artefactos previa al ZIP.
- Sin binarios 0.5, pruebas en consola, WAD ni publicación todavía.

## 0.4 — estable

Bluetooth PAN, controles táctiles y conexión estable probados por el propietario en Wii original. Archivos originales y receta conservados.
