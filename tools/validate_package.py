from pathlib import Path
from struct import unpack_from
from zipfile import ZipFile, ZIP_DEFLATED
import xml.etree.ElementTree as ET

sd=Path('pan/SD')
app=sd/'apps/marea-pan'
data=(app/'boot.dol').read_bytes()
h=unpack_from('>64I',data)
assert all(h[i]>=256 and h[i]+h[36+i]<=len(data) for i in range(18) if h[36+i])
assert any(h[18+i]<=h[56]<h[18+i]+h[36+i] for i in range(7))
assert Path('pan/index.html').read_bytes() in data
assert b'MAREA PAN 0.5-dev' in data
ET.parse(app/'meta.xml')
assert (app/'icon.png').read_bytes()[:8]==bytes([137,80,78,71,13,10,26,10])
Path('dist').mkdir(exist_ok=True)
with ZipFile('dist/Marea-PAN-0.5-dev-SD.zip','w',ZIP_DEFLATED) as archive:
    for file in sd.rglob('*'):
        if file.is_file(): archive.write(file,file.relative_to(sd))
print('DOL y paquete SD validados; funcionamiento pendiente en hardware.')
