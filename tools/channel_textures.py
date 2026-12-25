"""Build only the two TPL textures, never a channel or installable archive."""
from pathlib import Path
from struct import pack, unpack_from
from PIL import Image


def tiles(width, height):
    for top in range(0, height, 4):
        for left in range(0, width, 4):
            yield [(left+x, top+y) for y in range(4) for x in range(4)]


def texture(source, name, size):
    image = Image.open(source).convert('RGBA')
    width, height = image.size
    assert image.size == size and width % 4 == height % 4 == 0
    # One image, no palette. GX_TF_RGBA8 uses separate AR and GB planes per tile.
    data = bytearray(pack('>5I', 0x0020AF30, 1, 12, 20, 0))
    data.extend(pack('>HH6If4B', height, width, 6, 64, 0, 0, 1, 1, 0., 0, 0, 0, 0))
    data.extend(bytes(64-len(data)))
    for tile in tiles(width, height):
        pixels = [image.getpixel(xy) for xy in tile]
        for first, second in [(3, 0), (1, 2)]:
            for pixel in pixels:
                data.extend((pixel[first], pixel[second]))
    assert unpack_from('>HHII', data, 20) == (height, width, 6, 64)
    assert len(data) == 64 + width*height*4
    for y in range(height):
        for x in range(width):
            offset = 64 + (y//4 * (width//4) + x//4)*64 + (y%4*4 + x%4)*2
            rgba = tuple(data[offset+i] for i in (1, 32, 33, 0))
            assert rgba == image.getpixel((x, y))
    target = Path('dist/channel7') / (name + '.tpl')
    target.parent.mkdir(exist_ok=True, parents=True)
    target.write_bytes(data)
    print(target, len(data), 'bytes, pixel round trip OK')


if __name__ == '__main__':
    texture('pan/forwarder/icon.png', 'icon', (128, 48))
    texture('docs/banner7.png', 'banner', (608, 228))
