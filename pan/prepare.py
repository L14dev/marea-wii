"""Run from pan/ after cloning the pinned BTstack dependency."""
from pathlib import Path
import runpy
import subprocess

revision=subprocess.check_output(['git','-C','bt','rev-parse','HEAD'],text=True).strip()
assert revision=='565100c1cae73dc1c5f9b239953dbdd14ae283d3', revision
runpy.run_path('setup.py')
marker=Path('bt/.marea04-patched')
if not marker.exists():
    runpy.run_path('patch_dependencies.py')
    marker.write_text(revision)
