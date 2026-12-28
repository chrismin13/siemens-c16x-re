from drv import *
n=sys.argv[1]; ver=n.split('_')[2].split('-')[0]; s=load(n); q=np.load(f'drvq_{n}.npy') if os.path.exists(f'drvq_{n}.npy') else request(s,ver)
np.save(f'drvq_{n}.npy',q)
flat=np.full_like(EXW,144.); pre=EXW.copy(); pre[:,0]=pre[:,1]=pre[:,2]
one=EXW.copy(); one[:]=EXW[:,:1]*0+107          # constant 24 deg
for k,ex in dict(stock=EXW,flat10=flat,pre=pre,flat24=one).items():
    np.save(f'alt_{n}_{k}.npy',drive(s,q,Plant(stop=150,learnt=0),ver=ver,exmap=ex))
print(n,'done')
