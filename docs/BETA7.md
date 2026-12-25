# Marea Wii 1.0 Beta 7 · Movimiento por PAN

![Diseño para el futuro canal](banner7.png)

El iPhone controla **Marea**, no el menú de Wii. La sesión directa utiliza Bluetooth PAN y Safari, sin PC, ESP32, Wi-Fi, Internet ni aplicación adicional durante el uso. Preparar la SD y, opcionalmente, HTTPS es un paso aparte. No se ha confirmado la combinación Beta 7 + Wii física + iPhone.

## Inicio y comprobaciones

1. Conserva la SD y las versiones anteriores. Extrae el ZIP en la raíz. Abre `apps/marea-pan-beta7/boot.dol` desde Homebrew Channel. `apps/marea-acceso7/boot.dol` es un acceso experimental independiente que comprueba el tamaño y SHA-256 del primero. No mezcles compilaciones.
2. En Ajustes → Bluetooth selecciona Marea PAN. Usa el PIN de la TV si se solicita. En Safari escribe la URL completa de la TV. El código de seis cifras cambia en cada inicio. No lo publiques. HTTP sirve para el táctil; no cifra la sesión.
3. Sigue la guía de tres pasos. Puedes repetirla desde Ajustes. Apunta a la estrella con el dedo y pulsa A. B reinicia. HOME abre **el selector propio**. Cancela con B; confirmar con + durante 1,5 s termina PAN y requiere otro mando para continuar. RESET sale de Marea.
4. Para movimiento, sigue la [guía HTTPS](../README.md#movimiento-en-safari). El asistente `Preparar-HTTPS7.py` comprueba que `root.cer`, si existe, corresponde al servidor antes de mostrar su huella. No instala perfiles. No recupera una raíz perdida. Si caduca, retira la confianza anterior y prepara una configuración nueva en otra SD; no restaures semillas consumidas.
5. Activa Giroscopio en Ajustes, pulsa Movimiento y permite el acceso. Espera un segundo sin mover el teléfono y pulsa Centrar. Prueba los tres ejes y el control vertical invertido. Si falla la calibración, repite en reposo. Tocar el panel desactiva sensores. Para Nunchuk y Clásico, prueba la zona muerta y Precisión: reduce la respuesta cerca del centro sin recortar el extremo.
6. Comprueba que al ocultar Safari se liberan los botones y se apagan los sensores. Al volver, reactiva Movimiento. Si se reinicia la consola, abre la URL nueva. Las preferencias se guardan por origen (HTTP y HTTPS separados).

## ¿Por qué no continúa en el menú original?

- [Broadway](https://wiibrew.org/wiki/Hardware/Broadway) ejecuta el DOL PowerPC. En `pan/wii.c` el bucle atiende USB OH1, BTstack y lwIP. `pan/pan.c` sirve HTTP(S) y convierte los mensajes. Al salir se solicita el apagado HCI y se cierra USB. Aunque se omitiera ese cierre, el siguiente título sustituye el programa que procesa los paquetes.
- [IOS](https://wiibrew.org/wiki/IOS) se ejecuta en [Starlet](https://wiibrew.org/wiki/Hardware/Starlet) y proporciona servicios al título. [libogc](https://github.com/devkitPro/libogc/blob/master/libogc/wiilaunch.c) solicita un cambio de título o un retorno al menú; no crea un proceso residente para Marea. El título puede requerir otra versión de IOS. Un forwarder solo cambia la forma de iniciar el DOL.
- Safari envía peticiones web sobre PAN, no se anuncia como un [Wiimote Bluetooth HID](https://wiibrew.org/wiki/Wiimote). Hacen falta tanto un receptor de PAN independiente del título como un dispositivo virtual que responda a configuración, estado, modos de informe, IR y extensiones. Generar bytes locales no establece esa conexión.
- [Fakemote](https://github.com/xerpi/fakemote) muestra una solución de virtualización en cIOS para mandos **USB**. No mantiene este servidor PAN ni resuelve la gestión simultánea del adaptador Bluetooth por dos consumidores. Antes de considerar otra arquitectura habría que demostrar en emulación la coexistencia del transporte, el mando y las recargas de IOS. No se modificó IOS, cIOS, boot2 ni System Menu. No hay una ruta demostrada con solo el DOL y Safari para controlar el menú o los juegos comerciales.
- El [adaptador de BTstack 1.6.2](https://github.com/bluekitchen/btstack/blob/v1.6.2/platform/lwip/bnep_lwip.c) mantiene `btstack_netif` y `bnep_cid` globales. Marea tiene un estado de entrada y un selector. Cuatro pestañas compartirían estado; no son cuatro mandos. Se mantiene un jugador hasta disponer de enlaces independientes, asignación de clientes y pruebas de desconexión por jugador.

## Qué procesa la Beta 7

`pan/input.h` admite 5 u 8 campos históricos y 14 con sensores. Tras botones, puntero, dos sticks y perfil llegan beta/gamma/alpha en grados/s (±2000) y aceleración con gravedad en centésimas de g (±400). `999/999/999` significa aceleración ausente. Los ejes de giro ausentes se codifican a cero. El navegador omite el bloque tras 200 ms sin eventos, al pausar o al abrir ajustes. El servidor rechaza sufijos incompletos y valores fuera de rango.

El informe 0x33 local usa 26 unidades por g o una postura nominal sin medición. Los dos puntos IR simulados conservan 192 unidades de separación y cubren más campo. No hay cámara óptica. Los seis bytes de [MotionPlus](https://wiibrew.org/wiki/Wiimote/Extension_Controllers/Wii_Motion_Plus) visibles en TV usan centro 8192 y escalas aproximadas lenta/rápida. No hay negociación de extensión ni equivalencia de ejes verificada. El puente externo de Beta 4 es otro proyecto de prueba.

La TV programa redibujado cada 33 ms en etapa de datos frente a 100 ms antes. En reposo táctil, después de cinco segundos, el navegador consulta cada 200 ms en vez de 100. La primera pulsación solicita envío inmediato y solo se permite una petición en vuelo. No son mediciones de latencia ni autonomía. Para comparar betas registra RTT, respuestas/s y retardo dedo–TV por vídeo en condiciones iguales.

## Canal y validación

`python tools/channel_textures.py` con Pillow convierte el icono de 128×48 y el banner de 608×228 a TPL RGBA8 en `dist/channel7/` y reconstruye los píxeles para compararlos. Son recursos gráficos, **no** un [opening.bnr](https://wiibrew.org/wiki/Opening.bnr). Faltan el diseño BRLYT, empaquetado y validación del banner, metadatos del título y arranque desde el menú emulado. Un [banner inválido](https://wiibrew.org/wiki/Brick/Banner_brick) puede impedir el inicio del menú. No hay WAD ni se propone instalar nada en consola.

El test de Unicorn cubre la última copia PowerPC, BSS y salto, no la lectura de SD. La prueba Dolphin de la rama experimental arranca únicamente el DOL principal en un usuario temporal y busca texto de la aplicación en pantalla. No prueba un WAD, la transferencia completa, PAN, HTTPS en Wii ni Safari físico. Consulta [PROGRESO](../PROGRESO.md) para los resultados de esta compilación.
