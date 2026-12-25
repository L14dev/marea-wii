"""Exercise provisioned credentials on a TLS memory transport, independent of Wii hardware."""
from pathlib import Path
import ssl, subprocess, sys, tempfile

from cryptography.hazmat.primitives import serialization as ser

def check(tmp):
    subprocess.run([sys.executable, str(Path(__file__).with_name("provision_tls.py").resolve())],
                   cwd=tmp, check=True)
    d = Path(tmp)/"marea-private"
    seeds = {f.read_bytes() for f in d.glob("r*.bin")}
    assert len(seeds)==128 and all(len(s)==64 for s in seeds)
    cert = ssl.DER_cert_to_PEM_cert((d/"server.der").read_bytes())
    key = ser.load_der_private_key((d/"key.der").read_bytes(),None)
    (d/"server.pem").write_bytes(cert.encode()+key.private_bytes(
        ser.Encoding.PEM,ser.PrivateFormat.TraditionalOpenSSL,ser.NoEncryption()))
    server = ssl.SSLContext(ssl.PROTOCOL_TLS_SERVER)
    server.maximum_version = ssl.TLSVersion.TLSv1_2
    server.set_ciphers("ECDHE-ECDSA-AES128-GCM-SHA256")
    server.load_cert_chain(d/"server.pem")
    client = ssl.SSLContext(ssl.PROTOCOL_TLS_CLIENT)
    client.load_verify_locations(cadata=ssl.DER_cert_to_PEM_cert((d/"root.cer").read_bytes()))
    incoming, outgoing = ssl.MemoryBIO(), ssl.MemoryBIO()
    a = client.wrap_bio(incoming,outgoing,server_hostname="192.168.7.1")
    b = server.wrap_bio(outgoing,incoming,server_side=True)
    for i in range(20):
        for peer in [a,b]:
            try:
                peer.do_handshake()
            except ssl.SSLWantReadError:
                pass
        if a.version() and b.version():
            break
    assert a.getpeercert(binary_form=True)==(d/"server.der").read_bytes()
    a.write(b"GET /ok HTTP/1.1\r\nHost: 192.168.7.1\r\n\r\n")
    assert b.read().startswith(b"GET /ok ")
    b.write(b"HTTP/1.1 200 OK\r\nContent-Length: 2\r\n\r\nOK")
    assert a.read().endswith(b"\r\n\r\nOK")
    helper = Path(tmp)/"Preparar-HTTPS-Gamma.py"
    helper.write_bytes(Path(__file__).with_name("provision_tls.py").read_bytes())
    app=Path(tmp)/"apps/marea-pan-gamma"
    app.mkdir(parents=True)
    (app/"boot.dol").touch()
    subprocess.run([sys.executable,str(helper)],check=True)
    assert seeds=={f.read_bytes() for f in d.glob("r*.bin")}
    assert a.getpeercert(binary_form=True)==(d/"server.der").read_bytes()
    for f in d.glob("r*.bin"):
        f.unlink()
    subprocess.run([sys.executable,str(helper)],check=True)
    refreshed={f.read_bytes() for f in d.glob("r*.bin")}
    assert len(refreshed)==128 and refreshed.isdisjoint(seeds)
    print(a.version(),a.cipher()[0],"memory BIO OK")

with tempfile.TemporaryDirectory() as tmp:
    check(tmp)
