"""load a text .BAS in the real QB 4.5 IDE and save it in the native (binary) format"""
import dos,sys,os,shutil
def save(text,name='X',keys=None,w='qs',t=40):
    shutil.rmtree(w,ignore_errors=True);os.makedirs(w)
    open(w+'/IN.BAS','wb').write(text.replace('\n','\r\n').encode('cp437'))
    for f in('QB.EXE',): shutil.copy('../qb/'+f,w)
    keys=keys or 'alt_dummy'
    dos.run(w,['AUTOTYPE -w 3 -p 0.3 '+keys,'QB IN.BAS'],t,os.path.abspath('../qb'))
    return w
if __name__=='__main__':
    s=open(sys.argv[1]).read();w=save(s,keys=sys.argv[2],t=int(sys.argv[3]));
    for f in os.listdir(w):
        if f.endswith('.BAS'): print(f,open(w+'/'+f,'rb').read(48).hex())
