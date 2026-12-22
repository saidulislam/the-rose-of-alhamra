 float t=shotframe/150.f;
 if(shot==7){
 az=-.61f+.73f*t;look=v(.18f-.26f*t,2.82f-.17f*t,-7.95f);rad=5.20f-1.42f*t;elevation=-.186f;
 }else if(shot>=8){
 az=(shot==8?-.88f:1.17f)+(shot==8?1:-1)*t;
 look=rise(hero.p,1.10f+.12f*t);rad=5.1f-1.83f*t;elevation=.25f-.38f*t;
 }else{
 look=rise(between(hero.p,mob[1].p,.52f),1.002f);
 az=1.2+.62*t;rad=3.5-.45*t;elevation=-.02f;
 if(shot==0){az=-.66f-1.32f*t;rad=3.82f-.92f*t;elevation=.19f-.30f*t;}
 if(shot==1){az=2.42-.98*t;rad=3.16f+1.28*t;elevation=-.11f+.21f*t;}
 if(shot==2){az=-1.41f+.71f*t;rad=3.98-.45f*t;elevation=-.17f+.11f*t;}
 if(shot==3){az=.18+2.18*t;rad=5.31f-.76f*t;elevation=1.53f-.43f*t;}
 if(shot==4){az=-2.22+1.15*t;rad=4.7f-1.58*t;elevation=.41-.53*t;}
 if(shot==5){az=-.4f-1.12f*t;rad=4.26-1.24*t;elevation=-.068f;}
 if(shot==6){az=2.29f-1.20*t;rad=3.65f-.67*t;elevation=-.14f+.21*t;}
 }
 skyAngle=az;
