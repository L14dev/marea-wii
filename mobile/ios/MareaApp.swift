import SwiftUI
import CoreMotion

@MainActor final class Controller: ObservableObject {
    @Published var address = "http://192.168.7.1/123456"
    @Published var status = "Desconectado"
    @Published var sensitivity = 1.0
    @Published private(set) var running = false
    @Published private(set) var stopping = false
    private let motion = CMMotionManager()
    private var reference: CMAttitude?
    private var state = ControllerProtocol()
    private var endpoint: URL?
    private var sender: Task<Void, Never>?
    private var generation = 0
    private let session: URLSession = {
        let config = URLSessionConfiguration.ephemeral
        config.timeoutIntervalForRequest = 1
        config.timeoutIntervalForResource = 2
        config.httpMaximumConnectionsPerHost = 1
        config.requestCachePolicy = .reloadIgnoringLocalCacheData
        return URLSession(configuration: config)
    }()

    func center() { reference = nil }
    func button(_ mask: Int, down: Bool) {
        guard running else { return }
        if !state.button(mask, down: down) { stop(message: "Cola llena; vuelve a conectar") }
    }
    func stick(_ value: CGSize) {
        guard running else { return }
        state.dx = Int(min(100, max(-100, value.width * 2)))
        state.dy = Int(min(100, max(-100, -value.height * 2)))
    }
    func start() {
        guard !running, !stopping else { return }
        guard let url = ControllerProtocol.endpoint(address) else {
            status = "Introduce la URL de seis cifras de la Wii"; return
        }
        guard motion.isDeviceMotionAvailable else { status = "Sensores no disponibles"; return }
        generation += 1
        let current = generation
        state = ControllerProtocol()
        reference = nil
        endpoint = url
        running = true
        status = "Conectando…"
        motion.deviceMotionUpdateInterval = 1.0 / 60.0
        motion.startDeviceMotionUpdates(using: .xArbitraryZVertical, to: .main) { [weak self] sample, error in
            Task { @MainActor in
                guard let self, self.running, self.generation == current else { return }
                if error != nil { self.stop(message: "Error de sensores"); return }
                guard let sample else { return }
                if self.reference == nil { self.reference = sample.attitude.copy() as? CMAttitude }
                guard let reference = self.reference,
                      let relative = sample.attitude.copy() as? CMAttitude else { return }
                relative.multiply(byInverseOf: reference)
                self.state.x = Int(min(1000, max(0, 500 + relative.yaw * self.sensitivity * 700)))
                self.state.y = Int(min(1000, max(0, 500 - relative.pitch * self.sensitivity * 700)))
            }
        }
        // Serialize requests; preserve button transitions and sample fresh motion before each send.
        sender = Task { [weak self] in
            while !Task.isCancelled {
                guard let self, self.running, self.generation == current else { return }
                let packet = self.state.nextURL(url)
                let start = ContinuousClock.now
                do {
                    let (_, response) = try await self.session.data(from: packet)
                    guard self.generation == current else { return }
                    guard (response as? HTTPURLResponse)?.statusCode == 200 else {
                        self.stop(message: "URL rechazada; comprueba el código"); return
                    }
                    self.status = "PAN · RTT " + String(describing: start.duration(to: .now))
                } catch {
                    guard self.generation == current else { return }
                    self.stop(message: "Sin respuesta; vuelve a conectar"); return
                }
                try? await Task.sleep(for: .milliseconds(17))
            }
        }
    }
    func stop(message: String = "Desconectado") {
        guard running else { return }
        running = false
        stopping = true
        generation += 1
        motion.stopDeviceMotionUpdates()
        reference = nil
        let previousSender = sender
        sender = nil
        previousSender?.cancel()
        let destination = endpoint
        endpoint = nil
        state = ControllerProtocol()
        status = "Liberando controles…"
        Task {
            // Wait for the old request before sending a best-effort neutral packet.
            await previousSender?.value
            var neutral = ControllerProtocol()
            var released = false
            if let destination {
                if let (_, response) = try? await session.data(from: neutral.nextURL(destination)) {
                    released = (response as? HTTPURLResponse)?.statusCode == 200
                }
            }
            stopping = false
            status = released ? message : message + " · liberación sin confirmar"
        }
    }
}

struct HoldControl: View {
    let title: String
    let action: (Bool) -> Void
    @GestureState private var pressed = false
    var body: some View {
        Text(title).font(.title2.bold()).frame(minWidth: 48, minHeight: 48)
            .background(pressed ? Color.orange : Color.mint).foregroundStyle(.black)
            .clipShape(RoundedRectangle(cornerRadius: 16))
            .accessibilityLabel(title)
            .gesture(DragGesture(minimumDistance: 0).updating($pressed) { _, state, _ in state = true })
            .onChange(of: pressed) { _, down in action(down) }
            .onDisappear { action(false) }
    }
}

@main struct MareaApp: App {
    @StateObject private var controller = Controller()
    @Environment(\.scenePhase) private var phase
    var body: some Scene {
        WindowGroup {
            ScrollView {
                VStack(spacing: 16) {
                    Text("Marea Wii · 0.6 experimental").font(.title2.bold())
                    TextField("URL de la Wii", text: $controller.address)
                        .textInputAutocapitalization(.never).autocorrectionDisabled()
                        .keyboardType(.URL).textFieldStyle(.roundedBorder)
                        .disabled(controller.running || controller.stopping)
                    Text(controller.status).font(.caption)
                    HStack {
                        Button(controller.running ? "Desconectar" : "Conectar sensores") {
                            if controller.running { controller.stop() } else { controller.start() }
                        }.disabled(controller.stopping)
                        Button("Recentrar") { controller.center() }
                    }.buttonStyle(.bordered)
                    Text("Sensibilidad")
                    Slider(value: $controller.sensitivity, in: 0.25...3)
                    VStack(spacing: 10) {
                        control("↑", 1)
                        HStack { control("←", 4); control("↓", 2); control("→", 8) }
                        HStack { control("A", 16); control("B", 32) }
                        HStack { control("−", 64); control("HOME", 128); control("+", 256) }
                        HStack { control("1", 512); control("2", 1024); control("Agitar", 8192) }
                        HStack { control("C", 2048); control("Z", 4096) }
                        Text("Stick Nunchuk").font(.caption)
                        Circle().fill(.gray.opacity(0.3)).frame(width: 140, height: 140)
                            .overlay(Text("Arrastra"))
                            .gesture(DragGesture(minimumDistance: 0)
                                .onChanged { controller.stick($0.translation) }
                                .onEnded { _ in controller.stick(.zero) })
                            .onDisappear { controller.stick(.zero) }
                    }.disabled(!controller.running)
                    Text("Sujeta el iPhone en vertical y pulsa Recentrar. Ejes y PAN pendientes de pruebas en hardware.")
                        .font(.caption).foregroundStyle(.secondary)
                }.padding()
            }.onChange(of: phase) { _, value in if value != .active { controller.stop() } }
        }
    }
    private func control(_ title: String, _ mask: Int) -> some View {
        HoldControl(title: title) { controller.button(mask, down: $0) }
    }
}
