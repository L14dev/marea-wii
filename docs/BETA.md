## Marea PAN 1.0 beta 1

Extrae el ZIP en la raíz de la SD. La beta se instala en `apps/marea-pan-beta` y conserva `apps/marea-pan`. Abre Marea PAN 1.0-beta.1 desde Homebrew Channel, conecta Bluetooth PAN y abre en Safari la URL de la tele.

- Cada pulsación en cola conserva sus coordenadas y los ejes del Nunchuk.
- El receptor permite reutilizar la conexión HTTP para los controles. Pendiente medir el efecto en la latencia.
- El modo experimental de giroscopio integra la velocidad angular, filtra el ruido y descarta intervalos largos. Solo se ha probado con eventos simulados.

**En Safari usa el control táctil.** Este DOL sirve HTTP. Los sensores requieren HTTPS de confianza, todavía pendiente en Wii. Sin pruebas en consola o emulador de esta beta. Solo controla Marea dentro de Homebrew.
