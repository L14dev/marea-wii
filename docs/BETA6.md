# Marea PAN 1.0 Beta 6 · Interfaz y arranque desde la SD

El ZIP contiene **dos aplicaciones para Homebrew Channel**. Para empezar, abre **Marea PAN 1.0-beta.6** directamente. **Marea · Acceso SD** es una prueba opcional del cargador que podría usar un futuro canal. Ninguna de las dos instala un WAD ni crea un icono en el menú original de la consola.

## Instalación

1. Extrae el ZIP en la raíz de la SD. Si existe un `Preparar-HTTPS.py` de otra beta, guarda una copia del script anterior antes de sustituirlo. Conserva tu configuración privada de HTTPS y no restaures archivos aleatorios consumidos.
2. Comprueba que existen `apps/marea-pan-beta6/boot.dol` y `apps/marea-acceso/boot.dol`. Cada aplicación tiene su propio icono y metadatos. El primer DOL también funciona por separado.
3. Para el control táctil en PAN privado puedes usar HTTP. Para sensores, conserva la configuración HTTPS vigente de las betas 2 a 5 o ejecuta el asistente de este ZIP siguiendo la [guía de HTTPS](../README.md#movimiento-en-safari).
4. Abre Homebrew Channel, inicia Marea PAN 1.0-beta.6 y conecta el teléfono por Bluetooth PAN. Introduce en Safari la URL completa de la televisión. RESET cierra la aplicación.

## Qué probar en el móvil

- Pulsa **⌂ HOME**. Las tarjetas laterales recorren los destinos. La central selecciona el que ves. También puedes usar −, + y A. Los nombres se infieren del [código del título](https://wiibrew.org/wiki/Title_database) y los símbolos pertenecen a la interfaz de Marea. No se extraen los banners de los canales instalados.
- Comprueba en la TV el identificador completo. **B** cancela. Para solicitar la apertura mantén **+** durante 1,5 segundos. No abras destinos desconocidos. Al cambiar de aplicación finaliza PAN. Necesitarás otro mando para continuar.
- En **Ajustes**, cambia el aspecto entre Día y Noche. Ajusta el perfil, la zona muerta, la sensibilidad, el modo de movimiento y la asignación de A y B. Comprueba los valores al recargar la misma página. El navegador guarda las preferencias por origen, de modo que HTTP y HTTPS tienen ajustes separados. Los permisos de sensores se solicitan aparte.
- El puntero suaviza los desplazamientos si no has pedido reducir el movimiento. Tras cinco segundos sin actividad táctil, con los sensores desactivados, el mando espacia las consultas a unos 100 ms. Durante la pausa o con los ajustes abiertos usa unos 500 ms. Las pulsaciones siguen solicitando envío inmediato. El ahorro de batería y el retardo en una consola real no se han medido.

## Prueba opcional del acceso SD

Sal de Marea y abre **Marea · Acceso SD** en Homebrew Channel. Debe cargar la misma Beta 6. Si falta el ejecutable, si la SD no se puede montar o si el archivo no coincide, el acceso muestra un error. Vuelve a extraer ambos DOL del mismo paquete. El acceso comprueba el SHA-256 de la compilación exacta y no busca ejecutables alternativos ni descarga archivos.

La compilación valida las secciones del DOL y prueba la rutina de transferencia en un emulador de CPU PowerPC. Se verifican la copia de las secciones, la puesta a cero de la memoria BSS y la llegada al punto de entrada. Esta prueba no cubre el montaje de la SD, el cierre del sistema de ejecución de libogc ni el inicio completo en hardware. El acceso sigue siendo experimental.

## Límites

- El banner SVG del repositorio y el icono de Homebrew son recursos gráficos. Falta crear y validar un banner nativo de canal. Un [banner incorrecto puede bloquear el menú de Wii](https://wiibrew.org/wiki/Brick/Banner_brick). No se distribuye ningún WAD.
- El selector solicita el cambio de título mediante [libogc](https://github.com/devkitPro/libogc/blob/master/libogc/wiilaunch.c). El proceso que atiende la red no continúa tras el cambio. El acceso SD tampoco mantiene el servidor activo. No se ha modificado IOS, boot2 ni el menú original.
- Siguen pendientes las pruebas de la Beta 6 en Dolphin, Wii e iPhone físicos. El puente externo de la [Beta 4](BETA4.md) es un experimento separado.
