# Compañero iOS experimental

Fuente SwiftUI para iOS 17 o posterior. No compilado: este equipo Windows no dispone de Xcode ni SDK de iOS. No hay IPA validado.

Crear un target App en Xcode e incluir MareaApp.swift. Añadir a Info.plist NSMotionUsageDescription (movimiento para apuntar), NSLocalNetworkUsageDescription (conectar con la Wii por Bluetooth PAN), y NSAppTransportSecurity con NSAllowsLocalNetworking=true. El acceso HTTP a una IP numérica puede requerir además NSAllowsArbitraryLoads=true según la versión de iOS; verificar en dispositivo y limitar siempre el destino a 192.168.7.1 como hace el código. Se necesita firma de desarrollo para instalar.

Conectar primero el PAN que funciona con 0.4. Introducir la URL de seis cifras que muestra la consola. Pulsar Conectar sensores y Recentrar sujetando el móvil hacia la TV. Usa actitud fusionada de CoreMotion a una frecuencia solicitada de 60 Hz; no es seguimiento óptico absoluto y puede derivar. Ejes, orientación horizontal, pulsaciones muy breves y comportamiento de red necesitan pruebas reales. A y B son controles de prueba; el mando táctil completo sigue en la web.

No se afirma que esta fuente resuelva por sí sola las restricciones ATS o que la sesión PAN del iPhone permita el tráfico: falta comprobarlo con firma, permisos y hardware.
