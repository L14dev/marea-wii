# Marea PAN 1.0 beta 2 · HTTPS en Wii

Esta beta experimental incluye un servidor HTTPS directo en el puerto 443 y mantiene HTTP en el 80 para control táctil. Usa Bluetooth PAN local. La prueba en PC con Mbed TLS y OpenSSL comprueba la negociación TLS 1.2, la identidad de 192.168.7.1 y el intercambio HTTP. Quedan por probar la pila de red en la Wii y los sensores de un iPhone físico.

## Preparación privada

1. Extrae el ZIP público en la raíz de la SD. El ejecutable queda en `apps/marea-pan-https/boot.dol`.
2. En un PC con Python 3 y el paquete `cryptography`, ejecuta `python tools/provision_tls.py` desde la rama `beta/https`, en un directorio privado. El script crea `marea-private` y muestra la huella SHA-256 de la raíz. No sobrescribe configuraciones anteriores.
3. Reserva `root.cer` para el iPhone. Traslada la carpeta `marea-private` con `key.der`, `server.der` y los 128 archivos `rNNN.bin` a la raíz de la SD. La tarjeta debe permitir escritura. Protege la clave y la tarjeta. No compartas ni restaures copias de estos archivos. Cada inicialización del generador de Mbed TLS consume datos aleatorios de un solo uso generados en el PC. Sin ellos no arranca TLS.
4. Si decides confiar en esta raíz privada, transfiere únicamente `root.cer` al iPhone por un canal de confianza. Verifica su huella antes de instalar el perfil y [activar la confianza según Apple](https://support.apple.com/es-es/102390). No instales certificados de desconocidos. La raíz privada de firma se descarta al terminar el script. Retira el perfil después del ensayo. El certificado del servidor dura 90 días. Al caducar o agotarse los archivos, genera otro conjunto y reemplaza el perfil.

## Ensayo en consola

1. Abre Marea PAN 1.0-beta.2 desde Homebrew Channel. Empareja el iPhone por Bluetooth PAN y abre la URL HTTPS completa de la televisión. La URL indica que se cargó la configuración. Solo Safari confirma la conexión. Si aparece una alerta de certificado, detente y revisa la confianza, el reloj y la IP.
2. Comprueba el control táctil y las respuestas de la Wii. En Ajustes elige Giroscopio experimental, vuelve al mando y pulsa Movimiento. Safari [requiere interacción para pedir acceso](https://developer.mozilla.org/en-US/docs/Web/API/DeviceMotionEvent/requestPermission_static).
3. Acepta el permiso, pulsa Centrar y mueve el teléfono. Verifica los Hz del sensor, el puntero de la televisión, el botón A y la agitación. Repite con Orientación. El indicador de Hz cuenta eventos recibidos en Safari. El RTT mide una ida y vuelta por la red.
4. Si falla HTTPS, usa la misma dirección con http para el modo táctil. No hay redirección automática. El menú y los juegos originales quedan fuera de esta prueba.

## Compilación

La receta está en `.github/workflows/https.yml`. Usa BTstack v1.6.2 y Mbed TLS 3.6.8 con archivo verificado por SHA-256. Ejecuta las simulaciones JavaScript, pruebas de certificados, servidor de prueba nativo y compilación cruzada devkitPPC con MAREA_TLS=1. El paquete público contiene solo binario, icono, metadatos y licencias.
