from pathlib import Path as P
import sys
d=P('proofs')/sys.argv[1];d.mkdir(exist_ok=True)
base=P(sys.argv[2])
for p in base.glob('*.h'):
 (d/p.name).write_bytes(p.read_bytes())
s=(base/'storm.c').read_text()
s=s.replace('int main(int argc','#include "recital.h"\nint main(int argc')
a=s.index(' if(SDL_Init(SDL_INIT_VIDEO');b=s.index(' printf("%s / %s /',a)
s=s[:a]+''' SDL_Init(SDL_INIT_TIMER);void*context=NULL;SDL_Window*w=NULL;int width=1280,height=720;desktop();
'''+s[b:]
s=s.replace(' if(testing&&!strcmp(argv[1],"views"))',' return demo();\n if(testing&&!strcmp(argv[1],"views"))')
(d/'inspect.c').write_text(s)
(d/'recital.h').write_text(P('recital.h').read_text().replace('floor.rgba','/dev/fd/3').replace('floor.pcm','/dev/null'))
