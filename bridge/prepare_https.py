"""Create private HTTPS credentials for the PC bridge, separate from the Wii SD."""
import argparse
import ipaddress
from datetime import datetime, timedelta, timezone
from pathlib import Path
from cryptography import x509
from cryptography.hazmat.primitives import hashes, serialization as ser
from cryptography.hazmat.primitives.asymmetric import ec
from cryptography.x509.oid import NameOID, ExtendedKeyUsageOID

parser = argparse.ArgumentParser()
parser.add_argument("ip",type=ipaddress.IPv4Address)
ip = parser.parse_args().ip
if not any(ip in ipaddress.ip_network(n) for n in ("10.0.0.0/8","172.16.0.0/12","192.168.0.0/16")):
    parser.error("Se necesita una IPv4 privada de PAN")
folder=Path("marea-private")/("bridge-"+str(ip))
folder.mkdir(mode=0o700,parents=True,exist_ok=False)
now=datetime.now(timezone.utc)
issuer=x509.Name([x509.NameAttribute(NameOID.COMMON_NAME,"Marea USB "+str(ip))])
signer=ec.generate_private_key(ec.SECP256R1())
key=ec.generate_private_key(ec.SECP256R1())

def certificate(pair,root):
    name=issuer if root else x509.Name([x509.NameAttribute(NameOID.COMMON_NAME,str(ip))])
    b=(x509.CertificateBuilder().subject_name(name).issuer_name(issuer)
       .public_key(pair.public_key()).serial_number(x509.random_serial_number())
       .not_valid_before(now-timedelta(minutes=5)).not_valid_after(now+timedelta(days=90))
       .add_extension(x509.BasicConstraints(root,0 if root else None),True)
       .add_extension(x509.KeyUsage(not root,False,False,False,False,root,root,None,None),True)
       .add_extension(x509.SubjectKeyIdentifier.from_public_key(pair.public_key()),False)
       .add_extension(x509.AuthorityKeyIdentifier.from_issuer_public_key(signer.public_key()),False))
    if not root:
        b=b.add_extension(x509.SubjectAlternativeName([x509.IPAddress(ip)]),False)
        b=b.add_extension(x509.ExtendedKeyUsage([ExtendedKeyUsageOID.SERVER_AUTH]),False)
    return b.sign(signer,hashes.SHA256())

root=certificate(signer,True)
(folder/'root.cer').write_bytes(root.public_bytes(ser.Encoding.DER))
(folder/'server.pem').write_bytes(certificate(key,False).public_bytes(ser.Encoding.PEM))
(folder/'key.pem').write_bytes(key.private_bytes(ser.Encoding.PEM,ser.PrivateFormat.PKCS8,ser.NoEncryption()))
print("Solo para el iPhone:",folder/'root.cer')
print("SHA256",root.fingerprint(hashes.SHA256()).hex(":"))
print("Opciones para menu.py: --tls",folder/'server.pem',folder/'key.pem')
