"""text -> native .BAS through the real IDE, then BC in the emulator, then show the fillers"""
import qbsave,tb6,px,omf,taint,sys,udos
K="lalt f a o u t period b a s tab tab up enter"
def conv(text,w='qs'):
    qbsave.save(text,keys=K,t=int(__import__("os").environ.get("QT","22")),w=w);return open(w+'/OUT.BAS','rb').read()
def pads(d,name='LUNOPTS'):
    return taint.show(bytes(d.files[name+'.OBJ']))
if __name__=='__main__':
    b=conv(open(sys.argv[1]).read());open(sys.argv[2],'wb').write(b)
    d,s=tb6.run(b);print(pads(d));print(px.show(px.REF,0));print('err pad',[ '%02x'%m[n] for _,n,src,m in s if n==49])
