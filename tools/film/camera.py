from pathlib import Path
p=Path("proofs/angle/inspect.c")
s=p.read_text().replace('void camera(){','static int shot,shotframe;\nvoid camera(){').replace(' skyAngle=az;',Path("../../launchfilm/paths.inc").read_text()).replace('int aa=studio&&highRes();','int aa=highRes();')
p.write_text(s)
