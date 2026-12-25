"""Run privately on a PC with Python and cryptography. Never include these files in a release."""
import secrets
from cryptography.exceptions import InvalidSignature
import sys
from datetime import datetime, timedelta, timezone
from ipaddress import ip_address
from pathlib import Path
from cryptography import x509
from cryptography.hazmat.primitives import hashes, serialization as ser
from cryptography.hazmat.primitives.asymmetric import ec
from cryptography.x509.oid import NameOID, ExtendedKeyUsageOID

now = datetime.now(timezone.utc)
installer = Path(__file__).name == "Preparar-HTTPS-Gamma.py"
base = Path(__file__).resolve().parent if installer else Path.cwd()
out = base / "marea-private"
if installer:
    if not (base / "apps/marea-pan-gamma/boot.dol").is_file():
        sys.exit("Extrae el ZIP completo en la raiz de la SD antes de ejecutar.")
    if out.exists():
        if out.is_symlink() or not all((out/f).is_file() for f in ("server.der","key.der")):
            sys.exit("Configuracion incompleta. No se modifico ninguna clave.")
        cert = x509.load_der_x509_certificate((out/"server.der").read_bytes())
        key = ser.load_der_private_key((out/"key.der").read_bytes(), None)
        def pub(k):
            return k.public_bytes(ser.Encoding.DER,ser.PublicFormat.SubjectPublicKeyInfo)
        if pub(key.public_key()) != pub(cert.public_key()):
            sys.exit("El certificado y la clave no coinciden.")
        ips = cert.extensions.get_extension_for_class(x509.SubjectAlternativeName).value
        if ip_address("192.168.7.1") not in ips.get_values_for_type(x509.IPAddress):
            sys.exit("IP de certificado incorrecta.")
        if not cert.not_valid_before_utc <= now < cert.not_valid_after_utc:
            sys.exit("Revisa el reloj o renueva el certificado.")
        root_path = out / "root.cer"
        if root_path.is_file():
            ca = x509.load_der_x509_certificate(root_path.read_bytes())
            try:
                cert.verify_directly_issued_by(ca)
            except (ValueError, InvalidSignature):
                sys.exit("root.cer no corresponde al servidor. No instales ese perfil.")
        print("Dias de vigencia:", (cert.not_valid_after_utc-now).days)
        paths = [out/f"r{i:03d}.bin" for i in range(128)]
        remaining = sum(f.is_file() and f.stat().st_size==64 for f in paths)
        if not any(f.exists() for f in paths):
            for f in paths:
                with f.open("xb") as seed:
                    seed.write(secrets.token_bytes(64))
            remaining = 128
        if not remaining:
            sys.exit("No hay semillas validas. Revisa la SD.")
        print("Certificado conservado hasta",cert.not_valid_after_utc,"Semillas:",remaining)
        if (out/"root.cer").is_file():
            print("SHA256 root.cer",x509.load_der_x509_certificate((out/"root.cer").read_bytes()).fingerprint(hashes.SHA256()).hex(":"))
        sys.exit(0)
out.mkdir(mode=0o700, exist_ok=False)
issuer = x509.Name([x509.NameAttribute(NameOID.COMMON_NAME, "Marea PAN local")])
root = ec.generate_private_key(ec.SECP256R1())
server = ec.generate_private_key(ec.SECP256R1())

def issue(key, ca):
    subject = issuer if ca else x509.Name([x509.NameAttribute(NameOID.COMMON_NAME, "192.168.7.1")])
    builder = (x509.CertificateBuilder().subject_name(subject).issuer_name(issuer)
               .public_key(key.public_key()).serial_number(x509.random_serial_number())
               .not_valid_before(now - timedelta(minutes=5))
               .not_valid_after(now + timedelta(days=365 if ca else 90))
               .add_extension(x509.BasicConstraints(ca, 0 if ca else None), critical=True)
               .add_extension(x509.KeyUsage(not ca, False, False, False, False, ca, ca, None, None), True)
               .add_extension(x509.SubjectKeyIdentifier.from_public_key(key.public_key()), False)
               .add_extension(x509.AuthorityKeyIdentifier.from_issuer_public_key(root.public_key()), False))
    if not ca:
        builder = (builder.add_extension(x509.SubjectAlternativeName([x509.IPAddress(ip_address("192.168.7.1"))]), False)
                   .add_extension(x509.ExtendedKeyUsage([ExtendedKeyUsageOID.SERVER_AUTH]), False))
    return builder.sign(root, hashes.SHA256())

# Discard CA signing key when this process exits.
ca = issue(root, True)
(out / "root.cer").write_bytes(ca.public_bytes(ser.Encoding.DER))
(out / "server.der").write_bytes(issue(server, False).public_bytes(ser.Encoding.DER))
(out / "key.der").write_bytes(server.private_bytes(ser.Encoding.DER, ser.PrivateFormat.TraditionalOpenSSL, ser.NoEncryption()))
for i in range(128):
    (out / f"r{i:03d}.bin").write_bytes(secrets.token_bytes(64))
if installer:
    print("Servidor listo: https://192.168.7.1/ (introduce el codigo de la TV).")
    print("Para el iPhone usa solo marea-private/root.cer. No compartas la carpeta.")
print("SHA256 root.cer", ca.fingerprint(hashes.SHA256()).hex(":"))
