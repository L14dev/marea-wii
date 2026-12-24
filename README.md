# Marea Wii

![Marea Wii · Bluetooth PAN · Beta 6](docs/marea.svg)

**Usa tu iPhone como mando de Wii dentro de Marea.** La consola crea una red local por Bluetooth PAN y sirve el mando en Safari. Puedes apuntar con el dedo, probar distintos controles y seleccionar canales instalados. Durante el uso directo no necesitas Wi-Fi, Internet ni una app en el móvil.

**[Descargar 1.0 Beta 6 para SD](https://github.com/L14dev/marea-wii/releases/download/pan-1.0-beta.6-51582013118-1/Marea-PAN-1.0-beta.6-SD.zip)** · [Notas de la versión](https://github.com/L14dev/marea-wii/releases/tag/pan-1.0-beta.6-51582013118-1) · [Código fuente de la Beta 6](https://github.com/L14dev/marea-wii/archive/refs/tags/pan-1.0-beta.6-51582013118-1.zip) · [Todas las versiones](https://github.com/L14dev/marea-wii/releases)

> [!IMPORTANT]
> **El móvil deja de controlar la Wii al salir de Marea.** La Beta 6 incluye un selector propio. Puedes solicitar que se abra un canal o que la consola vuelva al menú original. Ten un mando físico a mano antes de confirmar. El cambio de canal aún requiere pruebas en una Wii real.

[Instalación](#instalación-rápida) · [Controles](#controles) · [Canales](#selector-de-canales) · [Movimiento](#movimiento-en-safari) · [Problemas frecuentes](#problemas-frecuentes) · [Desarrollo](#desarrollo)

## Qué versión elegir

| Quiero… | Descarga | Qué se ha comprobado |
| --- | --- | --- |
| Probar el mando táctil con la versión que se usó en una Wii real | [0.5 dev para SD](https://github.com/L14dev/marea-wii/releases/download/pan-0.5-dev/Marea-PAN-0.5-dev-SD.zip) | El propietario confirmó el funcionamiento en su consola. |
| Probar el carrusel, los perfiles guardados y el acceso SD | [1.0 Beta 6 para SD](https://github.com/L14dev/marea-wii/releases/download/pan-1.0-beta.6-51582013118-1/Marea-PAN-1.0-beta.6-SD.zip) | Compilación, paquete y pruebas automatizadas. Pendiente de prueba física. |
| Experimentar con el menú original fuera de Homebrew | [Puente externo de la Beta 4](https://github.com/L14dev/marea-wii/releases/download/pan-1.0-beta.4-51576685454-1/Marea-Bridge-1.0-beta.4.zip) | Firmware compilado y puerto serie simulado. Requiere PC y ESP32 original. |

## Novedades de la Beta 6

![Icono del acceso SD](pan/forwarder/icon.png)

El ZIP añade **Marea · Acceso SD**, un cargador opcional para Homebrew Channel. Verifica el ejecutable de esta compilación antes de iniciarlo. Para jugar puedes abrir **Marea PAN 1.0-beta.6** directamente. Esta descarga no instala un canal WAD en el menú de Wii.

El mando web incorpora un carrusel táctil, temas Día y Noche y preferencias guardadas por navegador. En reposo reduce la frecuencia de consultas. [Guía de la Beta 6 y prueba del acceso SD](docs/BETA6.md).

## Instalación rápida

Necesitas una Wii con Homebrew Channel, una tarjeta SD y un iPhone con Bluetooth y Safari. Para empezar con el panel táctil basta con el ZIP para SD. El movimiento requiere [preparar HTTPS](#movimiento-en-safari).

1. Descarga el **ZIP para SD** de la Beta 6. Extrae su contenido en la raíz de la tarjeta y comprueba que existe `apps/marea-pan-beta6/boot.dol`. El acceso opcional está en `apps/marea-acceso/boot.dol`. Mantén ambos ejecutables de la misma versión. Si ya configuraste HTTPS, conserva `marea-private`.
2. Inserta la SD en la Wii y abre **Marea PAN 1.0-beta.6** desde Homebrew Channel.
3. En el iPhone, entra en **Ajustes → Bluetooth**, selecciona **Marea PAN** e introduce el PIN que aparece en la televisión si se solicita.
4. Abre en Safari la dirección completa de la televisión. Incluye los seis dígitos finales. El PIN de Bluetooth y el código de la URL cumplen funciones distintas.
5. Desliza el dedo para apuntar a la estrella y pulsa **A**. Comprueba en la televisión que aumenta la puntuación.

Para salir a Homebrew, pulsa **RESET** en la Wii. Cada inicio genera una dirección nueva. Si solo necesitas el ejecutable, también puedes [descargar boot.dol](https://github.com/L14dev/marea-wii/releases/download/pan-1.0-beta.6-51582013118-1/boot.dol).

## Controles

| Control | En Marea |
| --- | --- |
| Panel táctil | Mueve el puntero. Al tocarlo vuelves al control manual. |
| Cruceta o stick izquierdo | Desplaza el puntero en la prueba de estrellas. |
| **A** / **B** | Recoge una estrella / reinicia la puntuación. |
| **Agitar** | Cambia la posición del objetivo. |
| **⌂ HOME** | Abre o cierra el selector de canales. |
| **Movimiento** / **Centrar** | Solicita permiso para usar sensores / restablece el centro. |

En **Ajustes → Perfil** puedes elegir Wiimote, Nunchuk o Clásico. El Nunchuk añade un stick y los botones C y Z. El clásico incluye dos sticks, cruceta, X, Y, ZL, ZR, L y R. Los gatillos táctiles tienen dos estados. La televisión muestra los valores de ambos sticks para que puedas comprobarlos.

También puedes ajustar la sensibilidad, cambiar la zona muerta e intercambiar A y B. El intercambio se suspende en el selector. La vibración y la lectura de batería dependen de las funciones que ofrezca el navegador.

## Selector de canales

1. Pulsa **⌂ HOME**. El primer destino es el menú original de Wii.
2. Toca las tarjetas laterales o usa **− / +** o **izquierda / derecha** para recorrer la lista. Los nombres conocidos se deducen del código del título. Safari muestra el código de cuatro caracteres y la televisión presenta el identificador completo.
3. Toca la tarjeta central o pulsa y suelta **A** para seleccionar. En la primera prueba pulsa **B** para cancelar y comprobar que vuelves a Marea.
4. Si reconoces el destino y tienes un mando físico disponible, mantén **+ durante 1,5 segundos** para confirmar. Si lo sueltas antes, el contador vuelve a cero.

Al confirmar, Marea cierra PAN y solicita el cambio de título. Para volver a usar el iPhone, inicia Marea otra vez y abre la nueva URL.

La lista puede ser parcial. Si no se encuentran canales compatibles o falla la lectura, solo aparecerá la opción de volver al menú. Esta beta no inicia discos, no instala WAD ni modifica IOS o System Menu. [Detalles del selector y pruebas de cancelación](docs/BETA5.md).

## Movimiento en Safari

Para solicitar acceso a los sensores se necesita una conexión HTTPS de confianza. El modo táctil también funciona por HTTP en tu red PAN privada, pero HTTP no cifra la sesión. No compartas la URL del mando.

### Preparar HTTPS en la SD

Si ya tienes una configuración vigente de las betas 2 a 5 y el iPhone confía en ella, puedes reutilizarla. Para una tarjeta nueva, abre una terminal en la raíz de la SD después de extraer el ZIP de la Beta 6. Usa Python 3 en el ordenador.

```bash
python -m pip install "cryptography>=42"
python Preparar-HTTPS.py
```

En equipos donde Python 3 se llama `python3`, sustituye `python` por `python3` en ambos comandos.

1. El asistente crea `marea-private` y muestra la huella SHA-256 de la raíz. Transfiere **solo `marea-private/root.cer`** a tu iPhone por un canal de confianza.
2. Comprueba la huella antes de instalar el perfil. Si decides confiar en esa raíz, sigue la [guía de Apple para activar la confianza](https://support.apple.com/es-es/102390). Retira el perfil al terminar las pruebas.
3. Vuelve a iniciar Marea con la SD y abre la dirección `https://` que aparece en la televisión. Si Safari muestra una alerta de certificado, revisa la fecha, la IP y el perfil antes de continuar.

> [!WARNING]
> `key.der` es la clave privada de tu Wii. Mantén en la SD esa clave, `server.der` y los archivos aleatorios `rNNN.bin`. No publiques la carpeta, no la adjuntes a incidencias ni restaures archivos de un solo uso ya consumidos. El servidor necesita una SD con escritura habilitada. El certificado del servidor dura 90 días.

### Calibrar el puntero

En **Ajustes → Movimiento**, elige **Orientación** o **Giroscopio experimental**. Vuelve al mando, pulsa **Movimiento** y acepta los permisos. Mantén el iPhone quieto un segundo y pulsa **Centrar**. Mueve el teléfono despacio y comprueba si el puntero responde en la televisión.

Los **Hz** cuentan eventos del sensor. Los **FPS** estiman la frecuencia de animación de Safari. **RTT** mide el tiempo de ida y vuelta de una petición y **resp/s** indica cuántas respuestas llegan por segundo. Ninguna de estas cifras mide por sí sola el retardo hasta que ves el movimiento en la televisión.

## Problemas frecuentes

| Síntoma | Qué comprobar |
| --- | --- |
| Safari muestra «Código caducado» | Introduce la URL de la sesión actual, incluidos los seis dígitos. |
| El mando se queda en «Reconectando…» | Comprueba Bluetooth PAN en el iPhone. Marea reintenta las peticiones y descarta pulsaciones antiguas. Si reiniciaste la Wii, abre la nueva URL. |
| Solo aparece HTTP | Comprueba que `marea-private` esté en la raíz, que la SD permita escribir y que el certificado siga vigente. Vuelve a ejecutar el asistente para comprobar la configuración o reponer los archivos aleatorios agotados. |
| No aparecen Hz | Verifica que Safari acepta HTTPS, pulsa Movimiento y revisa los permisos. Si faltan datos, prueba el otro modo o vuelve al panel táctil. |
| Se reinicia la barra de confirmación | Una pausa de más de 300 ms entre muestras interrumpe la pulsación larga. Tras 750 ms sin datos, el selector se cancela. |
| El móvil deja de responder al abrir un canal | Es el comportamiento previsto. El nuevo título sustituye a Marea y la sesión PAN termina. |

## Menú original y juegos

El DOL de la Beta 6 genera dentro de Marea un informe local de botones y dos puntos infrarrojos simulados. El selector usa esos botones. El servidor y el bucle que procesa los datos terminan al cambiar de aplicación.

El [puente experimental de la Beta 4](docs/BETA4.md) prueba otra vía para mantener el receptor activo. Safari envía los controles al PC por PAN, el PC los transmite por USB a un ESP32 original con Bluetooth Classic y la placa intenta presentarse a la Wii como mando. MotionPlus experimental pertenece a este puente.

**Falta verificar en hardware** el emparejamiento del puente, el puntero, la navegación por el menú y la compatibilidad con juegos. No se ha confirmado el control del sistema usando únicamente el iPhone y la Wii.

## Desarrollo

La rama `main` contiene las fuentes de la Beta 6. Los archivos `pan.zip` y `Marea-Homebrew.zip` de la raíz son históricos. Para trabajar con la versión actual usa los directorios del repositorio.

| Ruta | Contenido |
| --- | --- |
| [pan/index.html](pan/index.html) | Mando web, controles táctiles, sensores y reconexión. |
| [pan/wii.c](pan/wii.c) y [pan/pan.c](pan/pan.c) | Transporte Bluetooth de Wii, servidor de control y prueba de estrellas. |
| [pan/forwarder/](pan/forwarder/) | Acceso SD, comprobación del DOL y transferencia PowerPC. |
| [pan/launcher.c](pan/launcher.c) y [pan/launcher.h](pan/launcher.h) | Lectura de canales, selección, confirmación y cambio de título. |
| [pan/remote_report.h](pan/remote_report.h) | Traducción de botones y coordenadas IR. |
| [pan/tls.c](pan/tls.c) y [tools/provision_tls.py](tools/provision_tls.py) | HTTPS de la Wii y preparación privada de certificados. |
| [bridge/](bridge/) | Servidor del PC, firmware ESP32 y pruebas del puente. |
| [tools/](tools/) | Pruebas y validación del paquete de SD. |
| [mobile/ios/](mobile/ios/) | Prototipo nativo independiente. El mando de Safari no lo necesita. |

### Compilar y probar

La [receta de compilación de la Beta 6](.github/workflows/https.yml) fija BTstack 1.6.2 y Mbed TLS 3.6.8, verifica el archivo de la biblioteca TLS y compila con devkitPPC en Docker. En GitHub Actions, elige el flujo de `https.yml` y ejecuta **Run workflow** sobre `main`. El artefacto `Marea-PAN-10-beta6` incluye el ZIP para SD y el DOL.

Para repetir las pruebas básicas desde la raíz en Linux, usa un compilador C, Node.js y Python 3 con `cryptography>=42`.

```bash
cc -std=c11 -Wall -Wextra -Werror tools/test_launcher.c -o /tmp/marea-test-launcher
/tmp/marea-test-launcher
node tools/test_motion.cjs
python3 bridge/test_menu.py
python3 tools/test_tls.py
```

Para probar el carrusel en Chromium ejecuta `python3 tools/test_browser.py` con Playwright y su navegador instalados. Para comprobar la transferencia PowerPC ejecuta `python3 tools/test_forwarder.py ruta/al/ZIP` con Unicorn 2.1.4 y el ZIP de la Beta 6.

La [compilación publicada](https://github.com/L14dev/marea-wii/actions/runs/51582013118) superó las pruebas del selector, botones, IR, movimiento simulado, reconexión y puerto serie simulado. También se verificó una conexión TLS 1.2 entre Mbed TLS y OpenSSL en Linux. Se validaron el ZIP y los dos DOL. La emulación de la transferencia PowerPC solo cubre la última fase del acceso directo. **La Beta 6 sigue pendiente de prueba en Dolphin, Wii real y Safari en un iPhone físico.**

Para [informar de un problema](https://github.com/L14dev/marea-wii/issues), incluye la versión de Marea, el modelo de consola, la versión de iOS, el modo HTTP o HTTPS, los pasos y el resultado. Oculta el PIN y la URL de sesión en capturas o registros.

## Versiones anteriores

| Versión | Cambio principal |
| --- | --- |
| [Beta 5](docs/BETA5.md) · [Descarga](https://github.com/L14dev/marea-wii/releases/tag/pan-1.0-beta.5-51578709919-1) | Selector de canales e informes IR locales. |
| [Beta 4](docs/BETA4.md) | Perfil clásico y puente ESP32. |
| [Beta 3](docs/BETA3.md) | Calibración, reconexión y asistente de SD. |
| [Beta 2](docs/SAFARI-BLUETOOTH-PAN.md) | Servidor HTTPS experimental en la Wii. |
| [Beta 1](docs/BETA.md) | Cola de pulsaciones y conexiones HTTP reutilizables. |
| [0.6 browser](https://github.com/L14dev/marea-wii/releases/tag/pan-0.6-browser-51565893106-1) | Pruebas del mando web para Safari. |
| [0.5 dev](https://github.com/L14dev/marea-wii/releases/tag/pan-0.5-dev) | Control táctil por PAN probado en Wii real. |

## Dependencias y licencias

Marea usa [BTstack](https://github.com/bluekitchen/btstack), [lwIP](https://github.com/lwip-tcpip/lwip) y [Mbed TLS](https://github.com/Mbed-TLS/mbedtls). El puente externo utiliza [WiimoteAnything](https://github.com/MaxLiebe/wiimote-anything). El paquete de Wii indica uso personal no comercial. Consulta `LICENCIAS-Marea-PAN.txt` y `LICENSE-MbedTLS.txt` en `apps/marea-pan-beta6/` antes de redistribuirlo.
