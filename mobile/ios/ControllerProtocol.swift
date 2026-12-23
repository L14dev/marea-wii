import Foundation

struct ControllerProtocol {
    private(set) var buttons = 0
    private(set) var transitions: [Int] = []
    var x = 500, y = 500, dx = 0, dy = 0

    static func endpoint(_ address: String) -> URL? {
        guard let url = URL(string: address), url.scheme == "http",
              url.host == "192.168.7.1", url.port == nil || url.port == 80,
              url.user == nil, url.password == nil, url.query == nil, url.fragment == nil,
              url.path.range(of: #"^/[0-9]{6}/?$"#, options: .regularExpression) != nil
        else { return nil }
        return url
    }

    mutating func button(_ mask: Int, down: Bool) -> Bool {
        let next = down ? buttons | mask : buttons & ~mask
        guard next != buttons else { return true }
        guard transitions.count < 32 else { return false }
        buttons = next
        transitions.append(next)
        return true
    }

    mutating func nextURL(_ endpoint: URL) -> URL {
        let mask = transitions.isEmpty ? buttons : transitions.removeFirst()
        let parts = [mask, min(1000, max(0, x)), min(1000, max(0, y)),
                     min(100, max(-100, dx)), min(100, max(-100, dy))]
        return endpoint.appendingPathComponent("k/" + parts.map(String.init).joined(separator: "/"))
    }
}
