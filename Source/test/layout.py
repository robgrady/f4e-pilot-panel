import re,json,math,csv,os
from pathlib import Path
from collections import defaultdict,Counter
src=Path(__file__).resolve().parents[2]/'Workshop'
def rows(f):
 p=src/f if not f.endswith('Card assembly.csv') else Path(__file__).with_name('Original nodes.csv')
 return list(csv.DictReader(open(p,encoding='utf-8-sig')))
pins=rows('Reference/Driver sockets.csv')
stock=rows('Schedules/Harness estimates.csv')
orig=rows('Electrical/Card assembly.csv')
parts=orig[53:65];tails=orig[65:]
assert len(tails)==41 and len(pins)==80
def ext(n):return next(r for r in stock if r['ID or pads']==n and r['End'] in ('Bay','Card'))
def grid(p):return (ord(p[0])-65,int(p[1:])-1)
def pad(i,j):return chr(65+i)+str(j+1).zfill(2)
def pos(p):
 if '.' in p:
  u=int(p[0]);i,j=grid(p[2:]);return (13.97+39*((u-1)%2)+(i-4+(2 if i>=5 else 0))*2.54,2.53+49*(u<=2)+j*2.54)
 i,j=grid(p);return 3.25+i*2.54,3.09+j*2.54
def seq(a,b):
 x,y=grid(a);u,v=grid(b);dx=u-x;dy=v-y
 assert not dx*dy
 n=abs(dx)+abs(dy)
 return [pad(x+dx*i//n,y+dy*i//n) for i in range(n+1)]
class Graph:
 def __init__(s): s.parent={}
 def find(s,k):
  if k not in s.parent:s.parent[k]=k
  if s.parent[k]!=k:s.parent[k]=s.find(s.parent[k])
  return s.parent[k]
 def join(s,*a):
  for b in a[1:]:s.parent[s.find(b)]=s.find(a[0])
 def groups(s):
  m=defaultdict(list)
  for k in roles:m[s.find(k)].append(k)
  return sorted(sorted(i) for i in m.values())
gs=Graph();roles={}
def reg(n,p):roles[n]=p;gs.join(n,p)
for r in pins:reg(r['Driver']+'.'+r['Pin'].zfill(2),r['Grid'])
for r in parts:
 for i,col in enumerate(['Pad','Next pad or lead']):reg(r['Net or ID']+'-'+str(i+1),r[col])
for r in tails:reg('@'+r['Net or ID'],r['Pad'])
for r in orig[:53]:gs.join(r['Pad'],r['Next pad or lead'])
colors=dict(GN='#20b370',BK='#1b2432',GY='#96a8b8',OG='#ff862d',WH='#fcf7e7',PK='#f055a1',TQ='#00c7d2',BN='#a8653e',YE='#ffc537',BU='#387efa',CU='#e8924c',IC='#24343a',RP='#bc793b',RE='#6e6cc2',C='#dd7639',NC='#596773')
def row(group,id,kind,a,b,co,note,net='',**k):
 return dict(g=group,id=id,kind=kind,a=a,b=b,co=co,note=note,net=net,ps=[a,b] if kind!='Tail' else [a],**k)
s=[];bb=[]
for r in parts:
 id=r['Net or ID'];co=id.rstrip('123456')
 s.append(row(0 if co!='C' else 2,id,'Part',r['Pad'],r['Next pad or lead'],co,r['Fit']+' / '+r['Use']))
for u in [3,4,1,2]:
 ps=[r['Grid'] for r in pins if r['Driver']=='U'+str(u)]
 for g,k in [(1,'Socket'),(15,'Chip')]:
  e=row(g,('X' if g==1 else 'U')+str(u),k,ps[0],ps[10],'IC','Notch up. '+('Tack pins 1 and 11 then finish all 20.' if g==1 else 'Power off. Seat all 20 legs after meter checks.'))
  e['ps']=ps;s.append(e)
def bus(net,co,chains,top='',back='',g=3):
 for pair in chains.split():
  a,b=pair.split('-');p=seq(a,b)
  z=row(g,'T%02d'%(1+sum(r['kind']=='Strap' for r in s)),'Strap',a,b,co,net+' / bare underside. Wet all '+str(len(p))+' pads.',net)
  z['ps']=p;s.append(z)
 for k,v in [('Top',top),('Back',back)]:
  for pair in v.split():
   a,b=pair.split('-');s.append(row(g+1,'W%02d'%(1+sum(r['kind'] in ('Top','Back') for r in s)),k,a,b,co,net+' / '+('through both holes' if k=='Top' else 'insulated lap link below'),net))
bus('B.V','OG','B09-B05 B05-C05 C05-C08 E04-G04 D07-F07 E13-F13 O04-Q04 N07-P07 O13-P13 E19-G19 D22-F22 E28-F28 O19-Q19 N22-P22 O28-P28 K06-N06 K12-N12 K24-N24',
 'C05-E04 G04-E07 D07-E13 C06-O04 Q04-O07 N07-O13 C07-E19 G19-E22 D22-E28 C08-O19 Q19-O22 N22-O28 B07-N06 B08-N12 B09-K24')
bus('B.G','BK','B12-B10 B10-C10 C10-C11 E15-J15 I07-J07 J07-J06 H04-I04 O15-T15 S07-U07 R04-S04 E30-J30 I22-J22 J22-J21 H19-I19 O30-T30 S22-U22 R19-S19',
 'B11-E15 J15-J07 J06-I04 C10-O15 T15-T07 U07-S04 B12-E30 J30-J22 J21-I19 C11-O30 T30-T22 U22-S19',g=5)
bus('CLK','GY','H13-I13 R13-S13 R28-S28',back='B14-H13 I13-R13 S13-R28 S28-I28',g=7)
bus('LAT','BN','H14-I14 R14-S14 R29-S29',back='B18-H14 I14-R14 S14-R29 S29-I29',g=7)
bus('ES','PK','K28-L28 F29-G29',back='B22-K28 L28-F29 G29-P29',g=7)
bus('EB','PK','N27-N28 F14-G14',back='B26-N27 N28-F14 G14-P14',g=7)
for i,p in enumerate(['I23-P23','S23-F08','I08-P08']):bus('S'+str(i+1),'TQ','',back=p,g=7)
for i,j in enumerate('KLM'):
 bus('K'+str(i+1),'WH',j+'10-'+j+'11',back=j+'04-'+j+'10',g=9)
 bus('K'+str(i+4),'WH',j+'16-'+j+'18',g=9)
def lead(r,where,g):
 n=r['Net or ID'];a=ext(n)
 return row(g,n,'Tail',where,r['Next pad or lead'],r['Colour'],r['Use'],r['Pad'],awg=a['AWG'],jacket=a['Stock jacket code'],mm=a['Plan mm before 15% reserve'],via=a['Route'])
for i,r in enumerate(tails):
 n=r['Net or ID'];p=r['Pad']
 if 7<=i<=12:p='KLM'[(i-7)%3]+('04' if i<10 else '18')
 if i==13:p='B05'
 if i in range(14,20):p=p[0]+('11' if i<17 else '17')
 if i>=20 or n=='L013':
  a={'F':'E','I':'J','P':'O','S':'T'}[p[0]]+p[1:]
  bus(n,r['Colour'],a+'-'+p,g=9);p=a
 s.append(lead(r,p,11 if i<7 or i==13 else 12 if i<20 else 13 if i<32 else 14))
s.sort(key=lambda o:o['g'])
def bp(u,n):return str(u)+'.'+n
def strip(p):return p[0]+('L' if p[2]<'F' else 'R')+p[3:]
for u in [3,4,1,2]:
 q=lambda a:bp(u,a)
 def jump(group,co,net,*pairs):
  for a,b in pairs:bb.append(row(group,'P%02d'%(1+sum(r['kind']=='Plug' for r in bb)),'Plug',q(a) if '.' not in a else a,q(b) if '.' not in b else b,co,net,net))
 jump(0,'OG','Logic +5 V',('B01','B05'),('C05','C11'))
 jump(0,'BK','Common GND',('B03','H05'),('G05','G13'),('C03','C13'))
 if u<4:
  jump(0,'OG','Logic +5 V',('D01',bp(u+1,'A01')))
  jump(0,'BK','Common GND',('H13',bp(u+1,'I13')))
  jump(2,'GY','D5 shift',('H11',bp(u+1,'I11')))
  jump(2,'BN','D6 latch',('H12',bp(u+1,'I12')))
  jump(2,'TQ','S'+str(u)+' / data',('G06',bp(u+1,'D06')))
 bb.append(row(1,'C'+str(u),'Part',q('A05'),q('A03'),'C','100 nF ceramic / either way'))
 if u<4:
  jump(3,'OG','RP supply',('A11','A14'),('B14','B15'))
  for i in range(2):
   j=str(i+14)
   bb.append(row(3,'RP'+str(u*2-1+i),'Part',q('D'+j),q('G'+j),'RP','3.3 kΩ / station input'))
 if u in (1,3):
  jump(3,'OG','RE supply',('A15','A16'))
  jump(3,'PK','D'+str(2+u//2)+' / enable',('H16','B12'),('C12',bp(u+1,'B12')))
  bb.append(row(3,'RE'+str(1+u//2),'Part',q('D16'),q('G16'),'RE','10 kΩ / enable'))
 ps=[q('E%02d'%i) for i in range(4,14)]+[q('F%02d'%i) for i in range(13,3,-1)]
 z=row(6,'U'+str(u),'Chip',ps[0],ps[10],'IC','Power off. E04 pin 1. Notch to row 01.');z['ps']=ps;bb.append(z)
locs=['1.A01','1.J13','1.A12','3.A12','1.D06','1.J11','1.J12']+[bp(i//2+1,'I'+str(14+i%2)) for i in range(6)]+['1.E01']+[bp(i//2+1,'J'+str(14+i%2)) for i in range(6)]
for i,r in enumerate(tails):
 if i<20:p=locs[i]
 else:
  pr=next(rr for rr in pins if rr['Grid']==r['Pad']);pin=int(pr['Pin'])
  p=bp(pr['Driver'][1],('A%02d'%(pin+3) if pin<=7 else 'J%02d'%(24-pin)))
 z=lead(r,p,4 if i<13 else 7)
 if i==1:z.update(b='Mega GND',note='USB test only. Ground to Mega.')
 bb.append(z)
bb.extend([row(5,'V1','Plug','4.D01','4.J17','OG','Test supply to 560 Ω'),row(5,'Rtest','Part','4.D17','4.G17','RP','560 Ω / one test LED only'),row(5,'LED','Part','4.B17','4.B16','GN','Anode B17 / cathode B16'),row(5,'Probe','Plug','4.A16','1.A07','GN','Move drain end with USB removed')])
bb.sort(key=lambda r:r['g'])

