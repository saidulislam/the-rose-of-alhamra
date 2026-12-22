"""Offline optical take converter. Blender 4.5.3, Python 3.11, NumPy 1.26.4.
Standard FBX decoder, forward kinematics and deterministic digital signal filters.
No network, model, inference, scene scripts or capture data diagnostics are used.
"""
import hashlib, math, re, sys, tempfile, zipfile
from pathlib import Path
import bpy
import numpy as np
here=Path(__file__).resolve().parent
src=Path(sys.argv[1]) if len(sys.argv)>1 else here/'raw'/'MCO_TC_Sword_Free_Pack_01.zip'
assert hashlib.sha256(src.read_bytes()).hexdigest()=='3fc010f2fc31b50974343469e295d3055723c1cad174817497f50a3a56c39852', 'Check official free pack version'
output=here.parent/'tcstage.h'
def unit(v):return v/np.maximum(1e-7,np.linalg.norm(v,axis=-1,keepdims=True))
def yaw(v):
    # A rightward turn sends actor-right backwards.
    return np.unwrap(np.arctan2(-v[:,1],v[:,0]))

def smooth(v,s=2.4):
    n=int(3*s)
    g=np.exp(-.5*(np.arange(-n,n+1)/s)**2)
    return np.apply_along_axis(lambda x: np.convolve(np.pad(x,n,'edge'), g/g.sum(), mode='valid'),0,v)
def capture(clip):
    scene=None
    bpy.ops.wm.read_factory_settings(use_empty=True)
    with tempfile.TemporaryDirectory() as temp:
        f=Path(temp)/'attack.fbx'
        with zipfile.ZipFile(src) as archive:
            f.write_bytes(archive.read(f'TC_Sword_Free_Pack/FBX_Pack/Animation/KBS_{clip}.fbx'))
        bpy.ops.import_scene.fbx(filepath=str(f), use_anim=True, use_image_search=False, ignore_leaf_bones=False)
        arm=max((o for o in bpy.context.scene.objects if o.type=='ARMATURE' and o.animation_data and o.animation_data.action),key=lambda a:len(a.pose.bones))
        def find(*names):
            for n in names:
                match=[b for b in arm.pose.bones if re.sub('[^a-z0-9]','',b.name.lower()).endswith(n)]
                if match:return min(match,key=lambda b:len(b.name))
            raise RuntimeError("Required joint missing from import: "+names[0])
        def pair(label):
            return [find('left'+label,label+'l'),find('right'+label,label+'r')]
        bones=[find('hips','pelvis'),find('neck','neck01'),*pair('upleg'),*pair('arm'),*pair('hand'),*pair('foot'),find('rhmidfinprop','righthandmiddle1')]
        scene=bpy.context.scene
        # Set the FBX sampling rate explicitly via the scene clock and evaluate
        # Blender's native animation curves at 120 Hz with sub-frame interpolation.
        start,end=arm.animation_data.action.frame_range
        fps=scene.render.fps/scene.render.fps_base
        samples=[]
        for t in np.arange(start,end,fps/120):
            scene.frame_set(int(t),subframe=float(t-int(t)))
            samples.append([tuple(arm.matrix_world@b.head) for b in bones])
        P=np.asarray(samples)
        assert len(P)>32 and np.isfinite(P).all()
    # Get horizontal actor-right from the shoulder and hip bind axes. World Z is up.
    z=np.array([0.,0.,1.])
    r=(P[:7,3]-P[:7,2]+P[:7,5]-P[:7,4]).mean(axis=0)
    r=unit(r-z*r[2])
    fw=np.cross(z,r)
    # Pick the side containing the guard to disambiguate handed coordinate frames.
    if np.median((P[:,6:8].mean(axis=1)-P[:,0])@fw)<0:fw*=-1
    P=P@np.stack([r,fw,z],axis=1)
    scale=.61/np.median(np.linalg.norm(P[:,1]-P[:,0],axis=-1))
    P*=scale
    P=smooth(P)
    pelvis,neck,lh,rh,ls,rs,left,right,lf,rf,prop=P.transpose(1,0,2)
    hand=.75*right+.25*prop
    sword=hand-pelvis
    hips=yaw(rh-lh)
    chest=yaw(rs-ls)
    weight=pelvis-(lf+rf)*.5
    rise=pelvis[:,2]-np.minimum(lf[:,2],rf[:,2])
    tilt=neck-pelvis
    az=np.unwrap(np.arctan2(sword[:,0],sword[:,1]))
    # The two hands define the rotational impulse on the handle. Ignore ungripped
    # distance and use only the vertical separation as a bounded roll accent.
    channels=np.array([hips,chest-hips,weight[:,0],-rise,tilt[:,0],tilt[:,1],
                       az,hand[:,2]-neck[:,2],np.linalg.norm(sword[:,:2],axis=1),
                       (right-left)[:,2],chest]).T
    return channels,sword,lf,rf

channels,sword,lf,rf=capture('Sword_ATK_Combo_01_001')
# Prioritize weapon-hand velocity in the moving pelvis frame. Local maxima
# with a refractory period are safe even with a long stationary leader.
speed=smooth(np.linalg.norm(np.gradient(sword,axis=0),axis=1),3.)
peaks=[i for i in range(15,len(speed)-15) if speed[i]>=max(speed[i-10:i+11])]
chosen=[]
for i in sorted(peaks,key=lambda t:-speed[t]):
    if all(abs(i-j)>36 for j in chosen):chosen.append(i)
    if len(chosen)==3:break
assert len(chosen)>=2,'Could not isolate individual cuts'
# Allocate the most clearly falling and rising strokes to the diagonal attacks.
delta=lambda i:sword[i+11,2]-sword[i-11,2]
order=[min(chosen,key=delta),max(chosen,key=delta),max(chosen,key=lambda i:speed[i])]
gain=np.array([.49,.26,.065,.078,.084,.108,.45,.195,.106,.47,.61])
noise=np.array([.24,.10,.055,.047,.046,.065,.46,.16,.102,.065,.37])
out=[]
for slot,peak in enumerate(order):
    before=max(10,min(peak,58,min([.70*(peak-j) for j in chosen if j<peak] or [58])))
    after=max(10,min(len(sword)-peak-1,62,min([.74*(j-peak) for j in chosen if j>peak] or [62])))
    # Relative phase locks index 20 to hand-speed crest. Remove positional DC
    # offsets so the original game stance and its own two-handed grip survive.
    t=np.r_[np.linspace(peak-before,peak,21)[:-1],np.linspace(peak,peak+after,31)]
    x=np.stack([np.interp(t,np.arange(len(sword)),c) for c in channels.T],axis=1)
    x-=.5*(x.min(axis=0)+x.max(axis=0))
    x*=gain/np.maximum(noise,np.max(abs(x),axis=0))
    # Mirror only side-dependent channels, and never exchange the grip hands.
    if (x[25,6]-x[15,6])*(1 if slot==1 else -1)<0:x[:,[0,1,2,4,6,9,10]]*=-1
    # Keep action in the game's joint limits. Only these bounded, lossy
    # game-local accents are compiled. No skeleton or performance is stored.
    out.append(np.rint(smooth(x,1.55)*10000).astype(int))
assert np.isfinite(out).all() and all(np.ptp(x[:,6])>500 for x in out)
s=['// Generated locally by opalmotion/bake.py. Do not distribute this file.',
   'static const short tcAccent[3][51][11]={']
for curve in out:
    s.append('{')
    for row in curve:s.append(' {'+','.join(str(v) for v in row)+'},')
    s.append('},')
s.append('};')

def carry(name,idx):
    # Project idle and in-place gait into local deviations from the ready
    # pose. For locomotion use maximum left/right fore-aft separation to
    # establish a common origin for speed blending.
    q,_,lf,rf=capture(name)
    phase=np.linspace(0,1,65)
    def resample(x):
        return np.stack([np.interp(phase*(len(x)-1),np.arange(len(x)),c) for c in x.T],axis=1)
    y=resample(q)
    y-=y.mean(axis=0)
    # Remove linear closure drift and smooth across the loop boundary.
    y-=np.linspace(-.5,.5,65)[:,None]*(y[-1]-y[0])
    y=y[:-1]
    if idx:
        stride=resample(rf-lf)[:-1,1]
        y=np.roll(y,16-np.argmax(stride),axis=0)
    y=smooth(np.concatenate([y,y,y]),1.25)[64:128]
    lim=np.array([.21,.16,.045,.043,.049,.066,.28,.094,.071,.22,.29])
    if not idx:lim*=.55
    y*=np.minimum(np.full(11,1.42),lim/np.maximum(.001,np.max(abs(y),axis=0)))
    assert np.isfinite(y).all() and np.max(abs(y))>.0001
    return np.rint(y*10000).astype(int)
s.append('static const short tcCarry[3][64][11]={')
for i,name in enumerate(('Ready_Idle_001','Walk_F_001_IP','Run_F_001_IP')):
    s.append('{')
    for row in carry(name,i):s.append(' {'+','.join(str(v) for v in row)+'},')
    s.append('},')
s.append('};')
stage=here/'raw'/'tcstage.tmp'
stage.parent.mkdir(exist_ok=True)
stage.write_text('\n'.join(s)+'\n')
stage.replace(output)
print('Offline bake succeeded')
