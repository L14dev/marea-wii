from pathlib import Path
import os
from struct import unpack_from
from zipfile import ZipFile, ZIP_DEFLATED
import xml.etree.ElementTree as ET

version=os.environ.get('MAREA_VERSION','0.6-browser')
package=os.environ.get('MAREA_PACKAGE','Marea-PAN-0.6-browser-SD.zip')
sd=Path('pan/SD')
app=sd/'apps/marea-pan'
data=(app/'boot.dol').read_bytes()
h=unpack_from('>64I',data)
assert all(h[i]>=256 and h[i]+h[36+i]<=len(data) for i in range(18) if h[36+i])
assert any(h[18+i]<=h[56]<h[18+i]+h[36+i] for i in range(7))
assert Path('pan/index.html').read_text(encoding='utf8').encode() in data
assert ('MAREA PAN '+version).encode() in data
assert ET.parse(app/'meta.xml').findtext('version') == version
assert (app/'icon.png').read_bytes()[:8]==bytes([137,80,78,71,13,10,26,10])
Path('dist').mkdir(exist_ok=True)
with ZipFile(Path('dist')/package,'w',ZIP_DEFLATED) as archive:
    for file in [app/'boot.dol', app/'icon.png', app/'meta.xml', sd/'LICENCIAS-Marea-PAN.txt']:
        archive.write(file,file.relative_to(sd))
print('DOL y paquete SD validados; funcionamiento pendiente en hardware.')
