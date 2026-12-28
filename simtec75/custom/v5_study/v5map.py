import sys,importlib.util,math,struct
from load import REPO
sp=importlib.util.spec_from_file_location('bld',REPO/'ecu/simtec75/custom/build.py'); bld=importlib.util.module_from_spec(sp); sys.modules['bld']=bld; sp.loader.exec_module(bld)
ip1=bld.interp1d
prog=open(bld.STOCK_PROG,'rb').read(); stock=open(bld.STOCK_CAL,'rb').read()
