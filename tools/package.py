"""Make a local test ZIP from the release file list and a rebuilt executable."""
from pathlib import Path
from zipfile import ZipFile, ZIP_DEFLATED, ZipInfo

root = Path(__file__).resolve().parents[1]
binary = root / 'build/rescue'
if not binary.is_file():
    raise SystemExit('Run sh tools/build.sh first.')
names = [line[66:] for line in (root / 'qa/1.0/release-files').read_text().splitlines()]
if len(set(names)) != 42 or 'rescue' not in names or any(
        not n or n in ('.', '..') or Path(n).name != n or '\\' in n for n in names):
    raise SystemExit('Unexpected file list')
files = {'Apps/Alhamra/' + n: binary if n == 'rescue' else root / 'game' / n for n in names}
for doc in ('PLAY.md', 'CREDITS.md', 'KENDO.md', 'SCORE.md', 'harmony/README.md', 'harmony/LICENSE'):
    files[doc] = root / doc
out = root / 'build/Alhamra-local.zip'
tmp = out.with_suffix('.tmp')
with ZipFile(tmp, 'w') as z:
    for name, path in files.items():
        entry = ZipInfo(name)
        entry.create_system = 3
        entry.external_attr = (0o100755 if path.name in ('rescue', 'launch.sh') else 0o100644) << 16
        z.writestr(entry, path.read_bytes(), compress_type=ZIP_DEFLATED)
with ZipFile(tmp) as z:
    if z.testzip() or set(z.namelist()) != set(files):
        raise SystemExit('ZIP validation failed')
tmp.replace(out)
print(out)
