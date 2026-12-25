"""Only build a shortcut to the exact, known Marea image produced in this job."""
import hashlib
from pathlib import Path
from struct import unpack_from
import sys

def checked_image(data):
    if not 256 <= len(data) <= 8*1024*1024:
        raise ValueError("Invalid size")
    h=unpack_from(">64I",data)
    ranges=[]
    entry_ok=False
    def add(address,size):
        end=address+size
        if address < 0x80004000-256 or end > 0x81700000 or address%4:
            raise ValueError("Destination outside Marea memory")
        if any(address < b and a < end for a,b in ranges):
            raise ValueError("Overlapping sections")
        ranges.append((address,end))
    for i in range(18):
        offset,addr,size=h[i],h[18+i],h[36+i]
        if not size:continue
        if offset<256 or offset+size>len(data):raise ValueError("Invalid section")
        add(addr,size)
        if i<7 and addr<=h[56]<addr+size:entry_ok=True
    if h[55]:add(h[54],h[55])
    if not entry_ok or h[56]%4:raise ValueError("Invalid entry point")
    return hashlib.sha256(data).digest()

if __name__=="__main__":
    data=Path(sys.argv[1]).read_bytes()
    digest=checked_image(data)
    if b"MAREA PAN 1.0-gamma.1" not in data:raise ValueError("Wrong Marea version")
    Path(sys.argv[2]).write_text(f"static const unsigned target_size={len(data)};\n"
        +"static const unsigned char target_sha256[32]={"+",".join(map(str,digest))+"};\n")
