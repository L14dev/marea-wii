# Marea PAN 1.0 beta 1 · experimental

La compilación de Actions ofrece control táctil por HTTP. No incluye TLS. No se ha verificado el movimiento en Safari ni el funcionamiento de la beta en consola.

## Inicio

Guarda la carpeta anterior de la SD por separado. Extrae el ZIP en la raíz y abre Marea PAN desde Homebrew Channel. En Ajustes > Bluetooth del iPhone elige Marea PAN, introduce el PIN si lo pide y abre en Safari la dirección completa de la tele. La ruta de seis cifras cambia al reiniciar. RESET sale del receptor.

## HTTPS directo en desarrollo

El modo opcional requiere MAREA_TLS=1 y WII_MBEDTLS apuntando a una instalación para Wii con include y lib. El adaptador de lwIP incluido llama a la API de cinco argumentos de mbedtls_pk_parse_key. Falta integrar una biblioteca compatible mantenida, verificar su proveedor de entropía de hardware y probar libfat, memoria y conexión en consola. No usar rand() como fuente TLS.

Para el ensayo privado, ejecuta python tools/provision_tls.py con cryptography instalado en el PC. Genera una raíz individual cuya clave de firma se descarta. Copia solo server.der y key.der a sd:/marea-private/. La clave se guarda sin cifrar. Protege la SD y nunca compartas esa carpeta. El certificado del servidor dura 90 días. Para renovar, genera un conjunto nuevo en otra carpeta y sustituye la raíz anterior.

Transfiere solo root.cer al iPhone por un canal de confianza. Verifica la huella SHA-256 antes de instalar el perfil y habilitar la confianza según [Apple](https://support.apple.com/es-es/102390). Retira el perfil al terminar. No instales raíces de terceros para esta prueba.

Comprueba que Safari acepta https://192.168.7.1/ seguido del código sin alertas y que window.isSecureContext es verdadero. Pulsa Movimiento, acepta los permisos y pulsa Centrar apuntando al televisor. Prueba giro, inclinación, agitación, sensibilidad, botones y Nunchuk. Toca el panel para volver al modo táctil. Compara RTT y respuestas/s durante diez minutos. El receptor permite reutilizar la conexión de control si el navegador solicita keep-alive. Falta medir su efecto en Wii.

## Menú original

El receptor procesa paquetes web dentro de Homebrew. Al salir detiene PAN. El [Wiimote utiliza HID por Bluetooth](https://wiibrew.org/wiki/Wiimote). El flujo PAN actual no ofrece esos informes al menú. Queda investigar un receptor independiente que presente una interfaz HID compatible. Un canal que solo lance la aplicación conserva esta limitación.
