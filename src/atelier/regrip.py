from pathlib import Path as P
s=P('../../zaydhand/atelier/pose.py').read_text()
s=s.replace('[4,35,-23],[28,11,-26],[32,-19,-23],[25,-37,8]','[4,34,-21],[28,13,-23],[32,-19,-23],[25,-37,8]').replace('[32,6,33]','[32,6,33]').replace('[-29,7,28],[-28,-11,25],[-28,-24,5]','[-32,9,28],[-30,-9,24],[-29,-23,8]')
s=s.replace(' # Compress the pads', ''' # Stagger finger lengths across the knuckle fan and roll the
 # thumb pad down onto the far edge of the index. Avoid axial drift.
 q[:,0]+=np.clip((q[:,2]-17)*.145,-2.5,3.)*smooth(80,105,p[:,0])
 q[:,1:]+=unit(q[:,1:])*(np.minimum(0,q[:,0]+12)*.085*smooth(23,37,radius(q))*smooth(75,110,p[:,0]))[:,None]
 # Compress the pads''')
P('pose.py').write_text(s)
