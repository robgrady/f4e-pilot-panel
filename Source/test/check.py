from layout import *
def verify(data,br=False):
 g=Graph();occ={};lap=set();network={}
 def setp(p,n):
  assert p not in occ,(p,occ.get(p),n)
  occ[p]=n
  if br:
   assert p[2] in 'ABCDEFGHIJ' and 1<=int(p[3:])<=17
   g.join(strip(p),p)
  else:
   x,y=pos(p)
   assert min(math.dist((x,y), (i,j)) for i in (4,66) for j in (4,86))>4.6,p
 for r in data:
  n=r['id'];k=r['kind'];a=r['a'];b=r['b']
  if br and r['g']==5:continue
  if k=='Chip' and not br:continue
  if k=='Back':
   for p in (a,b):assert p not in lap,p;lap.add(p)
  if k not in ('Strap','Back'):
   for p in r['ps']:setp(p,n)
  if k in ('Plug','Top','Strap','Back'):g.join(*r['ps'])
  elif k=='Part':g.join(n+'-1',a);g.join(n+'-2',b)
  elif k=='Tail':g.join('@'+n,a)
  else:
   for i,p in enumerate(r['ps']):g.join('U'+n[1]+'.%02d'%(i+1),p)
 dif=[r for r in gs.groups() if r not in g.groups()]
 if dif:
  print(dif);print('got',[z for z in g.groups() if z not in gs.groups()])
 assert not dif
 if br:
  for r in data:
   if r['g']==5:
    for p in r['ps']:
     if p=='1.A07':continue
     setp(p,r['id'])
  assert g.find(strip('4.D01'))==g.find('@L003')
  assert g.find(strip('4.J17'))==g.find(strip('4.G17'))
  assert g.find(strip('4.B17'))==g.find(strip('4.D17'))
  assert g.find(strip('4.B16'))==g.find(strip('4.A16'))
  assert len({g.find(strip(p)) for p in ('4.D01','4.J17','4.B17','4.B16','1.A07','1.J13')})==6
 else:
  for r in data:
   if r['kind']=='Strap':
    for p in r['ps']:
     assert network.setdefault(p,r['net'])==r['net'],p
  assert all(p in network or p in occ for p in lap)
 print('BB' if br else 'B',len(data),Counter(r['kind'] for r in data),len(occ),len(gs.groups()),len(roles))
 return g
sg=verify(s);bg=verify(bb,True)
for r in pins:
 pin=int(r['Pin'])
 assert r['Function']==['NC','VCC','SER IN','DRAIN0','DRAIN1','DRAIN2','DRAIN3','/SRCLR','/G','GND','GND','RCK','SRCK','DRAIN4','DRAIN5','DRAIN6','DRAIN7','SER OUT','GND','NC'][pin-1]
 u=int(r['Driver'][1]);a=(5 if u%2 else 15)+(pin>10)*3;b=(20 if u<=2 else 5)+(pin-1 if pin<=10 else 20-pin)
 assert r['Grid']==pad(a,b)
 key='U%d.%02d'%(u,pin);dest=r['To']
 if dest=='Open':assert [key] in gs.groups()
 else:
  net={'B.V':'L003','B.G':'L005','ES':'L011','EB':'L012','D4':'L013','CLK':'L014','LAT':'L015'}.get(dest,dest)
  assert gs.find(key)==gs.find(('@' if not net.startswith('U') else '')+net),(key,dest)
for i in range(6):
 assert gs.find('RP%d-1'%(i+1))==gs.find('@L003')
 assert gs.find('RP%d-2'%(i+1))==gs.find('@J08.0%d'%(i+1))==gs.find('@L%03d'%(19+i*2))
print('Socket map verified')

# Compare the inferred hole assignments with the published interactive views.
if __name__ == "__main__":
 data = json.loads((src.parent/"Source/driver/data.json").read_text())
 for model, view, filename in zip([s,bb],data["sets"],["Shop card build","Breadboard test"]):
  schedule = rows("Schedules/"+filename+".csv")
  assert len(model) == len(view) == len(schedule)
  for item, drawn, line in zip(model,view,schedule):
   assert all(item[k] == drawn[k] for k in ["kind","a","b","ps"])
   assert drawn["id"] == line["ID"]
   assert drawn["ps"] == line["All physical holes in order"].split()
 assert len(data["mates"])==96
 assert sum(m["Bay"]!="OPEN" for m in data["mates"])==87
 print("Driver viewer and both schedules agree")
