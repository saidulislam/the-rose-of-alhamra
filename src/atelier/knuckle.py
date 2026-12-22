exec(open('pose.py').read().split('if __name__')[0])
# Project coordinates along each phalanx, with different falloff at the
# major and distal joints. Deep seams are on the side away from the hilt.
out=np.zeros(len(p))
for k in range(15):
 a,b=J[k];u=unit(b-a);s=(p-a)@u
 value=np.exp(-((s-1.)/4.7)**2)-.88*np.exp(-((s-7.)/2.65)**2)
 out+=value*weights[:,k if k%3 else k+1:k+2].sum(1)*smooth(-.3,.76,n[:,2])
open('../joints.h','w').write('static const signed char reliefK[]={'+','.join(map(str,np.clip(out*127,-127,127).astype(int)))+'};\n')
