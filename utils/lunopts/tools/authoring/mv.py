"""move the DECLARE lines that follow the first executable line up to the end of the DECLARE block"""
import sys,struct
def mv(d):
    a=d.index(b'\x0a\x01\x0c\x14')+6          # after  Path$ = COMMAND$
    b=a
    while d[b:b+4]==b'\0\0\x44\0': b+=4+2+struct.unpack_from('<H',d,b+4)[0]
    blk=d[a:b];r=d[:a]+d[b:]
    p=r.index(b'\0\0\x44\0')
    while r[p:p+4]==b'\0\0\x44\0': p+=4+2+struct.unpack_from('<H',r,p+4)[0]
    return r[:p]+blk+r[p:]
if __name__=='__main__':
    import tb6,qbt,px,cnt
    d=open(sys.argv[1],'rb').read();m=mv(d);open(sys.argv[2],'wb').write(m);assert len(m)==len(d)
    for x in (d,m):
        q,s=tb6.run(x);print(qbt.pads(q),'err',['%02x'%z[n] for _,n,src,z in s if n==49]);print(len(cnt.tab(bytes(q.files['LUNOPTS.OBJ']))))
    print(px.show(px.REF,0),'err 00')
