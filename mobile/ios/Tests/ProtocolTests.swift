import Foundation

@main struct ProtocolTests {
    static func main() {
        let endpoint = ControllerProtocol.endpoint("http://192.168.7.1/123456")!
        assert(ControllerProtocol.endpoint("http://192.168.7.1/123456/") != nil)
        for invalid in ["https://192.168.7.1/123456", "http://example.com/123456",
                        "http://192.168.7.1/12345", "http://user@192.168.7.1/123456",
                        "http://192.168.7.1:8080/123456", "http://192.168.7.1/123456?q=1",
                        "http://192.168.7.1/123456#fragment"] {
            assert(ControllerProtocol.endpoint(invalid) == nil, invalid)
        }
        var state = ControllerProtocol()
        // A tap entirely between network responses must still deliver press then release.
        assert(state.button(16, down: true))
        assert(state.button(16, down: true))
        assert(state.button(32, down: true))
        assert(state.button(16, down: false))
        assert(state.button(32, down: false))
        state.x = 900
        for mask in [16, 48, 32, 0] {
            assert(state.nextURL(endpoint).path == "/123456/k/" + String(mask) + "/900/500/0/0")
        }
        assert(state.transitions.isEmpty)
        state.x = -1; state.y = 1001; state.dx = -101; state.dy = 101
        assert(state.nextURL(endpoint).path == "/123456/k/0/0/1000/-100/100")
        for i in 0..<32 { assert(state.button(16, down: i % 2 == 0)) }
        assert(!state.button(16, down: true))
        assert(state.transitions.count == 32)
        state = ControllerProtocol()
        assert(state.nextURL(endpoint).path == "/123456/k/0/500/500/0/0")
        print("Controller protocol checks passed")
    }
}
