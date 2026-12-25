"""Run only the PowerPC final copy routine, stopping at Marea's entry point."""
from pathlib import Path
from struct import unpack_from,pack_into
from zipfile import ZipFile
import sys
from unicorn import Uc,UC_ARCH_PPC,UC_MODE_PPC32,UC_MODE_BIG_ENDIAN
from unicorn.ppc_const import UC_PPC_REG_3,UC_PPC_REG_PC
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/"pan/forwarder"))
from target import checked_image

with ZipFile(sys.argv[1]) as z:
    app=z.read("apps/marea-pan-stable/boot.dol")
    shortcut=z.read("apps/marea-acceso-stable/boot.dol")
digest=checked_image(app)
assert digest in shortcut
for idx,val in [(0,0),(18,0x90000000),(36,len(app)),(54,0x80003f00),(56,0)]:
    bad=bytearray(app)
    pack_into(">I",bad,idx*4,val)
    try:checked_image(bad)
    except ValueError:continue
    raise AssertionError(idx)
assert checked_image(app[:-1]+bytes([app[-1]^1]))!=digest
# First three instructions of transfer.S and final sync/isync/blr.
start=shortcut.index(bytes.fromhex("388000007ca3221480c50090"))
end=shortcut.index(bytes.fromhex("7c0004ac4c00012c4e800020"),start)+12
code=shortcut[start:end]
assert len(code)<=1024
cpu=Uc(UC_ARCH_PPC,UC_MODE_PPC32|UC_MODE_BIG_ENDIAN)
cpu.mem_map(0x80000000,0x1800000)
source=0x91000000
pc=source+((len(app)+31)&~31)
cpu.mem_map(source,0x900000)
cpu.mem_write(source,app)
cpu.mem_write(pc,code)
h=unpack_from(">64I",app)
cpu.mem_write(h[54],b"X"*h[55])
cpu.reg_write(UC_PPC_REG_3,source)
cpu.emu_start(pc,h[56],timeout=8000000,count=25000000)
assert cpu.reg_read(UC_PPC_REG_PC)==h[56]
for i in range(18):
    n=h[36+i]
    if n:assert cpu.mem_read(h[18+i],n)==app[h[i]:h[i]+n]
assert cpu.mem_read(h[54],h[55])==bytes(h[55])
print("PowerPC transfer, BSS, entry, digest and invalid DOL fixtures passed")
