# Marea PAN 1.0 Beta 4

## Elige el paquete

- **Marea-PAN-1.0-beta.4-SD.zip** incluye la aplicación Homebrew de Wii. El móvil controla Marea mientras está abierta. Al salir, la Wii apaga la conexión PAN. El DOL por sí solo no controla el menú original.
- **Marea-Bridge-1.0-beta.4.zip** es un prototipo independiente para intentar controlar el menú original. Necesita un PC con Bluetooth PAN y un ESP32 original con Bluetooth Classic conectado por USB. El menú permanece abierto durante la prueba. No se instala nada en la Wii.

Ambos binarios se compilaron. Las pruebas de sensores y del puerto serie son simuladas. El emparejamiento, el puntero IR, los juegos, MotionPlus y la latencia en consola están pendientes de pruebas físicas. No compres hardware contando con compatibilidad confirmada.

## Aplicación Homebrew

Extrae el ZIP de SD en la raíz de la tarjeta y abre Marea PAN 1.0-beta.4 en Homebrew Channel. Se instala en `apps/marea-pan-beta4`. Conserva la carpeta privada vigente de la Beta 2 o 3. Para preparar HTTPS en una tarjeta nueva, ejecuta `python Preparar-HTTPS.py` desde la raíz con Python y cryptography 42 o posterior. Sigue la [guía de certificados](https://github.com/L14dev/marea-wii/blob/beta/https/docs/BETA3.md). La versión HTTP permite el control táctil.

En Ajustes elige Wiimote, Nunchuk o Clásico. Configura la zona muerta de los sticks e intercambia A y B si quieres. El perfil clásico añade dos sticks, cruceta y botones X, Y, ZL, ZR, L y R. La aplicación muestra los ejes y la máscara de botones en la televisión. Los gatillos táctiles tienen dos estados. La batería y vibración dependen del navegador. La beta admite un móvil.

## Puente experimental para el menú

Ruta de entrada: Safari → red PAN del PC → USB serie → ESP32 → Bluetooth Classic → Wii. El PC mantiene el mando abierto sin depender de un proceso en la consola. Se usa [WiimoteAnything](https://github.com/MaxLiebe/wiimote-anything/tree/df4d71c3afdd30b3e125a5280e04ba83bdfd022a) para los informes de botones, extensiones y dos puntos IR sintéticos. Consulta también el [protocolo del Wiimote](https://wiibrew.org/wiki/Wiimote).

1. Usa una placa ESP32 original, por ejemplo WROOM-32. No sirven S2, S3, C3 ni otras placas sin Bluetooth Classic. La carga del sketch sustituye la aplicación de la placa. Usa una placa de pruebas.
2. En Arduino IDE instala el núcleo ESP32 de Espressif 2.0.17 y la [biblioteca fijada para esta compilación](https://github.com/MaxLiebe/wiimote-anything/archive/df4d71c3afdd30b3e125a5280e04ba83bdfd022a.zip). Selecciona ESP32 Dev Module y el puerto USB correcto. Abre y carga `bridge/MareaBridge/MareaBridge.ino`. Cierra el monitor serie. La carpeta firmware contiene los binarios de referencia de Actions, no una imagen combinada para grabar en la dirección cero.
3. Conecta el PC y el móvil por una red Bluetooth PAN privada que permita llegar al PC. Necesitas la IPv4 de esa interfaz en el PC. No uses la IP de la Wii. Si el móvil no puede acceder a esa interfaz, el puente no recibirá controles. No expongas el puerto 8765 a Internet.
4. Desde la raíz del ZIP descomprimido ejecuta `python -m pip install pyserial` y luego `python bridge/menu.py 172.20.10.2 COM4`. Sustituye la IP y el puerto por los de tu equipo. En Linux el puerto puede ser /dev/ttyUSB0. La consola del PC imprime una URL privada que cambia al reiniciar. No la compartas. HTTP transmite los controles sin cifrar.
5. Con el menú original abierto, reinicia el ESP32 con EN si hace falta y pulsa brevemente el botón rojo SYNC de la Wii durante los siguientes 20 segundos. Es un emparejamiento normal. No mantengas SYNC pulsado. Abre en Safari la URL del PC y comprueba el estado. «ESP32 · Sin Wii» indica que el enlace con la consola sigue pendiente.
6. Prueba primero Wiimote y el panel táctil. Comprueba el sentido del puntero, A, B y HOME. Si el cursor se invierte o queda fuera de pantalla, detén la prueba. Conserva un mando real disponible. Al dejar de recibir tramas durante 400 ms el firmware libera botones y oculta los puntos IR. Cierra el servidor con Ctrl+C y desconecta la placa para terminar.

### HTTPS opcional del PC

Los certificados de la SD corresponden a otra IP. En un directorio privado instala `python -m pip install "cryptography>=42"` y ejecuta `python bridge/prepare_https.py 172.20.10.2` con la IP real del PC. Guarda la huella y comparte exclusivamente el root.cer generado con tu propio iPhone. Comprueba la huella y sigue la [guía de confianza de Apple](https://support.apple.com/es-es/102390). Retira el perfil después del ensayo. La clave queda local sin cifrar y el certificado dura 90 días. El asistente no sobrescribe claves.

Añade las opciones --tls que imprime el asistente al comando de menu.py y abre la URL HTTPS sin alertas. En Ajustes selecciona Giroscopio experimental y pulsa Movimiento. El perfil MotionPlus solo aparece en el puente externo. Transmite las velocidades angulares del móvil como prueba. Falta validar ejes, escalas y activación en software compatible.
