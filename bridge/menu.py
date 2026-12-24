"""Marea Beta 4. Local Bluetooth PAN to USB serial bridge for an original ESP32."""
import argparse
import ipaddress
import re
import secrets
import ssl
import threading
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path

PAGE = (Path(__file__).resolve().parents[1]/"pan/index.html").read_bytes().replace(
    b"const bridge=false;",b"const bridge=true;")
LIMITS = [(0,32767),(0,1000),(0,1000)]+[(-100,100)]*4+[(0,3)]+[(-2000,2000)]*3

def frame(payload):
    fields = payload.split("/")
    if len(fields)==5:
        fields.extend(["0","0","0"])
    if len(fields)==8:
        fields.extend(["0","0","0"])
    if len(fields)!=11 or any(not re.fullmatch(r"-?[0-9]{1,5}",s) for s in fields):
        raise ValueError
    nums = list(map(int,fields))
    if any(not low<=v<=high for v,(low,high) in zip(nums,LIMITS)):
        raise ValueError
    return ("M "+" ".join(map(str,nums))+"\n").encode()

class Receiver(BaseHTTPRequestHandler):
    protocol_version = "HTTP/1.1"
    def log_message(self,*args):
        pass
    def reply(self,status,data=b"",mime="application/json"):
        self.send_response(status)
        self.send_header("Content-Type",mime)
        self.send_header("Content-Length",str(len(data)))
        self.send_header("Cache-Control","no-store")
        self.send_header("Referrer-Policy","no-referrer")
        self.send_header("X-Frame-Options","DENY")
        self.end_headers()
        self.wfile.write(data)
    def do_GET(self):
        srv=self.server
        if self.headers.get("Host")!=srv.host or self.headers.get("Sec-Fetch-Site","none") not in ("same-origin","none"):
            return self.reply(403)
        if self.path==srv.route:
            return self.reply(200,PAGE,"text/html; charset=utf-8")
        prefix=srv.route+"/k/"
        if not self.path.startswith(prefix):
            return self.reply(404)
        try:
            data=frame(self.path[len(prefix):])
        except ValueError:
            return self.reply(400)
        with srv.lock:
            try:
                srv.usb.reset_input_buffer()
                srv.usb.write(data)
                answer=srv.usb.readline(48).strip()
            except OSError:
                return self.reply(503)
        if not re.fullmatch(rb"W [01] [01]",answer):
            return self.reply(503)
        self.reply(200,b"["+answer[2:3]+b","+answer[4:5]+b",0,0]")

def main():
    import serial
    parser=argparse.ArgumentParser()
    parser.add_argument("ip",type=ipaddress.IPv4Address,help="IPv4 privada del PC en PAN")
    parser.add_argument("port",help="Puerto USB del ESP32, por ejemplo COM4")
    parser.add_argument("--tls",nargs=2,metavar=("CERT_PEM","KEY_PEM"))
    args=parser.parse_args()
    if not any(args.ip in ipaddress.ip_network(n) for n in ("10.0.0.0/8","172.16.0.0/12","192.168.0.0/16")):
        parser.error("Se necesita una IPv4 privada de PAN")
    with serial.Serial(args.port,115200,timeout=.15,write_timeout=.15) as usb, ThreadingHTTPServer((str(args.ip),8765),Receiver) as server:
        server.usb=usb
        server.lock=threading.Lock()
        server.route="/"+secrets.token_hex(16)
        server.host=f"{args.ip}:8765"
        if args.tls:
            ctx=ssl.SSLContext(ssl.PROTOCOL_TLS_SERVER)
            ctx.load_cert_chain(*args.tls)
            server.socket=ctx.wrap_socket(server.socket,server_side=True)
        print(("https" if args.tls else "http")+"://"+server.host+server.route,flush=True)
        server.serve_forever()

if __name__=="__main__":
    main()
