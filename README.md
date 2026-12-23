# Marea Wii

Control de una aplicación Homebrew mediante Bluetooth PAN local, sin WiFi ni Internet para jugar. Marea PAN 0.4 funciona en Wii real según las pruebas del propietario. Los archivos originales y sus workflows permanecen conservados.

## Desarrollo 0.5

Fuentes editables en pan/. Se han recuperado las correcciones de transporte USB asíncrono, MEM2, DHCP y diagnóstico de la receta 0.4 antes de modificar el mando.

- Web: una petición en vuelo, sustitución de movimientos pendientes por el estado actual, planificación de 60 envíos/s y visualización del RTT y respuestas/s efectivas. HTTP sigue abriendo conexiones: no se promete alcanzar 60–120 Hz. El RTT mide petición y respuesta, no latencia hasta la TV.
- Sensibilidad web persistente y permisos de ambos sensores comprobados. El modo de orientación web sigue condicionado al contexto seguro. No se ha habilitado movimiento en Safari sobre HTTP.
- Fuente experimental SwiftUI/CoreMotion en mobile/ios con recentrado, sensibilidad y actitud fusionada solicitada a 60 Hz. Pendiente de proyecto Xcode, firma, compilación y pruebas de permisos, ejes y conectividad PAN. No es una app lista para instalar.
- Táctil, Nunchuk, botones y diseño adaptable conservados. Mando clásico, batería y extensiones reales pendientes. Pulsaciones muy breves entre respuestas pueden perderse con el transporte de estados; falta un protocolo de eventos confirmados.

## Compilar

Requiere Python 3, Git y devkitPro/devkitPPC con libogc. Desde pan/, clonar https://github.com/bluekitchen/btstack.git en bt con --depth=1 --branch v1.6.2. Ejecutar python3 prepare.py y bash build.sh.

prepare.py verifica la revisión exacta 565100c1cae73dc1c5f9b239953dbdd14ae283d3 y aplica las correcciones a una descarga nueva. No reutilizar un checkout modificado por la antigua receta. En Windows ejecutar Python con -X utf8.

Desde la raíz, python3 tools/validate_package.py valida secciones DOL, punto de entrada, página integrada, XML e icono y genera dist/Marea-PAN-0.5-dev-SD.zip. El nuevo workflow pan05.yml ejecuta preparación, compilación y empaquetado. Su primera ejecución está pendiente; no se ha enviado la rama a GitHub.

## Validación

Sintaxis JavaScript y compilación sintáctica Python comprobadas localmente. No hay Docker, devkitPPC, distribución WSL ni SDK iOS disponibles en este equipo. No se ha generado boot.dol 0.5 ni un ZIP instalable. No hay pruebas en emulador ni Wii real de 0.5. Se reutiliza el icono existente.

Prueba pendiente: emparejar por PAN, verificar botones y liberación tras interrupciones, medir RTT y respuestas/s durante diez minutos, probar reconexión y comparar con 0.4. En iPhone comprobar permisos CoreMotion/red local/ATS, calibración y deriva en vertical y horizontal. La actitud relativa puede derivar; no equivale a seguimiento óptico absoluto.

## Menú, juegos y canal

El receptor actual funciona dentro de Homebrew. No implementa un Wiimote HID global, extensiones reales ni persistencia del PAN al salir. Un forwarder solamente iniciaría el ejecutable de SD. No se ha generado un WAD ni modificado IOS, cIOS, System Menu o boot2.

La investigación de IOS/Broadway/Starlet, coexistencia PAN/HID, proyectos existentes y forwarder seguro continúa pendiente. No se afirma compatibilidad con canales, WiiWare o juegos originales. Antes de distribuir hay que revisar las licencias de BTstack y sus componentes; setup.py conserva avisos en el paquete.
