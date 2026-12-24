import threading
from http.client import HTTPConnection
from menu import Receiver, ThreadingHTTPServer, frame

class Adapter:
    def reset_input_buffer(self): pass
    def write(self,data): self.data=data
    def readline(self,n): return b"W 1 0\n"

with ThreadingHTTPServer(("127.0.0.1",0),Receiver) as srv:
    srv.usb=Adapter()
    srv.route="/"+"f"*32
    srv.host="127.0.0.1:"+str(srv.server_port)
    srv.lock=threading.Lock()
    threading.Thread(target=srv.serve_forever,daemon=True).start()
    c=HTTPConnection(srv.host,timeout=3)
    def get(path,status):
        c.request("GET",path)
        resp=c.getresponse()
        assert resp.status==status,(resp.status,status)
        return resp.read()
    assert b"const bridge=true;" in get(srv.route,200)
    get("/invalid",404)
    get(srv.route+"/k/1/1001/2/0/0",400)
    assert get(srv.route+"/k/16/500/500/0/0",200)==b"[1,0,0,0]"
    assert srv.usb.data==b"M 16 500 500 0 0 0 0 0 0 0 0\n"
    get(srv.route+"/k/16384/800/300/-90/30/50/60/2",200)
    assert srv.usb.data==b"M 16384 800 300 -90 30 50 60 2 0 0 0\n"
    get(srv.route+"/k/0/500/500/0/0/0/0/3/45/-90/120",200)
    assert srv.usb.data==b"M 0 500 500 0 0 0 0 3 45 -90 120\n"
    get(srv.route+"/k/0/500/500/0/0/0/0/3/2001/0/0",400)
    srv.usb.readline=lambda n:b""
    get(srv.route+"/k/0/500/500/0/0",503)
    c.close()
    srv.shutdown()
print("HTTP bridge with simulated serial adapter passed")
