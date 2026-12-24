# Marea PAN 1.0 Beta 3 · HTTPS y movimiento

La Beta 3 se instala en `apps/marea-pan-beta3`. Conserva las aplicaciones anteriores y comparte la configuración HTTPS de la Beta 2. El ZIP público no contiene claves ni certificados personales.

## Instalación

1. Extrae el ZIP en la raíz de la SD. Si ya tienes la configuración de la Beta 2 y su certificado de confianza sigue vigente en el iPhone, puedes pasar al paso 4.
2. En una SD nueva, abre una terminal en la raíz de la tarjeta y ejecuta `python Preparar-HTTPS.py` con Python 3 y cryptography 42 o posterior. Si falta el paquete, instálalo en el PC con `python -m pip install "cryptography>=42"`. El asistente también comprueba claves existentes y repone los datos aleatorios cuando se han agotado. Si detecta una configuración incompleta, detiene la preparación.
3. Transfiere únicamente `marea-private/root.cer` al iPhone por un canal de confianza. Comprueba la huella SHA-256 que muestra el asistente antes de instalar el perfil y [activar la confianza según Apple](https://support.apple.com/es-es/102390). No instales raíces de terceros. Retira el perfil al terminar las pruebas. No compartas la carpeta privada ni restaures sus archivos de un solo uso. El certificado del servidor dura 90 días. Si caduca, usa una SD nueva para crear un conjunto nuevo y sustituye el perfil.
4. Abre Marea PAN 1.0-beta.3 desde Homebrew Channel. Conecta el iPhone por Bluetooth PAN y abre la dirección HTTPS de la televisión. Si Safari avisa de un error de certificado, revisa la fecha, la IP y el perfil. Puedes usar HTTP para el mando táctil.

## Prueba de movimiento y conexión

- En Ajustes selecciona Giroscopio experimental. Pulsa Movimiento, acepta los permisos, mantén el teléfono quieto un segundo y pulsa Centrar. El mando estima la deriva de los dos ejes a partir de las últimas muestras en reposo. Si falta información, solo recentra.
- Comprueba que se mueve el puntero de la televisión. Los Hz indican eventos del sensor, los FPS estiman la frecuencia de animación de Safari y el RTT mide la ida y vuelta de cada petición. No equivalen al retardo visual de la Wii.
- Al perder la conexión, el mando descarta la cola y reintenta entre 250 ms y 4 s después de cada fallo. El primer envío de recuperación suelta los botones. Si se desconectó Bluetooth, vuelve a enlazarlo en Ajustes. Si la Wii reinició la sesión, abre la URL nueva de la televisión.
- La Beta 3 elimina una segunda comprobación del temporizador que podía saltarse envíos. Faltan mediciones comparativas en consola.

Pruebas automatizadas de movimiento simulado, reconexión, preparación de certificados y TLS en Linux. Pendiente comprobar HTTPS, movimiento y rendimiento en Wii e iPhone físicos. El mando funciona dentro de Marea.
