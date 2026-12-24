# Marea Wii

Usa tu iPhone como mando táctil en **Marea PAN**, una aplicación homebrew para Wii. La consola crea una red local por Bluetooth PAN y sirve el mando directamente a Safari. Una vez instalado, puedes jugar sin Wi-Fi, sin Internet y sin instalar una app en el teléfono.

**[Descargar Marea PAN 0.5 para la SD](https://github.com/L14dev/marea-wii/releases/download/pan-0.5-dev/Marea-PAN-0.5-dev-SD.zip)** · [Todas las versiones](https://github.com/L14dev/marea-wii/releases)

## ¿Qué versión elijo?

| Versión | Estado | Descarga |
| --- | --- | --- |
| **0.5 dev** | Probada en una Wii real. Recomendada para empezar. | [ZIP para SD](https://github.com/L14dev/marea-wii/releases/download/pan-0.5-dev/Marea-PAN-0.5-dev-SD.zip) |
| **1.0 beta 1** | Nueva versión de prueba. Se instala por separado y conserva la 0.5. | [ZIP para SD](https://github.com/L14dev/marea-wii/releases/download/pan-1.0-beta.1-51567320368-1/Marea-PAN-1.0-beta.1-SD.zip) |
| **0.6 browser** | Experimental. Compilación y paquete verificados. Pendiente de prueba en consola. | [ZIP para SD](https://github.com/L14dev/marea-wii/releases/download/pan-0.6-browser-51565893106-1/Marea-PAN-0.6-browser-SD.zip) |

Todas las versiones incluyen panel táctil, botones, cruceta y Nunchuk virtual. El mando funciona dentro de Marea. Al salir se cierra la conexión. El menú de Wii y los juegos comerciales todavía necesitan su propio mando.

## Marea PAN 1.0 beta 1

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

## Cómo empezar

Necesitas una Wii con Homebrew Channel, una tarjeta SD y un iPhone con Bluetooth y Safari.

1. Descarga el ZIP de la versión elegida. Si ya tienes Marea, guarda una copia de la carpeta `apps/marea-pan` antes de cambiar de versión.
2. Extrae el ZIP en la raíz de la SD. Para la beta comprueba que exista `apps/marea-pan-beta/boot.dol`. Las versiones anteriores usan `apps/marea-pan/boot.dol`.
3. Inserta la SD en la Wii y elige **Marea PAN 1.0-beta.1** o tu versión anterior en Homebrew Channel.
4. En el iPhone, abre **Ajustes → Bluetooth**, selecciona **Marea PAN** e introduce el PIN de la televisión si se solicita.
5. Cuando se abra la red PAN, escribe en Safari la dirección completa de la televisión, incluidos los seis dígitos finales. Desliza el dedo por el panel para mover el puntero.

Pulsa **RESET** en la consola para salir. Si reinicias Marea, vuelve a escribir la dirección que aparece en pantalla. El código cambia en cada sesión.

## ¿Puedo apuntar moviendo el iPhone?

Todavía no en estas descargas. El mando se sirve por HTTP y Safari requiere un contexto seguro para acceder a los sensores. La beta incorpora un modo experimental que usa la velocidad de giro y permite recentrar el puntero. Solo se ha probado con datos simulados. En Safari usa el panel táctil hasta que esté disponible HTTPS de confianza.

## Código y desarrollo

La rama principal conserva los archivos originales. Para consultar o compilar las versiones recientes, elige la rama correspondiente.

- [Código de Marea PAN 0.5](https://github.com/L14dev/marea-wii/tree/develop/pan-0.5)
- [Desarrollo de Safari y Bluetooth PAN 0.6](https://github.com/L14dev/marea-wii/tree/browser/0.6-safari)
- [Guía técnica de HTTPS y pruebas](https://github.com/L14dev/marea-wii/blob/beta/1.0/docs/SAFARI-BLUETOOTH-PAN.md)
- [Compilación y validación de 0.6 en GitHub Actions](https://github.com/L14dev/marea-wii/actions/runs/51565893106)

Marea utiliza [BTstack](https://github.com/bluekitchen/btstack) y lwIP. Consulta los avisos y condiciones de uso en `LICENCIAS-Marea-PAN.txt`, incluido en el paquete para SD.
