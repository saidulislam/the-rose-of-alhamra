static void showNote(int i){
 char num[80];uiScroll(69,31,822,474);
 uiRule(138,155,684,155);uiRule(138,378,684,155);
 loop(j,7)uiGem(390+30*j,56,i==j?8:4,i==j?9:5,i==j?GOLD:0x796454,255);
 flush(5,0);
 snprintf(num,sizeof num,"Layla     /     %s",places[i]);
 mid(73,0,JADE,num);mid(99,2,GOLD,letters[i].title);
 mid(185,1,WHITE,letters[i].a);mid(240,1,WHITE,letters[i].b);mid(295,1,WHITE,letters[i].c);
 mid(403,0,GOLD,state==CLEAR?"A   Return to the journey":"A   Return to the book");
 mid(447,0,JADE,"B   Close");
}
