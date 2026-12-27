# Punto de continuación — Marea Wii

## [1.1.0 Alpha 1 · WPAD local](docs/WPAD-1.1.md)

- [Actions 52124744479](https://github.com/L14dev/marea-wii/actions/runs/52124744479) en `5cc8fb4`: devkitPPC, protocolo local, pruebas C, TLS y Dolphin para ambas variantes. Arranque de la alpha con `WPAD TEST PASS` y QR. Página de la alpha probada en Chrome a tres tamaños con respuestas simuladas. SHA-256 del ZIP: `0d3d4e85d8bc5e1ccd0d939ab8745a5eba42a078bfb7aac4ec812668a9d7c747`.
- El canal 0 y las lecturas de WPAD son privados del DOL. El siguiente criterio de integración es observar una pulsación nueva y su liberación en un destino posterior a Marea conservando la conexión. El arranque de otro título sustituye al receptor de Broadway. No hay persistencia demostrada ni autorización para intervenir en componentes críticos.
- Pendiente: probar físicamente el enlace del iPhone, las coordenadas `WPAD LOCAL` y la reconexión en esta versión. Mantener la 1.0.1 como estable.

## [1.0.1 · 27 de diciembre de 2026](https://github.com/L14dev/marea-wii/releases/tag/pan-1.0.1)

- Ajuste del giro según [WebKit para iOS](https://github.com/WebKit/WebKit/blob/main/Source/WebCore/platform/ios/DeviceMotionClientIOS.mm) y [orden de RotationRate](https://github.com/WebKit/WebKit/blob/main/Source/WebCore/dom/DeviceMotionData.h). Detección automática con selección manual, compensación de posición, inversión individual y ajuste de ejes. Un toque de cruceta mueve una casilla.
- HOME de Marea: navegación vertical, stick e inclinación con retorno al centro. La confirmación sigue requiriendo A y mantener +. El indicador de enlace local no asigna un jugador de Wii. Permanecen los límites del menú original y del control de mandos físicos.
- [Actions 52116890990](https://github.com/L14dev/marea-wii/actions/runs/52116890990) desde `80ffc25`. Pruebas simuladas de ejes y navegación, Chrome en tres tamaños, compilación, arranque y QR en Dolphin. Adjuntos públicos comparados con los de Actions. Pendiente la prueba física de 1.0.1.

## [1.0.0 estable](https://github.com/L14dev/marea-wii/releases/tag/pan-1.0.0)

- [Actions 51846056641](https://github.com/L14dev/marea-wii/actions/runs/51846056641), `0c16704`. Rutas SD independientes, versión visible corregida y pruebas del estado de reintento. Arranque y lectura del QR en Dolphin, no PAN ni acceso SD completo. Chrome con respuestas simuladas.
- L14dev confirmó el funcionamiento general de las Betas 1 a 7 en Wii real. Beta 8, Gamma y 1.0.0 quedan pendientes de prueba física. Un jugador dentro de Marea, sin WAD ni control tras cambiar de título.

## [1.0 Gamma 1](https://github.com/L14dev/marea-wii/releases/tag/pan-1.0-gamma.1)

- [Actions 51787448354](https://github.com/L14dev/marea-wii/actions/runs/51787448354), `0acc587`. Diagnóstico, reintento manual, límite periódico opcional de 30 Hz y QR tras tres segundos sin controles. Sin mediciones de batería.

## 25 de diciembre de 2026 · Beta 8 · Pre-release

[Paquete](https://github.com/L14dev/marea-wii/releases/tag/pan-1.0-beta.8-51785995770-1) compilado desde `1165477` en [Actions 51785995770](https://github.com/L14dev/marea-wii/actions/runs/51785995770). Verificados ZIP, DOL y HTML. Dolphin: inicio y QR. Tablero en C, perfiles en Chrome con servidor simulado. Sin pruebas físicas. Se conserva Beta 7.

## 25 de diciembre de 2026 · Primera compilación experimental de Beta 8

- Rama `experimental/beta8` desde `5eee1cc`, sin modificar `main`. [Actions 51777087966](https://github.com/L14dev/marea-wii/actions/runs/51777087966) compiló `e856ca0` con devkitPPC. La descarga local está en `dist/beta8-51777087966/dist/`. No es una pre-release.
- Dolphin: arranque del DOL principal y detección de URL de sesión en un QR de la pantalla emulada. Pruebas independientes de HTTP y HTTPS con URL fija, informes locales C, TLS, simulaciones JavaScript y Unicorn. [Guía y límites](docs/BETA8.md).
- Pendientes: lectura desde TV física, Safari y PAN real, rendimiento, integración fuera de Homebrew, perfiles por juego, multijugador y canal nativo. No se instaló nada en la consola.

## 25 de diciembre de 2026 · Beta 7

- Reanudado por solicitud del propietario desde `main` d13f4b1. Rama `experimental/beta7`. Se mantienen las ramas, respaldos y paquetes previos.
- El primer intento 51774139271 detectó una colisión con el enumerador Input de BTstack. Corregido con MareaInput. En 51774600076 compilaron ambos DOL pero Dolphin terminó con error de bus. Tras ampliar la memoria compartida del contenedor y desactivar la salida de audio, la siguiente ejecución pasó. [Compilación de referencia](https://github.com/L14dev/marea-wii/actions/runs/51775010361) desde `7d9f660`. Etiqueta `pan-1.0-beta.7-51775010361-1`.
- Pruebas locales: Node (movimiento, cola, canales, reconexión), Chrome con servidor simulado (390×844, 320×568 y 844×390), puente serie simulado, TLS 1.2 en memoria y conversión TPL. También se comprobó el rechazo de una raíz ajena y la persistencia de precisión e inversión. No equivalen a una conexión PAN real.
- Actions: C con avisos como errores, TLS con OpenSSL, devkitPPC, ZIP, SHA-256, Unicorn y prueba de arranque. Verificados los nueve ficheros permitidos, coincidencia del DOL y presencia del HTML exacto. Artefactos locales en `dist/beta7-51775010361/`.
- Dolphin arrancó el DOL principal en Linux y el OCR detectó texto de Marea en pantalla. No se probó PAN, el acceso SD completo ni un WAD en Dolphin.
- [Guía y arquitectura](docs/BETA7.md). El selector no controla System Menu. Sin WAD, IOS modificado ni multijugador. Pendientes: Wii e iPhone físicos, tiempos de respuesta, batería, arranque completo del acceso SD y validación de canal nativo en emulación. No instalar componentes del sistema.

## Historial hasta Beta 6

Las restricciones de pausa y los resultados antiguos que siguen corresponden a cada fecha, no al estado de Beta 7.

## Continuación del 23 de diciembre

- Publicada con autorización la pre-release pública pan-0.5-dev, apuntando al commit compilado 6a918e5, con ZIP y boot.dol. Sin modificar 0.4.
- Descargados ambos adjuntos desde Releases: SHA256 idénticos a los artefactos de Actions.
- Automatización de pre-releases añadida al workflow: solamente tras validar y compilar correctamente develop/pan-0.5; etiquetas únicas con run ID e intento; latest=false. Notas españolas en RELEASE-DEV.md.

- GitHub autenticado. Commit 6a918e5 subido exclusivamente a develop/pan-0.5.
- Actions 51287786367 finalizado con success: preparación, compilación PowerPC y validación DOL/ZIP correctas.
- Artefactos descargados en dist/actions-51287786367/: ZIP en dist/Marea-PAN-0.5-dev-SD.zip (233094 bytes), ejecutable en pan/SD/apps/marea-pan/boot.dol (455968 bytes).
- Compilado no significa probado: sin verificación en emulador, iPhone o Wii real. Movimiento Safari HTTP no resuelto; app iOS sigue siendo prototipo sin compilar. WAD detenido hasta pruebas reales.

- Autorizada por el propietario la subida de la rama y ejecución de Actions, no una release. Revisada receta estable: usa devkitpro/devkitppc:latest en runner Ubuntu, igual que pan05.yml.
- Workflow 0.5 restringido a develop/pan-0.5, incluye cambios de tools, límite de 15 minutos y artefacto boot.dol además del ZIP. Workflows estables intactos.
- GitHub CLI disponible pero sin sesión autenticada, confirmado también fuera del sandbox. Iniciado gh auth login mediante código de dispositivo; requiere aprobación del propietario en el navegador. No hay todavía subida ni ejecución remota ni binario nuevo.

- Reanudado por solicitud expresa del propietario. Revisados progreso, estado Git, mando web, prototipo iOS y preparación.
- Confirmada la copia previa en respaldo/Marea-Wii-pausa-2026-12-23.zip. No sobrescrita.
- Movimiento web: el eje horizontal ahora usa orientación relativa alpha con corrección del salto 359/0 grados, en vez de inclinación lateral gamma. Se conserva beta para vertical y el control táctil. Pendiente de validar ejes y orientación en un móvil; Safari HTTP continúa bloqueado.
- Entorno comprobado de nuevo: no se encuentran powerpc-eabi-gcc ni Docker en PATH. No se ha compilado ni generado un nuevo boot.dol o ZIP SD. No avanzar al WAD.

## Estado de Git y conservación

- Rama local: develop/pan-0.5.
- Base: df2f12f (Marea PAN 0.4: revisar DHCP y mostrar estado TCP y HTTP).
- Los cambios están guardados en el sistema de archivos, todavía sin commit.
- No se ha hecho push, creado release, publicado artefactos ni instalado nada en la consola.
- pan.zip, Marea-Homebrew.zip y los dos workflows originales se conservan.
- Se genera una copia local de los archivos del proyecto en respaldo/Marea-Wii-pausa-2026-12-23.zip, excluyendo Git, la dependencia descargada y el propio directorio de respaldo.

## Completado en fuentes

1. Revisados los fuentes de ambos ZIP y la receta completa de correcciones de GitHub Actions.
2. Recuperada una base editable de PAN en pan/, incluyendo las correcciones 0.4 de USB asíncrono, MEM2, DHCP y diagnóstico. La equivalencia con el binario estable aún necesita compilarse y compararse funcionalmente.
3. Descargado BTstack v1.6.2 en pan/bt, revisión 565100c1cae73dc1c5f9b239953dbdd14ae283d3. Directorio ignorado por Git.
4. Modificado el mando web: planificación solicitada a 60 Hz, una petición HTTP en vuelo, coordenadas tomadas al enviar y cola limitada a 32 transiciones de botones. No se acumulan paquetes de movimiento. La frecuencia efectiva depende del RTT.
5. Añadidos RTT observado y respuestas/s. No equivalen a latencia completa de sensor a imagen en TV.
6. Añadida sensibilidad web persistente y comprobación de permisos de orientación y movimiento. Control táctil, Nunchuk y presentación adaptable conservados en fuentes.
7. Creado mobile/ios/MareaApp.swift: prototipo SwiftUI/CoreMotion con actitud fusionada, recentrado, sensibilidad y A/B. Es solamente fuente experimental; no existe proyecto Xcode ni IPA.
8. Añadidos pan/prepare.py, pan/patch_dependencies.py, workflow independiente .github/workflows/pan05.yml y tools/validate_package.py para verificar DOL y empaquetar cuando exista un binario.
9. Añadidos README.md, CHANGELOG.md y documentación iOS.

## Comprobaciones realizadas

- node --check sobre el script extraído del HTML: correcto tras los últimos cambios web.
- python -m compileall sobre tools y los scripts de preparación: correcto.
- git diff --check: sin errores en archivos ya versionados; como los nuevos archivos siguen sin añadir, este comando no constituye una revisión completa de ellos.
- setup.py ejecutado correctamente con Python -X utf8 después de recuperar la base.
- No se han ejecutado pruebas funcionales de navegador, compilación PowerPC, compilación Swift, emulador o Wii real.
- No se han generado boot.dol 0.5, ZIP SD instalable ni WAD.

## Errores y riesgos pendientes

- Entorno: no se encontró Docker ni devkitPPC; WSL no tiene una distribución disponible. Falta disponer de una cadena de compilación antes de afirmar que 0.5 compila.
- La descarga Git necesitó permiso fuera del entorno restringido por un error schannel; terminó correctamente. Crear la rama también necesitó permiso de escritura de referencias Git.
- Python en Windows usa otra codificación por defecto: usar -X utf8 hasta normalizar explícitamente las lecturas/escrituras de los scripts.
- IMPORTANTE: pan/bt ya recibió las correcciones antiguas mediante apply_stable04 durante la recuperación, pero no tiene necesariamente el marcador bt/.marea04-patched. No ejecutar prepare.py sin revisar este estado: podría aplicar otra vez los reemplazos. Para validar la receta reproducible, usar una descarga nueva en otro directorio y conservar esta copia.
- page.h y pan/SD son generados e ignorados. El HTML fue modificado después de su última generación: hay que regenerarlos antes de compilar.
- prepare.py y el nuevo workflow no han sido ejecutados de extremo a extremo; comprobar parches de dependencias, opciones lwIP, licencias y compatibilidad del compilador.
- El HTTP actual abre conexiones; planificar 60 Hz no prueba 60 actualizaciones/s ni resuelve todos los límites del transporte.
- Las transiciones de botones conservan orden en una cola limitada; se descarta la cola al superar 32 eventos o fallar una petición. Hay que probar pulsaciones breves, recuperación y liberación. El prototipo iOS todavía puede perder pulsaciones entre muestras/envíos.
- Safari por HTTP sigue sin sensores habilitados. Las búsquedas web realizadas no devolvieron contenido utilizable: la investigación documental de restricciones y alternativas sigue pendiente, sin conclusiones verificadas.
- iOS: falta proyecto Xcode, Info.plist, permisos, ATS para IP local, firma y compilación. Revisar concurrencia Swift, construcción de URL, ciclo de vida, cancelación de peticiones y eventos de botón antes de probar.
- La actitud relativa del móvil puede derivar. No es seguimiento óptico absoluto. Faltan mapeo verificado de ejes, horizontal, suavizado medido y pruebas iPhone.
- README describe el estado general, pero su advertencia sobre pérdida de pulsaciones debe precisarse tras el último cambio: la web ahora conserva transiciones hasta el límite indicado; iOS sigue enviando estados.
- La base 0.4 fue validada en Wii por el propietario, no por esta sesión. No extrapolar esa validación a los fuentes 0.5.

## Siguientes pasos, en orden

1. Leer este archivo y revisar git status en develop/pan-0.5. No volver a extraer los ZIP sobre pan/: se perderían mejoras.
2. Revisar los cambios y corregir la preparación reproducible, el marcador de parches y la documentación de botones. Regenerar page.h y meta.xml.
3. Preparar devkitPPC/libogc localmente o solicitar autorización para subir la rama y ejecutar Actions; no publicar sin permiso.
4. Compilar, corregir errores y ejecutar validación DOL y empaquetado. Añadir pruebas de comportamiento de envíos, botones y desconexión antes de dar por estable el transporte.
5. Completar y compilar el compañero iOS con Xcode. Verificar sensores, permisos y HTTP sobre PAN en iPhone real.
6. Comparar 0.4/0.5 en Wii: botones, estabilidad, reconexión, RTT, frecuencia efectiva y retardo visual. Objetivo 60–120 Hz sujeto a mediciones; estudiar después un transporte persistente o binario.
7. Investigar con fuentes primarias HID Wiimote, IOS/cIOS, Broadway/Starlet y módulo Bluetooth; evaluar proyectos existentes y persistencia al salir de Homebrew. Documentar límites sin afirmar compatibilidad global.
8. Después de estabilizar PAN, estudiar forwarder propio, identificador, icono/banner y construcción WAD. No modificar IOS, System Menu, boot2 ni instalar un canal sin autorización expresa.
9. Preparar release solamente con binarios validados y notas honestas; solicitar autorización antes de publicarla.

## Cambio de plan: navegador Safari — 23 de diciembre de 2026

- El objetivo pasa a ser Safari sin aplicación nativa. Se conserva develop/pan-0.5 y se trabaja en browser/0.6-safari.
- pan/index.html ahora acepta HTTP o HTTPS para la ruta PAN, conserva el panel táctil y solicita DeviceOrientationEvent/DeviceMotionEvent desde el botón Movimiento. Requiere `window.isSecureContext` y muestra un diagnóstico explícito cuando Safari bloquea sensores.
- Documentada la solución HTTPS local: Safari necesita un certificado de confianza cuyo SAN coincida con la IP privada. El HTTP del receptor sirve para táctil, pero no habilita sensores.
- Añadido workflow .github/workflows/pan06-browser.yml para compilar con devkitPPC, validar DOL/ZIP y publicar una pre-release independiente.
- Limitación insalvable sin cambio de infraestructura: el servidor HTTP actual de Wii no ofrece TLS ni puede hacer que Safari confíe en un certificado. Alternativas sin app: instalar/confíar una CA en iOS y usar un proxy HTTPS por PAN, o implementar TLS en la Wii.

## Reanudación en browser/0.6-safari

- Integración opcional de httpd_inits en pan/tls.c y generación privada de certificados. Consulta docs/SAFARI-BLUETOOTH-PAN.md. Actions sigue en HTTP. Pendientes la biblioteca para Wii con entropía verificada, compilación y prueba TLS en hardware.
- Corregidos el literal de versión del DOL, los nombres del ZIP y el aislamiento de archivos del paquete. La preparación conserva service.c y genera los ajustes de red desde setup.py.
- Probado en PC con node tools/test_motion.cjs y dos preparaciones consecutivas en una copia limpia de BTstack. Verificadas cadena, IP y correspondencia de clave con cryptography en directorio temporal. Sin mediciones físicas.
- GitHub CLI rechazó la credencial y Git falló con Schannel. No se confirmaron las últimas ejecuciones ni publicaciones. Sin Docker ni devkitPPC local. No se generaron artefactos nuevos. Sin cambios en 0.5, respaldos ni componentes de consola.
- Acceso confirmado desde Windows. Actions 51314910716 terminó correctamente y publicó pan-0.6-browser-51314910716-1 antes de estos cambios.
- Commit 7a098fa compilado y publicado por Actions 51565893106 como pan-0.6-browser-51565893106-1 (HTTP). Descargados ZIP y DOL, SHA-256 coincidentes con GitHub. DOL idéntico dentro y fuera del ZIP. Verificados HTML y versión. Pendientes emulador y hardware.
- Iniciada beta/1.0 desde fd4b959. Primera beta con modo rotationRate, coordenadas por pulsación, HTTP persistente opcional y carpeta SD independiente. Simulación local superada. TLS permanece desactivado.
- Actions 51567320368 compiló 3bc9f90 y publicó pan-1.0-beta.1-51567320368-1. Comprobados SHA-256 de ambos adjuntos, integridad ZIP, carpeta apps/marea-pan-beta, versión y coincidencia del DOL. Sin pruebas físicas ni en emulador.
- Beta 2 HTTPS publicada desde c2f7f42. Actions 51568765788 verificó la configuración Mbed TLS 3.6.8 en Linux contra OpenSSL, el rechazo sin semillas, la simulación de sensores y la compilación PPC. Coinciden los SHA-256 de los dos adjuntos públicos. Una prueba previa de socket en Windows falló por emisor desconocido. La prueba en memoria y la conexión Linux con verificación de IP pasaron. Pendiente comprobar SD, lwIP, PAN, HTTPS y sensores en hardware.
- Beta 3 publicada como pan-1.0-beta.3-51570096385-1 desde 24296a5. Actions 51570096385 conserva el título anterior, pero se verificaron versión 1.0-beta.3 en DOL y XML, SHA-256 de ambos adjuntos y asistente de SD temporal. Simulaciones de calibración y reconexión y TLS en Linux superadas. Pendientes las pruebas en consola, Safari físico y mediciones de latencia.
- Beta 4 desde 81d3c24. Wii 51576685454 y ESP32 51576685307 compilados. Control clásico y zona muerta simulados. Puente PAN del PC a ESP32 por USB con botones, IR y MotionPlus experimental. Pruebas del servidor con puerto serie simulado y validación de certificados de PC. Falta prueba física de emparejamiento, puntero, menú y juegos. Sin cambios en IOS o System Menu. El DOL solo funciona en Homebrew.
- Beta 5, rama beta/system. Actions 51578709919 compiló 0190e45 y superó pruebas C del selector e IR, simulación JS, puente simulado y TLS en Linux. DOL y ZIP verificados en PC. HOME recorre canales instalados dentro de Marea. El lanzamiento por libogc corta PAN. No se instaló ningún componente ni se probó en Wii o emulador. La investigación y la guía están en docs/BETA5.md.
- Beta 6, rama beta/channel, Actions 51582013118 desde e2db8c7. Dos DOL verificados, acceso SD ligado al SHA-256 de la aplicación. Pruebas de copia, BSS y entrada en Unicorn PowerPC. Prueba en Chrome con respuestas simuladas a 320, 390 y 844 px de ancho. No se validó el arranque completo en Dolphin o Wii. Sin WAD instalable ni persistencia del mando al salir de Homebrew. Ver docs/BETA6.md.
