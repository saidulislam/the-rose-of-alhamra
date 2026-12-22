// Drive both second cuts through actual button edges, including hit stop.
// A planted target outside the rising slash must meet only the point.
static void duelCheck(void){
 for(int aimed=0;aimed<2;aimed++){
  freshBattle(0);camYaw=0;exposed=160;mob[1].delay=200;
  update(A);for(int n=0;n<7;n++)update(0);
  impact=2;update(A|(aimed?UP:0));update(0);
  while(hero.atk&&combo==0)update(0);
  assert(combo==1&&hero.atk==26&&!!lunging()==aimed);
  assert(!!chain==!aimed);
  mob[1].p=along(hero.p,dir(0),2.78f);
  mob[1].stagger=50;
  V from=hero.p;
  for(int t=0;t<24;t++)update(0);
  assert(power[0]-mob[1].hp==(aimed?34:0));
  assert(fabsf(len(sub(hero.p,from))-(aimed?1.11f:.34f))<.01f);
  update(A);loop(t,10)update(0);
  assert(combo==(aimed?0:2));
 }
 for(int field=WALL;field<=EYE;field++)for(int outer=0;outer<=1;outer++){
  freshBattle(field==WALL?1:field==CURRENT?3:6);count=alive=1;
  secondPhase=1;spellStep=field==EYE?2:1;magicWait=1;
  magic(0,0);assert(magicType==field&&curse);
  V axis=field==EYE?dir(0):acrossField;
  hero.p=along(rune,axis,fieldWidth()+(outer?.01f:-.01f));
  curse=1;shield=20;leap=18;
  int hit=field==WALL?!outer:outer;
  assert(inField(hero.p)==hit);magic(0,0);
  assert(spellHits==hit&&!!exposed==!hit);
 }
 for(int air=0;air<2;air++){
  freshBattle(2);secondPhase=spellStep=1;magicWait=1;
  magic(0,0);assert(undertow());
  V from=hero.p;curse=35;leap=air?22:0;
  loop(i,10)magic(0,0);
  assert(fabsf(len(sub(hero.p,from))-(air?0.f:.34f))<.001f);
 }
 puts("PASS second-cut reach, damage, recovery, six field boundaries and airborne undertow");
}
