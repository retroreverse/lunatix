"""Tier-3 source audit; --full also clean-builds, compares, and compiler-checks layouts."""
from pathlib import Path
import argparse,hashlib,json,re,subprocess,sys,os
HERE=Path(__file__).resolve().parent
NT=HERE.name.endswith('-nt')
FUNCTION=re.compile(r'^\w[\w *]*?\b(\w+)\([^;\n]*\)\s*\{',re.M)
TOKEN=re.compile(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'',re.S)
PLACEHOLDER=re.compile(r'\b(?:sub_\w*|loc_\w*|lab_\w*|arg_?\d+|var_?\d+|tmp_?\d+|[dsg]_\w+|unk_\w*|pad\w+)\b')
def code(text):
 return TOKEN.sub(lambda m:'\n'*m.group().count('\n')+' '*(len(m.group())-m.group().count('\n')),text)
def check():
 funcs=gotos=members=0
 addresses=json.loads((HERE/'original_addresses.json').read_text())
 for f in sorted((HERE/'src').glob('*')):
  if f.suffix.lower() not in ('.c','.h'):continue
  text=f.read_text();clean=code(text)
  assert not PLACEHOLDER.search(clean),f'{f.name}: placeholder'
  if f.suffix=='.C':
   matches=list(FUNCTION.finditer(clean))
   assert len(matches)==len(re.findall(r'Original address:',text)),f'{f.name}: comment count'
   for m in matches:
    name=m.group(1);address=addresses[name]
    prefix=text[:m.start()].rstrip()
    assert prefix.endswith('*/'),f'{name}: missing comment'
    comment=prefix[prefix.rfind('/*'):]
    assert re.search(r'Original address: '+re.escape(address)+r'\.\s*\*/$',comment),f'{name}: wrong address'
    funcs+=1
  for m in re.finditer(r'\bgoto\s+(\w+)\s*;',clean):
   line=text[m.end():text.find('\n',m.end())]
   assert re.match(r'\s*/\* \(sic\) .+ \*/',line),f'{f.name}: unannotated jump to {m.group(1)}'
   assert re.fullmatch('[a-z]+(?:_[a-z]+)*',m.group(1)),f'{f.name}: mechanical label'
   gotos+=1
 expected=json.loads((HERE/'layout_expected.json').read_text())
 header=(HERE/'src/lunatix.h').read_text()
 for struct,field,offset in expected['members']:
  body=re.search(r'struct '+struct+r' \{(.*?)\n\};',header,re.S).group(1)
  assert re.search(r'\b'+field+r'(?:\[\d+\])*; /\* \+0x'+f'{offset:03X}'+r' \*/',body),(struct,field)
  members+=1
 # Assert the ledger covers every member, not merely that old entries still exist.
 assert members==sum(len(re.findall(';',b)) for b in re.findall(r'struct \w+ \{(.*?)\n\};',header,re.S))
 print(f'Tier-3: placeholders 0; functions {funcs}/149; annotated gotos {gotos}; member offsets {members}')
 assert funcs==149
 return funcs,gotos,members

def full():
 script='build_exact.py' if NT else 'build.py'
 subprocess.run([sys.executable,'-B',script],cwd=HERE,check=True)
 subprocess.run([sys.executable,'-B','verify_exact.py' if NT else 'compare.py'],cwd=HERE,check=True)
 maps={n.lower():(int(a,16),int(b,16)) for a,b,n in re.findall(r'^\s*([0-9A-F]{4}):([0-9A-F]+)\s+(?:Idle\s+|idle\s+)?_(\w+)\s*$',(HERE/'LUNATIX.MAP').read_text(),re.M)}
 reference=(HERE/'reference/LUNATIX.DLL').read_bytes()
 if NT:
  pe=int.from_bytes(reference[60:64],'little');base=int.from_bytes(reference[pe+52:pe+56],'little')
 for name,address in json.loads((HERE/'original_addresses.json').read_text()).items():
  seg,off=maps[name.lower()]
  assert address==(f'0x{base+0x1000+off:08X}' if NT else f'{seg:04X}:{off:04X}'),name

 subprocess.run(['cmp','-s',str(HERE/'LUNATIX.DLL'),str(HERE/'reference/LUNATIX.DLL')],check=True)
 data=(HERE/'LUNATIX.DLL').read_bytes()
 size,sha=(188416,'cf48e29ad792e20ed0ce9a79820da33ba97c8e65dd3c142ec5443b29c89d9be4') if NT else (311300,'3e48b4d2ec964f62cab09c2f2371c556ca7e3b7d7b8ebd0992c7df90247e2b2e')
 assert len(data)==size and hashlib.sha256(data).hexdigest()==sha
 if NT:
  import borland,config
  borland.bcc32([HERE/'layout_check.c'],HERE/'OBJ',config.CFLAGS,[config.SRC,config.BC/'INCLUDE'],'LAYOUT.LOG')
 else:
  import build
  # build.py cleans its temporary prefix; create a separate private audit session.
  prefix=HERE/'layout-prefix'
  env=dict(os.environ,WINEPREFIX=str(prefix),WINEDLLOVERRIDES='winedbg.exe=d;winemenubuilder.exe=d',DISPLAY='',WINEDEBUG='-all')
  try:
   subprocess.run(['wineboot','-i'],env=env,stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL,check=True)
   result=subprocess.run(['wine',str(build.BCC),'@INC.CFG',build.win(HERE/'layout_check.c')],cwd=build.OBJ,env=env,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,check=True)
   assert b'Error ' not in result.stdout and b'Fatal ' not in result.stdout
  finally:
   subprocess.run(['wineserver','-k','-w'],env=env,stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
   __import__('shutil').rmtree(prefix,ignore_errors=True)
 print(f'Clean build, comparison, cmp, compiler layout assertions: PASS; {len(data)} bytes; SHA-256 {sha}')
if __name__=='__main__':
 parser=argparse.ArgumentParser(description=__doc__);parser.add_argument('--full',action='store_true');args=parser.parse_args()
 import check_source
 check_source.main()
 if args.full:full()
