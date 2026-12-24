import socket, ssl, subprocess, sys, tempfile
from pathlib import Path

with tempfile.TemporaryDirectory() as tmp, socket.socket() as listener:
    sd = Path(tmp)/"sd:"
    sd.mkdir()
    subprocess.run([sys.executable,str(Path(__file__).with_name("provision_tls.py").resolve())],cwd=sd,check=True)
    d = sd/"marea-private"
    client = ssl.SSLContext(ssl.PROTOCOL_TLS_CLIENT)
    client.load_verify_locations(cadata=(d/"root.cer").read_bytes())
    listener.bind(("127.0.0.1",0))
    listener.listen()
    with socket.create_connection(listener.getsockname(),10) as raw:
        peer,_ = listener.accept()
        with peer, subprocess.Popen([sys.argv[1]],cwd=tmp,stdin=peer,stdout=peer) as server:
            peer.close()
            with client.wrap_socket(raw,server_hostname="192.168.7.1") as tls:
                assert tls.getpeercert(binary_form=True)==(d/"server.der").read_bytes()
                tls.sendall(b"GET /ok HTTP/1.1\r\nHost: 192.168.7.1\r\n\r\n")
                assert tls.recv(200).endswith(b"\r\n\r\nOK")
                print(tls.version(), tls.cipher()[0], "Mbed TLS socket OK")
            assert server.wait(timeout=5)==0
    assert not (d/"r000.bin").exists()
    for seed in d.glob("r*.bin"):
        seed.unlink()
    fail = subprocess.run([sys.argv[1]],cwd=tmp,stdin=subprocess.DEVNULL,capture_output=True,timeout=5)
    assert fail.returncode!=0 and b"sin semillas" in fail.stderr
