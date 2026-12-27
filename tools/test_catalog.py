"""Exercise the actual directory reader with synthetic names and cache bytes."""
from pathlib import Path
from tempfile import TemporaryDirectory
import subprocess
import sys

with TemporaryDirectory() as root:
    root=Path(root)
    for name in ('wbfs/A folder [TST001]/TST001.wbfs','wbfs/TST002.wbfs',
                 'wbfs/TST003.WBFS','games/GC example [GCT001]/game.iso',
                 'games/Incorrect [BAD001]/wrong.iso','wbfs/invalid.wbfs'):
        path=root/name
        path.parent.mkdir(exist_ok=True,parents=True)
        path.write_bytes(b'x')
    cache=root/'apps/usbloader_gx/cache'
    cache.mkdir(parents=True)
    (cache/'WII.cache').write_bytes((1282).to_bytes(4,'big')+b'TST002'+bytes(26)+b'Beta'+bytes(328))
    (cache/'GAMECUBE.cache').write_bytes(b'invalid')
    before={p:p.read_bytes() for p in root.rglob('*') if p.is_file()}
    subprocess.run([sys.argv[1],str(root)],check=True)
    assert before=={p:p.read_bytes() for p in root.rglob('*') if p.is_file()}
