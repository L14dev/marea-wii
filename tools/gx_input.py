"""Prepare an isolated input test in CI. No GX application startup or loader."""
from pathlib import Path
import subprocess
import sys

gx=Path(sys.argv[1])
out=Path(sys.argv[2])
rev=subprocess.check_output(['git','-C',gx,'rev-parse','HEAD'],text=True).strip()
assert rev=='e25c4f3501ed957b7db73f79c51fdf00715ab2e2'
def read(path):
    return (gx/'source'/path).read_text(encoding='utf8')
def part(text,start,end):
    a=text.index(start)
    return text[a:text.index(end,a)]

out.mkdir(exist_ok=True)
gui=read('GUI/gui.h')
scroll=read('GUI/gui_scrollbar.cpp')
input_cpp=read('input.cpp')
trigger=read('GUI/gui_trigger.cpp')
assert trigger.count('#include "gui.h"')==1
header='\n'.join([
    '#include <gccore.h>\n#include <wiiuse/wpad.h>\n#include <string.h>',
    read('libs/libdrc/wiidrc.h'),
    part(gui,'#define SCROLL_INITIAL_DELAY','#define PAGESIZE'),
    part(gui,'enum\n{\n\tTRIGGER_SIMPLE','//!Primary GUI class'),
    trigger.replace('#include "gui.h"',''),
    part(read('usbloader/disc.h'),'struct discHdr\n','/* Prototypes */'),
    part(read('cache/cache.hpp'),'#define GAME_HEADER_CACHE_VERSION','void ResetGameHeaderCache'),
])
methods='\n'.join([
    part(input_cpp,'GuiTrigger userInput[4];','static int rumbleCount'),
    part(input_cpp,'void UpdatePads()','/****'),
    part(scroll,'void GuiScrollbar::ScrollOneUp()','void GuiScrollbar::OnUpButtonHold'),
    part(scroll,'void GuiScrollbar::CheckDPadControls','void GuiScrollbar::ScrollByButton'),
])
assert 'WPAD_ScanPads();' in methods and 'WPAD_Data(i)' in methods
assert 'WPAD_Init' not in methods and 'IOS_' not in methods
(out/'gx-types.inc').write_text(header)
(out/'gx-input.inc').write_text(methods)
