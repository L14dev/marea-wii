# Marea PAN 0.5 — desarrollo experimental

Control local dentro de Homebrew mediante Bluetooth PAN, sin WiFi ni Internet para jugar.

## Novedades
- Control táctil y botones conservados; envío limitado a una petición en vuelo para evitar acumular movimiento antiguo.
- Planificación solicitada a 60 Hz, indicador de RTT y respuestas por segundo; la frecuencia real depende del transporte.
- Sensibilidad persistente y orientación relativa web con corrección del salto angular.
- Prototipo de compañero iOS con CoreMotion en el repositorio, no distribuido como aplicación instalable.

## Instalación y prueba
1. Guarda una copia de la carpeta funcional de Marea de tu SD.
2. Extrae Marea-PAN-0.5-dev-SD.zip en la raíz de la SD. El boot.dol separado es el mismo ejecutable y debe colocarse en apps/marea-pan/.
3. Inicia Marea desde Homebrew, conecta el móvil mediante Bluetooth PAN y abre la URL que muestra la Wii.
4. Comprueba botones, liberaciones rápidas, táctil, Nunchuk, reconexión y estabilidad durante diez minutos. Compara con 0.4.

## Limitaciones
Compilación PowerPC y estructura DOL/ZIP validadas automáticamente. Sin pruebas de esta versión en Wii real, emulador o iPhone. No es una versión estable.

Safari por HTTP sigue sin acceso a los sensores; usa el control táctil. El prototipo iOS no está compilado ni firmado. La orientación relativa puede derivar y no equivale a seguimiento óptico. No se garantizan 60–120 actualizaciones/s. RTT no mide la latencia hasta la imagen de TV.

Solo funciona dentro de esta aplicación Homebrew: no controla System Menu ni juegos originales. No incluye WAD ni modifica IOS, System Menu o boot2. La versión 0.4 anterior se conserva intacta.
