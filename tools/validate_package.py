from pathlib import Path
import os
from struct import unpack_from
from zipfile import ZipFile, ZIP_DEFLATED
import xml.etree.ElementTree as ET

version=os.environ.get('MAREA_VERSION','1.0.1')
package=os.environ.get('MAREA_PACKAGE','Marea-PAN-1.0.1-SD.zip')
sd=Path('pan/SD')
app=sd/'apps/marea-pan'
data=(app/'boot.dol').read_bytes()
h=unpack_from('>64I',data)
assert all(h[i]>=256 and h[i]+h[36+i]<=len(data) for i in range(18) if h[36+i])
assert any(h[18+i]<=h[56]<h[18+i]+h[36+i] for i in range(7))
lab=os.environ.get('MAREA_WPAD')=='1'
menu=os.environ.get('MAREA_MENU')=='1'
page=Path('pan/index.html').read_text(encoding='utf8')
if menu:
    assert lab and version=='1.1.0-alpha2' and package=='Marea-Menu-1.1.0-alpha2-SD.zip'
    page=Path('pan/menu/index.html').read_text(encoding='utf8')
    assert version in page and b'MAREA  /  CATALOGO GX' in data and b'GAMECUBE' in data
    assert b'Catalogo GX' in data and b'SOLO LECTURA' in data
elif lab:
    assert version=='1.1.0-alpha1' and package=='Marea-WPAD-1.1.0-alpha1-SD.zip'
    page=page.replace('1.0.1',version).replace("'Móvil local'","'WPAD local'")
assert page.encode() in data
assert ('MAREA PAN '+version).encode() in data
assert b'https://192.168.7.1' in data and b'sd:/marea-private/server.der' in data
assert b'MAREA  /  CANALES' in data
if lab:
    assert b'WPAD TEST PASS' in data and b'WPAD LOCAL' in data and b'HID 33 local' not in data
else:
    assert b'HID 33 local' in data and b'WPAD TEST PASS' not in data
assert ET.parse(app/'meta.xml').findtext('version') == version
assert (app/'icon.png').read_bytes()[:8]==bytes([137,80,78,71,13,10,26,10])
Path('dist').mkdir(exist_ok=True)
if lab:
    folder='apps/marea-menu-alpha2/' if menu else 'apps/marea-wpad-alpha1/'
    with ZipFile(Path('dist')/package,'w',ZIP_DEFLATED) as archive:
        if menu:
            archive.write('pan/menu/gx_scroll.h',folder+'LICENSE-GX-scroll.txt')
            archive.write('docs/MENU-1.1.md',folder+'LEEME.md')
        for file in [app/'boot.dol',app/'icon.png',app/'meta.xml',sd/'LICENCIAS-Marea-PAN.txt']:
            archive.write(file,folder+file.name)
        for path,name in [('mbedtls/LICENSE','MbedTLS'),('ogc-src/LICENSE','libogc'),
                          ('ogc-src/wiiuse/license_libogc.txt','wiiuse')]:
            archive.write('pan/'+path,folder+'LICENSE-'+name+'.txt')
        archive.writestr(folder+'WPAD.txt', 'Marea: adaptacion de libogc v3.2.1 (WPAD, wiiuse), con transporte local, arranque privado y calibracion inicializada.\n'
            'Se conserva la excepcion de enlace de wiiuse. Fuentes y cambios:\n'
            'https://github.com/devkitPro/libogc/archive/959871c08ed80d1a63b258bc207218623ea1b0e5.zip\n'
            f'https://github.com/L14dev/marea-wii/tree/pan-{version}/pan/wpad\n')
    print('DOL y paquete experimental WPAD validados.')
    raise SystemExit(0)
with ZipFile(Path('dist')/package,'w',ZIP_DEFLATED) as archive:
    import hashlib
    shortcut=Path('pan/forwarder/boot.dol')
    raw=shortcut.read_bytes()
    assert hashlib.sha256(data).digest() in raw
    assert b'sd:/apps/marea-pan-stable/boot.dol' in raw
    assert ET.parse('pan/forwarder/meta.xml').findtext('version') == version
    archive.write(shortcut,'apps/marea-acceso-stable/boot.dol')
    archive.write('pan/forwarder/meta.xml','apps/marea-acceso-stable/meta.xml')
    archive.write('pan/forwarder/icon.png','apps/marea-acceso-stable/icon.png')
    archive.write('tools/provision_tls.py','Preparar-HTTPS-1.0.py')
    archive.write('pan/mbedtls/LICENSE', 'apps/marea-pan-stable/LICENSE-MbedTLS.txt')
    for file in [app/'boot.dol', app/'icon.png', app/'meta.xml', sd/'LICENCIAS-Marea-PAN.txt']:
        target = Path('apps/marea-pan-stable')/file.name
        archive.write(file,target)
print('DOL y paquete SD validados; funcionamiento pendiente en hardware.')
