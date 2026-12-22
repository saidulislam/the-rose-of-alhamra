// Rewards belong to the fight, never to practice or the save format.
// Reading an old note depends only on a completed chapter or a vow mark.
static const struct {const char *task,*title,*a,*b,*c;} letters[7]={
 {"Parry Harith twice","The breakfast tray",
  "I heard them lift the latch before sunrise.",
  "I spilled your tea across the tiles on purpose.",
  "Follow the wet footprints past the ovens."},
 {"Evade a spell without magic","Ash on the sill",
  "A little boy asked me if I was afraid.",
  "I said yes. He gave me half his bread.",
  "I saved you a piece. Don't laugh."},
 {"Jump over the wave","The river song",
  "I tapped our song on the iron pipe.",
  "Someone downstream tapped it back, too fast.",
  "You always rush the last two notes."},
 {"Land a riposte after a parry","The waterwheel",
  "I tore a strip from my mother's veil.",
  "It caught in the wheel. The teeth stopped.",
  "For a moment I could hear the birds again."},
 {"Recover the written orders","The missing name",
  "They made me copy the names of every boatman.",
  "I wrote the names of the dead.",
  "Idris and his sons have until dawn."},
 {"Wait out or dodge the echo","The east stair",
  "Khalid brought a cup of water to my cell.",
  "He left his thumb over the keyhole.",
  "I had time to slip a pin into the lock."},
 {"Parry Zahir himself","The ninth toll",
  "When I was small I thought the bell made morning.",
  "Tonight I held the rope until my hands shook.",
  "Look, Zayd. The sky is turning gold anyway."}
};
static int noteOpen,commission,met,paid,catchCount,insight;
static void resetCommission(void){
 met=paid=catchCount=insight=0;
 if(preview||duel||commission!=ch+1)commission=0;
}
static void meetTask(int district){
 if(commission!=district+1||ch!=district||met||duel||preview||!hero.hp)return;
 met=1;insight=84;
 if(ch==6)focus=min(100,focus+35);
 signalTone(1);
}
static int noteAvailable(int i){
 return run.chapter>i||(!readingBook&&!watchBook&&(laurels[i].marks&2));
}
