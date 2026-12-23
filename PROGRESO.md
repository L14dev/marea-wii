# Punto de continuación — Marea Wii

Fecha de cierre: 23 de diciembre de 2026 (Europe/Madrid).
Desarrollo detenido por petición del propietario. No publicar ni continuar hasta que lo solicite.

## Continuación del 23 de diciembre

- El propietario confirma 0.5 en Wii real con menor latencia. Nueva rama experimental/0.6-coremotion, conservando receptor 0.5. Añadida receta XcodeGen y compilación macOS sin firma para comprobar el prototipo. Aún sin resultado ni instalación iOS; no es versión 0.6 funcional.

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

## Reanudación 0.6 — 23 de diciembre de 2026

- Reanudado por petición expresa del propietario. Rama experimental/0.6-coremotion.
- Verificado con gh run view: Actions 51292965914 terminó con success, incluidos xcodebuild para iphoneos y subida de Marea.app sin firma. No equivale a instalación ni prueba de hardware.
- Añadidos botones completos y stick Nunchuk táctil al prototipo iOS. Actitud relativa en vertical y recentrado conservados; agitar físico y orientación horizontal siguen pendientes.
- Extraído ControllerProtocol para validar destino y conservar hasta 32 transiciones de botones. Una petición en vuelo; errores y desbordamiento desconectan, sin reproducir eventos viejos al reconectar.
- Al desconectar/interrumpir, cancelar emisor y esperar su fin antes del intento de paquete neutro. No hay garantía de entrega al suspender iOS o perder PAN; se muestra liberación sin confirmar.
- Añadido Info.plist generado con permisos y ATS explícito, documentación de firma y prueba de protocolo macOS en el workflow aislado.
- Esta revisión aún pendiente de compilación y pruebas CI. Sin firma, instalación, release ni cambios al receptor 0.5.

- Commit 277b398: empaquetado tar.gz del bundle iOS sin firma, orientación vertical y pantalla de lanzamiento.
