# Safari + Bluetooth PAN

Marea keeps the 0.5 receiver and all existing touch controls. The browser URL is served by the Wii over the phone's Bluetooth PAN address, so gameplay does not need WiFi or Internet.

## What Safari allows

`DeviceOrientationEvent` and `DeviceMotionEvent` are available only in a secure context. On iOS Safari, `requestPermission()` must be called from a user gesture; Marea's **Movimiento** button does that for both event types. The page uses orientation for pointer movement, acceleration magnitude for shake detection, **Centrar** for calibration, and the existing sensitivity slider.

The receiver accepts both `http://192.168.7.1/######` and `https://192.168.7.1/######`. HTTP remains useful for touch control and PAN diagnostics, but Safari will reject motion sensors there. A private IP is not treated like `localhost`.

## Why HTTPS is the hard part

The Wii's current lightweight HTTP server has no TLS stack or certificate provisioning. A self-signed certificate is not trusted by iOS Safari by default. For sensor access, the certificate chain must be trusted on the phone and the certificate must match the IP address (an IP Subject Alternative Name is required). The phone can then use the HTTPS URL over Bluetooth PAN with no Internet route.

There are two no-app alternatives:

1. Add a small HTTPS reverse proxy on another device reachable through PAN, using a CA certificate that the user explicitly installs and trusts in iOS. This keeps the Wii receiver unchanged, but the proxy device must be running.
2. Add TLS and a trusted certificate to the Wii receiver. This is a substantial memory/CPU and certificate-management change and is not included in 0.5.

Installing a CA/certificate profile is not installing an app, but it is still a user-approved iOS configuration change. Without either trusted HTTPS endpoint, Safari cannot provide motion sensors for a private PAN IP. No JavaScript or PWA wrapper can bypass that secure-context rule.

## Browser test

1. Pair the phone with the Wii and connect Bluetooth PAN.
2. Open the six-digit Marea URL.
3. Confirm touch buttons and RTT first.
4. If the URL is trusted HTTPS, press **Movimiento**, accept both permissions, hold the phone toward the TV, and press **Centrar**.
5. Test tilt, yaw, shake, button release, reconnect, and leaving Safari.

The web build cannot control the Wii System Menu or arbitrary original games. Those require a separate Wii-side integration and are not changed by browser sensor access.
