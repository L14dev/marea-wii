# Compañero iOS experimental 0.6

La compilación inicial del 23 de diciembre de 2026 terminó correctamente en Actions (51292965914). La app sin firma no se puede instalar directamente en un iPhone. Esta revisión añade controles y necesita su propia comprobación de compilación.

En macOS con Xcode y XcodeGen, ejecutar `xcodegen generate` desde esta carpeta y abrir Marea.xcodeproj. Elegir el equipo de desarrollo y un identificador de paquete disponible para firmar e instalar en el iPhone. No se incluyen certificados ni perfiles. El workflow ios06.yml compila para dispositivo sin firma y ejecuta las pruebas independientes del protocolo.

Info.plist se genera desde project.yml con las descripciones de movimiento y red local, y las excepciones ATS para el receptor HTTP. NSAllowsArbitraryLoads permite HTTP a la IP numérica; el código restringe el destino a 192.168.7.1, puerto 80, sin credenciales, consulta ni fragmento. Confirmar el comportamiento de red local y ATS en el iPhone.

Conectar el PAN, abrir Marea en Homebrew e introducir la URL de seis cifras mostrada por la consola. Pulsar Conectar sensores, sujetar el teléfono en vertical hacia la TV y Recentrar. Incluye cruceta, A/B, menos/HOME/más, 1/2, C/Z, botón Agitar y stick táctil Nunchuk. Agitar es un botón; no se ha implementado detección física de sacudidas. CoreMotion solicita 60 muestras/s, usa actitud relativa y puede derivar. No se garantiza esa frecuencia en la red ni el mapeo correcto de ejes sin pruebas reales.

El emisor conserva hasta 32 transiciones de botones en orden, con una petición en vuelo y movimiento actualizado al enviar. Un error HTTP, de sensores, de red o un desbordamiento detiene el mando y exige reconexión manual. Desconectar o abandonar la app cancela el envío y después intenta un paquete neutro. iOS puede suspender la app o la red puede fallar: la liberación es un intento, no una garantía. La interfaz indica si no se confirma. No reproduce pulsaciones pendientes tras una reconexión.

Pruebas en hardware pendientes: permisos, instalación firmada, PAN sin Internet, orientación y recentrado, combinaciones de botones, taps rápidos con RTT alto, stick, interrupciones de la app y reconexión. El test de protocolo comprueba URL, orden de pulsaciones, límites de coordenadas, desbordamiento y estado neutro; no prueba URLSession, gestos ni sensores. No se modifica el receptor Wii 0.5 ni se instala nada en la consola.

## Revisión de empaquetado — 23 de diciembre de 2026

- La ejecución 51306967087 superó el test del protocolo y `BUILD SUCCEEDED`. El artefacto descargado se verificó localmente: bundle ID `dev.l14.marea.controller`, ejecutable Mach-O arm64 de 281392 bytes y permisos/ATS presentes.
- El workflow ahora usa destino genérico iOS, orientación vertical, pantalla de lanzamiento y un tar.gz para conservar permisos del bundle. Sigue sin firma ni instalación.
