# Marea Wii

Usa tu iPhone como mando táctil en **Marea PAN**, una aplicación homebrew para Wii. La consola crea una red local por Bluetooth PAN y sirve el mando directamente a Safari. Una vez instalado, puedes jugar sin Wi-Fi, sin Internet y sin instalar una app en el teléfono.

**[Descargar Marea PAN 0.5 para la SD](https://github.com/L14dev/marea-wii/releases/download/pan-0.5-dev/Marea-PAN-0.5-dev-SD.zip)** · [Todas las versiones](https://github.com/L14dev/marea-wii/releases)

## ¿Qué versión elijo?

| Versión | Estado | Descarga |
| --- | --- | --- |
| **0.5 dev** | Probada en una Wii real. Recomendada para empezar. | [ZIP para SD](https://github.com/L14dev/marea-wii/releases/download/pan-0.5-dev/Marea-PAN-0.5-dev-SD.zip) |
| **1.0 beta 5** | Selector de canales dentro de Marea, sin receptor externo. | [ZIP para SD](https://github.com/L14dev/marea-wii/releases/download/pan-1.0-beta.5-51578709919-1/Marea-PAN-1.0-beta.5-SD.zip) |
| **1.0 beta 4** | Mando clásico y puente experimental para el menú. | [Descargas y guía](https://github.com/L14dev/marea-wii/releases/tag/pan-1.0-beta.4-51576685454-1) |
| **1.0 beta 3 HTTPS** | Calibración del giroscopio, reconexión y asistente de SD. | [ZIP para SD](https://github.com/L14dev/marea-wii/releases/download/pan-1.0-beta.3-51570096385-1/Marea-PAN-1.0-beta.3-SD.zip) |
| **1.0 beta 2 HTTPS** | Prueba de movimiento en Safari. Requiere preparar certificados individuales. | [Descarga y configuración](https://github.com/L14dev/marea-wii/releases/tag/pan-1.0-beta.2-51568765788-1) |
| **1.0 beta 1** | Versión de prueba. Se instala por separado y conserva la 0.5. | [ZIP para SD](https://github.com/L14dev/marea-wii/releases/download/pan-1.0-beta.1-51567320368-1/Marea-PAN-1.0-beta.1-SD.zip) |
| **0.6 browser** | Experimental. Compilación y paquete verificados. Pendiente de prueba en consola. | [ZIP para SD](https://github.com/L14dev/marea-wii/releases/download/pan-0.6-browser-51565893106-1/Marea-PAN-0.6-browser-SD.zip) |

## Marea PAN 1.0 Beta 5

[Instalación y prueba](docs/BETA5.md) · [Pre-release](https://github.com/L14dev/marea-wii/releases/tag/pan-1.0-beta.5-51578709919-1) · [Compilación y pruebas](https://github.com/L14dev/marea-wii/actions/runs/51578709919)

Abre Marea y pulsa **⌂ HOME** en Safari para recorrer los canales instalados con **− / +**. Pulsa **A** para seleccionar y **B** para cancelar. Mantén **+** durante 1,5 segundos para confirmar. También puedes elegir volver al menú original.

**El control termina al salir de Marea.** El selector funciona dentro de Homebrew. El cambio de título y los sensores siguen pendientes de prueba física. Ten un mando real disponible antes de confirmar.

## Marea PAN 1.0 Beta 4

**[Aplicación para SD](https://github.com/L14dev/marea-wii/releases/download/pan-1.0-beta.4-51576685454-1/Marea-PAN-1.0-beta.4-SD.zip)** · **[Puente externo](https://github.com/L14dev/marea-wii/releases/download/pan-1.0-beta.4-51576685454-1/Marea-Bridge-1.0-beta.4.zip)** · [Guía paso a paso](https://github.com/L14dev/marea-wii/blob/beta/https/docs/BETA4.md)

En Homebrew puedes probar el mando clásico, los dos sticks, la zona muerta y el intercambio de A y B. El DOL cierra PAN al salir.

Para intentar controlar el menú original sin modificar la Wii, el segundo paquete usa un PC con Bluetooth PAN y un ESP32 original por USB. El ESP32 envía informes de mando y puntos IR simulados por Bluetooth Classic. **El control del menú y de juegos aún no se ha verificado en una Wii real.**

[Compilación de Wii](https://github.com/L14dev/marea-wii/actions/runs/51576685454) · [Compilación del firmware](https://github.com/L14dev/marea-wii/actions/runs/51576685307) · [Código del puente](https://github.com/L14dev/marea-wii/tree/beta/https/bridge)

## Marea PAN 1.0 Beta 3

[Guía de instalación y pruebas](https://github.com/L14dev/marea-wii/blob/beta/https/docs/BETA3.md) · [Publicación](https://github.com/L14dev/marea-wii/releases/tag/pan-1.0-beta.3-51570096385-1) · [Compilación](https://github.com/L14dev/marea-wii/actions/runs/51570096385)

Extrae el ZIP en la SD. Si ya usas HTTPS de la Beta 2, conserva tu carpeta privada y el perfil vigente del iPhone. Para una instalación nueva, ejecuta el asistente incluido siguiendo la guía. La aplicación se instala por separado en `apps/marea-pan-beta3`.

El mando reintenta la conexión con la Wii, muestra FPS de Safari, Hz del sensor y RTT, y permite calibrar la deriva. Selecciona Giroscopio experimental, pulsa Movimiento, mantén el teléfono quieto un segundo y pulsa Centrar. Las pruebas de sensores son simuladas. El movimiento real y la latencia en consola siguen pendientes de medición.

## Marea PAN 1.0 beta 2 · HTTPS directo en Wii

El receptor sirve el mando por HTTPS en la red Bluetooth PAN. La beta 2 muestra los Hz de los eventos del sensor y conserva el modo táctil. El ZIP público requiere preparación privada en el PC. [Sigue la guía de instalación de HTTPS](https://github.com/L14dev/marea-wii/blob/beta/https/docs/SAFARI-BLUETOOTH-PAN.md) antes de usarlo.

| Prueba | Resultado |
| --- | --- |
| [Compilación para Wii y validación del paquete](https://github.com/L14dev/marea-wii/actions/runs/51568765788) | Superada |
| Negociación TLS 1.2 entre Mbed TLS y OpenSSL en Linux | Superada |
| Orientación, velocidad de giro y recentrado | Simulación superada |
| HTTPS por PAN y movimiento en iPhone y Wii físicos | Pendiente |

## Marea PAN 1.0 beta 1 (HTTP)

La beta guarda la posición del puntero y del Nunchuk en el momento de pulsar cada botón. Si mueves el dedo mientras esperas una respuesta de la Wii, la pulsación conserva su destino original. El receptor también permite reutilizar la conexión HTTP. Falta medir la latencia en consola.

[Descargar la beta y leer las notas](https://github.com/L14dev/marea-wii/releases/tag/pan-1.0-beta.1-51567320368-1) · [Código fuente](https://github.com/L14dev/marea-wii/tree/beta/1.0) · [Pruebas y compilación](https://github.com/L14dev/marea-wii/actions/runs/51567320368)


| Función | Estado |
| --- | --- |
| Compilación y empaquetado | ✅ Verificados |
| Botones, táctil y Nunchuk | ✅ Incluidos |
| Movimiento y calibración | ✅ Simulación superada |
| HTTPS directo en Wii | 🟡 Implementación experimental, desactivada |
| Giroscopio real en Safari | ⏳ Pendiente |
| Menú original y juegos | ⏳ Pendiente |
| Prueba de 1.0 beta 1 en Wii real | ⏳ Pendiente |

## Cómo empezar con las versiones HTTP

Necesitas una Wii con Homebrew Channel, una tarjeta SD y un iPhone con Bluetooth y Safari.

1. Descarga el ZIP de la versión elegida. Si ya tienes Marea, guarda una copia de la carpeta `apps/marea-pan` antes de cambiar de versión.
2. Extrae el ZIP en la raíz de la SD. Para la beta 1 comprueba que exista `apps/marea-pan-beta/boot.dol`. Las versiones anteriores usan `apps/marea-pan/boot.dol`.
3. Inserta la SD en la Wii y elige **Marea PAN 1.0-beta.1** o tu versión anterior en Homebrew Channel.
4. En el iPhone, abre **Ajustes → Bluetooth**, selecciona **Marea PAN** e introduce el PIN de la televisión si se solicita.
5. Cuando se abra la red PAN, escribe en Safari la dirección completa de la televisión, incluidos los seis dígitos finales. Desliza el dedo por el panel para mover el puntero.

Pulsa **RESET** en la consola para salir. Si reinicias Marea, vuelve a escribir la dirección que aparece en pantalla. El código cambia en cada sesión.

## ¿Puedo apuntar moviendo el iPhone?

Las betas 2 a 5 permiten ensayarlo desde una dirección HTTPS de confianza. En Safari pulsa Movimiento y acepta los permisos. Busca el indicador de Hz y comprueba la respuesta en la televisión. La beta 1 y las versiones anteriores sirven HTTP y solo admiten el control táctil en Safari.

## Código y desarrollo

La rama principal incluye las fuentes de la Beta 5 y conserva los ZIP originales. Para compilar la versión actual usa [la receta HTTPS](.github/workflows/https.yml). Los workflows antiguos de los ZIP corresponden a versiones anteriores.

- [Aplicación Wii y mando web](pan/) · [Selector](pan/launcher.c) · [Informe de mando](pan/remote_report.h)
- [Pruebas y preparación de la SD](tools/) · [Puente externo experimental](bridge/)

- [Código de Marea PAN 0.5](https://github.com/L14dev/marea-wii/tree/develop/pan-0.5)
- [Desarrollo de Safari y Bluetooth PAN 0.6](https://github.com/L14dev/marea-wii/tree/browser/0.6-safari)
- [Guía técnica de HTTPS y pruebas](https://github.com/L14dev/marea-wii/blob/beta/https/docs/SAFARI-BLUETOOTH-PAN.md)
- [Compilación y validación de 0.6 en GitHub Actions](https://github.com/L14dev/marea-wii/actions/runs/51565893106)

Marea utiliza [BTstack](https://github.com/bluekitchen/btstack) y lwIP. Consulta los avisos y condiciones de uso en `LICENCIAS-Marea-PAN.txt`, incluido en el paquete para SD.
