"""Verify both the installation and the downloadable archive offline."""
from pathlib import Path
from hashlib import sha256
import zipfile, wave, sys
root=Path(__file__).resolve().parents[1]
game=root/'game'
def check(test, message):
    if not test: raise SystemExit(message)
entries={line[66:]:line[:64] for line in (root/'qa/1.0/release-files').read_text().splitlines()}
check(len(entries)==42,'Unexpected release file count')
archive=root/'downloads/The-Rose-of-Alhamra-1.0-TrimUI.zip'
with zipfile.ZipFile(archive) as z:
    check(z.testzip() is None,'ZIP integrity check failed')
    expected={'Apps/Alhamra/'+name for name in entries}
    docs={'PLAY.md','CREDITS.md','KENDO.md','SCORE.md','harmony/README.md','harmony/LICENSE'}
    actual=[f.filename for f in z.infolist() if not f.is_dir()]
    check(sorted(actual)==sorted(expected|docs),'Unexpected archive contents')
    for name,digest in entries.items():
        data=(game/name).read_bytes()
        check(sha256(data).hexdigest()==digest, 'Checksum mismatch in '+name)
        check(z.read('Apps/Alhamra/'+name)==data,'Archive mismatch in '+name)
for i in range(12):
    with wave.open(str(root/'audio/effects'/f'fx{i:02d}.wav')) as w:
        check(w.getparams()[:3]==(1,2,24000) and w.readframes(w.getnframes())==(game/f'fx{i}.pcm').read_bytes(),'Effect mismatch')
for i,frames in enumerate([3360000,7008000,8638080,7491840],1):
    p,=(root/'audio/score').glob(f'{i:02d}-*.wav')
    with wave.open(str(p)) as w:
        check(w.getparams()[:4]==(2,2,48000,frames),'Unexpected format or length for '+p.name)
if '--rebuilt' in sys.argv:
    check((root/'build/rescue').read_bytes()==(game/'rescue').read_bytes(),'Rebuild differs from release')
    print('Rebuilt executable matches')
print('Verified 42 game files, install ZIP, 12 effects and four stereo track formats')
