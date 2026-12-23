import SwiftUI
import CoreMotion

// Experimental companion. Create an iOS App target and include this file.
// CoreMotion supplies fused gyro/accelerometer attitude without browser HTTPS.
@MainActor final class Controller: ObservableObject {
    @Published var address = "http://192.168.7.1/123456"
    @Published var status = "Desconectado"
    @Published var sensitivity = 1.0
    private let motion = CMMotionManager()
    private var reference: CMAttitude?
    private var busy = false
    private var buttons = 0
    private var session: URLSession = {
        let config = URLSessionConfiguration.ephemeral
        config.timeoutIntervalForRequest = 1
        config.httpMaximumConnectionsPerHost = 1
        return URLSession(configuration: config)
    }()
    func center() { reference = nil }
    func button(_ mask: Int, down: Bool) {
        if down { buttons |= mask } else { buttons &= ~mask }
    }
    func start() {
        guard motion.isDeviceMotionAvailable else { status = "Sensores no disponibles"; return }
        guard let url = URL(string: address), url.scheme == "http",
              url.host == "192.168.7.1", url.path.range(of: #"^/[0-9]{6}$"#, options: .regularExpression) != nil
        else { status = "Introduce la URL exacta de la Wii"; return }
        motion.stopDeviceMotionUpdates()
        reference = nil
        motion.deviceMotionUpdateInterval = 1.0 / 60.0
        motion.startDeviceMotionUpdates(using: .xArbitraryZVertical, to: .main) { [weak self] sample, error in
            Task { @MainActor in
                guard let self, let sample else { return }
                self.sample(sample, endpoint: url)
            }
        }
    }
    private func sample(_ sample: CMDeviceMotion, endpoint: URL) {
        if reference == nil { reference = sample.attitude.copy() as? CMAttitude }
        guard let reference, let relative = sample.attitude.copy() as? CMAttitude else { return }
        relative.multiply(byInverseOf: reference)
        // Relative pointing drifts without an external optical reference. Recenter as needed.
        let x = Int(min(1000, max(0, 500 + relative.yaw * sensitivity * 700)))
        let y = Int(min(1000, max(0, 500 - relative.pitch * sensitivity * 700)))
        guard !busy else { return } // Drop old motion; next sensor sample is current.
        busy = true
        let url = endpoint.appendingPathComponent("k/\(buttons)/\(x)/\(y)/0/0")
        let start = ContinuousClock.now
        Task {
            defer { busy = false }
            do {
                let (_, response) = try await session.data(from: url)
                guard (response as? HTTPURLResponse)?.statusCode == 200 else { status = "URL rechazada"; return }
                status = "PAN · RTT \(start.duration(to: .now))"
            } catch { status = "Sin respuesta · reintentando" }
        }
    }
    func stop() { motion.stopDeviceMotionUpdates(); reference = nil; buttons = 0 }
}

@main struct MareaApp: App {
    @StateObject private var controller = Controller()
    @Environment(\.scenePhase) private var phase
    var body: some Scene {
        WindowGroup {
            VStack(spacing: 24) {
                Text("Marea Wii").font(.largeTitle)
                TextField("URL de la Wii", text: $controller.address)
                    .textInputAutocapitalization(.never).autocorrectionDisabled()
                Text(controller.status)
                Button("Conectar sensores") { controller.start() }
                Button("Recentrar") { controller.center() }
                Slider(value: $controller.sensitivity, in: 0.25...3)
                HStack {
                    control("A", 16)
                    control("B", 32)
                }
            }.padding()
            .onChange(of: phase) { _, value in if value != .active { controller.stop() } }
        }
    }
    private func control(_ title: String, _ mask: Int) -> some View {
        Text(title).font(.largeTitle).padding(30).background(.mint).clipShape(Circle())
            .gesture(DragGesture(minimumDistance: 0)
                .onChanged { _ in controller.button(mask, down: true) }
                .onEnded { _ in controller.button(mask, down: false) })
    }
}
