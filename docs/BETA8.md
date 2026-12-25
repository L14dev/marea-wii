# Beta 8 · Primera compilación experimental

El [artefacto Marea-PAN-10-beta8](https://github.com/L14dev/marea-wii/actions/runs/51777087966) incluye el ZIP de SD y una copia del DOL principal. GitHub puede exigir iniciar sesión para descargar artefactos. El ZIP que se extrae en la raíz de la SD es **`Marea-PAN-1.0-beta.8-SD.zip`**, no el contenedor de Actions. Su SHA-256 es `2f8ab88b1daffa804305fbd6b32f538f7cd90eebe6fedeb620dbd641c8c806a9`.

## Conexión

1. Abre `apps/marea-pan-beta8/boot.dol` en Homebrew Channel. El acceso opcional `apps/marea-acceso8/boot.dol` comprueba únicamente el ejecutable de esta compilación. Las rutas de Beta 7 no se sustituyen.
2. Conecta el iPhone a **Marea PAN** en Ajustes → Bluetooth. El QR **no empareja** el dispositivo ni instala certificados.
3. Escanea el QR de la TV con la cámara del iPhone y abre la URL en Safari. Si no aparece o no se lee, usa la dirección completa de la TV. El QR contiene el código de sesión: no compartas fotos. Se oculta cuando empiezan a llegar controles. Tras reiniciar Marea utiliza el nuevo código.
4. Prueba el puntero y A. El primer indicador del móvil corresponde al jugador local. HOME abre el selector de Marea; B cancela. Al salir de Marea se pierde el control. RESET sale de la aplicación.
5. HTTP permite el táctil. Para sensores puedes conservar la configuración privada vigente o seguir la [guía de HTTPS](../README.md#movimiento-en-safari) sustituyendo el nombre del script por `Preparar-HTTPS8.py`. No ignores advertencias de Safari ni compartas `marea-private`.

## Alcance técnico

`pan/virtual_remote.h` procesa localmente solicitudes de estado, LED, bit de vibración, IR y selección de modo. Genera respuestas 0x20 y 0x22 y permite leer botones (0x30), botones con aceleración (0x31) o con aceleración e IR (0x33). Marea usa 0x33 y envía el estado de LED al navegador. El estado se reinicia tras 750 ms sin muestras o al cerrarse BNEP. El bit de vibración no activa por sí solo un motor y el byte de batería no representa una medición. No hay comunicación HID con otros títulos ni un segundo jugador.

`pan/session_qr.h` dibuja el QR en el framebuffer de la Wii. El flujo `https.yml` descarga y verifica por SHA-256 los dos archivos C y H de [Nayuki v1.8.0](https://github.com/nayuki/QR-Code-generator/tree/v1.8.0/c) en `pan/qr/` antes de compilar. Su licencia MIT se incluye en el paquete. La generación de cada QR se realiza en la consola.

## Evidencia de pruebas

- Compilados el DOL y el acceso SD con devkitPPC. Verificados los nueve archivos del ZIP, la coincidencia del DOL y la rutina de transferencia en Unicorn.
- Pruebas C de configuración, respuestas, desconexión y reconexión. ZXing leyó las dos direcciones de prueba HTTP y HTTPS en imágenes generadas por el código de dibujo.
- Dolphin arrancó el DOL principal; OCR reconoció texto de Marea y ZBar detectó una URL PAN de seis cifras en el QR de la captura. No se guardó la captura como artefacto público.
- Chrome con respuestas simuladas, Node, TLS en Linux y serie simulada no prueban una sesión real de Safari. No se verificó en hardware el escaneo, PAN, la SD ni el control. No hay WAD ni cambios en IOS, cIOS, boot2 o System Menu. Siguen vigentes los [límites de arquitectura](BETA7.md).
