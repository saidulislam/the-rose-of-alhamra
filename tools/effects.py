"""Wrap the shipped samples in WAVE containers without changing a sample."""
from pathlib import Path
import wave
root=Path(__file__).resolve().parents[1]
target=root/'audio/effects'
target.mkdir(parents=True,exist_ok=True)
for i in range(12):
    with wave.open(str(target/('fx%02d.wav'%i)),'wb') as out:
        out.setparams((1,2,24000,0,'NONE','not compressed'))
        out.writeframes((root/'game'/f'fx{i}.pcm').read_bytes())
