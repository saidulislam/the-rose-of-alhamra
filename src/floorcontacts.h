// Invert the rigid floor frame. Contacts specified in court coordinates
// stay planted as the spine straightens and the fighter turns to face danger.
static V unrollDir(V d,FallFrame f){
 f.s=-f.s;
 return rolled(d,f);
}
static V unrollPoint(V world,FallFrame f){
 return add(rise(f.origin,.90f),unrollDir(sub(world,rise(f.origin,f.height)),f));
}
static V supportPoint(int i,int hand){
 Ground g=ground[i];float side=i%2?-1:1;
 float yaw0=mob[i].ang-g.returnYaw*ease(g.rising,7,29);
 float heading=yaw0+g.returnYaw*(hand?.048f:.276f);
 V fw=dir(heading),rt=cross(fw,up);
 if(hand)return along(along(rise(mob[i].p,.064f),rt,-.337f),fw,-.255f);
 return along(along(rise(mob[i].p,.104f),rt,side*.182f),fw,.465f);
}
static float handHold(int i){
 return state==PLAY?ease(ground[i].rising,0,4)*(1-ease(ground[i].rising,8,28))*(1-.38f*ease(ground[i].rising,8,17)):0;
}
static float heelHold(int i){
 return state==PLAY?ease(ground[i].rising,0,9)*(1-ease(ground[i].rising,17,28)):0;
}
