# Marea PAN 1.0 Beta 5 · Selector de canales

**Sin PC ni ESP32 durante el uso.** Esta beta añade un selector dentro de Marea para solicitar la apertura de un canal instalado o volver al menú de Wii. El móvil deja de controlar la consola al salir de Marea. Ten a mano un mando físico antes de confirmar.

## Instalar y probar

1. Extrae el ZIP en la raíz de la SD. El ejecutable queda en `apps/marea-pan-beta5/boot.dol`. Las versiones anteriores permanecen en sus propias carpetas.
2. Si ya tienes HTTPS configurado y vigente, conserva `marea-private` y el perfil del iPhone. Para una instalación nueva, usa el script `Preparar-HTTPS.py` de este ZIP en la raíz de la tarjeta y sigue la [guía de certificados](https://github.com/L14dev/marea-wii/blob/beta/https/docs/BETA3.md). No compartas la carpeta privada. Para probar el control táctil en tu PAN privado también puedes usar HTTP, que no cifra la sesión.
3. Inicia Marea PAN 1.0-beta.5 desde Homebrew Channel. Empareja el teléfono por Bluetooth y escribe en Safari la URL completa de la televisión. No compartas esa URL.
4. Pulsa **⌂ HOME** en el mando web. Usa **− / +** o izquierda y derecha para recorrer los destinos. El primero es el menú de Wii. Los canales se identifican mediante su código de cuatro caracteres. La televisión muestra el identificador completo. No abras un destino que no reconozcas.
5. Primera prueba sin salir de Marea: pulsa **A**, suelta el botón y pulsa **B** para cancelar. Repite y mantén **+** menos de un segundo. Al soltarlo se reinicia la confirmación. Verifica que B sigue cancelando.
6. Para abrir el destino elegido, pulsa **A**, suéltalo y mantén **+** durante 1,5 segundos. El intercambio de A y B se suspende dentro del selector. Una interrupción entre muestras de más de 300 ms reinicia la pulsación larga y una pausa de más de 750 ms cancela el selector. Una vez completada la confirmación, Marea detiene PAN y solicita el cambio de título.
7. Si la consola vuelve al menú o abre el canal, utiliza un mando físico. Para reconectar el móvil, abre Marea de nuevo y usa el código de la sesión nueva.

## Alcance técnico y límites

- La lista se lee al iniciar. Se filtran las familias de canales `00010001` y `00010002`, los códigos alfanuméricos y las entradas con entre una y cuatro vistas de ticket. La lista puede ser parcial. Sin entradas válidas, o si falla la lectura, solo se ofrece volver al menú. El teléfono no envía identificadores de títulos.
- Las llamadas [WII_LaunchTitle y WII_ReturnToMenu de libogc](https://github.com/devkitPro/libogc/blob/master/libogc/wiilaunch.c) usan los servicios normales de inicio de la consola y pueden actualizar sus datos de arranque. Esta beta no instala WAD, no parchea IOS ni reemplaza System Menu. No inicia discos.
- El receptor genera localmente un informe 0x33 con botones, dos puntos IR sintéticos y una postura fija. El selector usa los bits traducidos y la televisión presenta las coordenadas. Se comprobaron los formatos contra [botones](https://github.com/devkitPro/libogc/blob/master/gc/wiiuse/wiiuse.h) y [decodificación IR](https://github.com/devkitPro/libogc/blob/master/wiiuse/ir.c) de libogc. No se inyectan informes en el sistema.
- El bucle que atiende la red y el servidor vive dentro del DOL. Al ejecutar otro título ese bucle desaparece. Quitar el cierre de Bluetooth no conserva el servidor. [Fakemote](https://github.com/xerpi/fakemote) es un módulo cIOS para mandos USB. No proporciona el receptor PAN de Marea. El puente externo de la Beta 4 sigue como alternativa experimental.
- El selector, los informes locales y las interrupciones se prueban con entradas simuladas. El acceso a los canales instalados, el cambio de título, el emparejamiento, la respuesta de Safari y la latencia requieren verificación en Wii real. No se ha probado esta beta en Dolphin.
