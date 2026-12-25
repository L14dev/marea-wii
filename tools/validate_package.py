from pathlib import Path
import os
from struct import unpack_from
from zipfile import ZipFile, ZIP_DEFLATED
import xml.etree.ElementTree as ET

version=os.environ.get('MAREA_VERSION','1.0-gamma.1')
package=os.environ.get('MAREA_PACKAGE','Marea-PAN-1.0-gamma.1-SD.zip')
sd=Path('pan/SD')
app=sd/'apps/marea-pan'
data=(app/'boot.dol').read_bytes()
h=unpack_from('>64I',data)
assert all(h[i]>=256 and h[i]+h[36+i]<=len(data) for i in range(18) if h[36+i])
assert any(h[18+i]<=h[56]<h[18+i]+h[36+i] for i in range(7))
assert Path('pan/index.html').read_text(encoding='utf8').encode() in data
assert ('MAREA PAN '+version).encode() in data
assert b'https://192.168.7.1' in data and b'sd:/marea-private/server.der' in data
assert b'MAREA  /  CANALES' in data and b'HID 33 local' in data
assert ET.parse(app/'meta.xml').findtext('version') == version
assert (app/'icon.png').read_bytes()[:8]==bytes([137,80,78,71,13,10,26,10])
Path('dist').mkdir(exist_ok=True)
with ZipFile(Path('dist')/package,'w',ZIP_DEFLATED) as archive:
    import hashlib
    shortcut=Path('pan/forwarder/boot.dol')
    raw=shortcut.read_bytes()
    assert hashlib.sha256(data).digest() in raw
    assert b'sd:/apps/marea-pan-gamma/boot.dol' in raw
    assert ET.parse('pan/forwarder/meta.xml').findtext('version') == version
    archive.write(shortcut,'apps/marea-acceso-gamma/boot.dol')
    archive.write('pan/forwarder/meta.xml','apps/marea-acceso-gamma/meta.xml')
    archive.write('pan/forwarder/icon.png','apps/marea-acceso-gamma/icon.png')
    archive.write('tools/provision_tls.py','Preparar-HTTPS-Gamma.py')
    archive.write('pan/mbedtls/LICENSE', 'apps/marea-pan-gamma/LICENSE-MbedTLS.txt')
    for file in [app/'boot.dol', app/'icon.png', app/'meta.xml', sd/'LICENCIAS-Marea-PAN.txt']:
        target = Path('apps/marea-pan-gamma')/file.name
        archive.write(file,target)
print('DOL y paquete SD validados; funcionamiento pendiente en hardware.')
