"""Run privately on a PC with Python and cryptography. Never include these files in a release."""
import secrets
from datetime import datetime, timedelta, timezone
from ipaddress import ip_address
from pathlib import Path
from cryptography import x509
from cryptography.hazmat.primitives import hashes, serialization as ser
from cryptography.hazmat.primitives.asymmetric import ec
from cryptography.x509.oid import NameOID, ExtendedKeyUsageOID

out = Path("marea-private")
out.mkdir(mode=0o700, exist_ok=False)
now = datetime.now(timezone.utc)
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
print("SHA256 root.cer", ca.fingerprint(hashes.SHA256()).hex(":"))
