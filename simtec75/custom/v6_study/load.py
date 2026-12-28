import sys,os,pickle,glob
sys.path.insert(0,os.environ['EHU'])
from pathlib import Path
from tools.drivelog.signals import Signals
import numpy as np
os.makedirs('pk',exist_ok=True)
for d in [os.environ['EHU']+'/traces/drives/'+a for a in sys.argv[1:]] or sorted(glob.glob(os.environ['EHU']+'/traces/drives/*')):      # names: only those
    n=os.path.basename(d); s=Signals.load(Path(d)/'ecu.log')
    o={k:(np.array(s.t[k]),np.array(s.v[k],float)) for k in s.t}
    pickle.dump(o,open(f'pk/{n}.pk','wb'))
    r=o.get('rpm'); print(n,{k:len(v[0]) for k,v in o.items() if not k.startswith('phone') or k=='phone_z'})
