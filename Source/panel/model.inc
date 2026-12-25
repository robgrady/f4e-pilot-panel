import * as T from 'three';
import {OrbitControls} from 'three/examples/jsm/controls/OrbitControls.js';
import {RoomEnvironment} from 'three/examples/jsm/environments/RoomEnvironment.js';
import {gunzipSync,strFromU8} from 'three/examples/jsm/libs/fflate.module.js';
const $=id=>document.getElementById(id),Q=s=>document.querySelectorAll(s),V=(...a)=>new T.Vector3(...a),stage=$('stage'),container=$('detail'),stash=new Map();
function unpack(s){return JSON.parse(strFromU8(gunzipSync(Uint8Array.from(atob(s),c=>c.charCodeAt(0)))))}
const d=unpack(payload),w=d.wire;
const faces=['U','S','M','L','B'],frame=['C123','J','P'],board=['A','B2','C','F1','E','F'],intern=['E1','P2',...board],mechanical=[...faces,...frame,'D',...intern,'E2','R'];
const items=[],byName={},plans={},cols={W1:'#9854c1',W2:'#009788',W3:'#e19122',W4:'#1581d0',Bay:'#c53836',Card:'#9c3877',Shell:'#637079'};
let renderer,cam,orbit,mode='explode',phase=1,tab='parts',step=0,wire='',zone='All',query='',side='bay',capture=false,showtags=true,activeLabels=[],lastMode='explode',detail=false;
const scene=new T.Scene(),box=new T.Box3(),lights=new T.Group(),mt=new Map(),cables=new T.Group(),ignored=['SCL','SDA','NC','3V3','VIN','IOREF','V1','V2','G1','G2','G0','AREF','RST','D0','D1'];
scene.add(cables);
const paint=(s,metal=0,basic=false)=>{
 let key=s+'_'+metal+'_'+basic;if(!mt.has(key))mt.set(key,basic?new T.MeshBasicMaterial({color:s,side:T.DoubleSide}):new T.MeshStandardMaterial({color:s,roughness:metal?.36:.61,metalness:metal}));
 return mt.get(key)
};
const group=(id,g,off)=>{let p=new T.Group();Object.assign(p.userData,{id,g,off});scene.add(p);byName[id]=p;items.push(p);return p};
const object=(p,geom,m,pos)=>{let o=new T.Mesh(geom,m);if(pos)o.position.copy(pos);p.add(o);return o};
const bay=(x,y,h)=>V(220-x,-115-y,-81-h);
const shell=(x,y,h)=>V(233-x,-y,-h);
const pad=(s,h)=>bay(115.25+(s.charCodeAt(0)-65)*2.54,28.09+(+s.substring(1)-1)*2.54,h);
const put=(p,pos,len,m)=>object(p,new T.BoxGeometry(...len),m,pos);
const disk=(p,pos,r,h,m,n=16)=>{let geom=new T.CylinderGeometry(r,r,h,n);geom.rotateX(Math.PI/2);return object(p,geom,m,pos)};
function legend(p,pos,title,color='#f7f8dc',W=15,H=4,back=true){
 let c=document.createElement('canvas');c.width=320;c.height=80;let ctx=c.getContext('2d');ctx.font='bold 59px Arial';ctx.textAlign='center';ctx.textBaseline='middle';ctx.fillStyle=color;ctx.fillText(title,160,42,303);
 let tex=new T.CanvasTexture(c);tex.colorSpace=T.SRGBColorSpace;
 let m=object(p,new T.PlaneGeometry(W,H),new T.MeshBasicMaterial({map:tex,transparent:true,depthWrite:false}),pos);
 if(back)m.rotation.y=Math.PI
}
function inst(p,geom,mt,pts){
 const o=new T.InstancedMesh(geom,mt,pts.length);let matrix=new T.Matrix4();pts.forEach((v,i)=>o.setMatrixAt(i,matrix.makeTranslation(v.x,v.y,v.z)));p.add(o);return o
}
function decorate(){
 const ivory=paint('#eee5cf',0,true),brass=paint('#d69539',.35),solder=paint('#c9d2d5',.55),dark=paint('#111922'),black=paint('#131619'),green=paint('#126267'),white=paint('#dfe7db',.24);
 const card=byName.R_Drivers,mc=byName.R_Mega;
 let pts=[];for(let r=0;r<34;r++)for(let col=0;col<26;col++){
 const x=115.25+col*2.54,y=28.09+r*2.54;
 if(w.details.drv.every(([u,v])=>Math.hypot(x-u,y+v-140)>4.2))pts.push(bay(x,y,11.84))
 }
 const ring=new T.RingGeometry(.34,.8,10);ring.rotateY(Math.PI);inst(card,ring,paint('#ebbd7c',.15),pts);
 const holes=new T.CircleGeometry(.34,8);holes.rotateY(Math.PI);inst(card,holes,dark,pts);
 for(let u=1;u<=4;u++){
 let pc=byName['R_U'+u],n=u<=2?21:6,t=u%2===1?'F':'P',p=pad(t+n,25.05);
 p.x-=3.81;p.y-=11.43;legend(pc,p,'U'+u,'#f8f5ee',9,3.6);
 disk(pc,pad(t+n,24.95).add(V(-.6,-.4,0)),.62,.25,ivory);
 for(let side of [0,1])for(let i=0;i<10;i++){
  let a=pad(t+(n+i),15);a.x-=side?8.9:-1.25;put(pc,a,[1.4,.75,5.2],solder)
 }
 let x=pad(t+(n-2),14.7);x.x-=1.27;put(card,x,[4.1,1.65,4.7],paint('#a5542e'));
 }
 for(let r of ['K06','L06','M06','K12','L12','M12','L24','N24']){
  const a=pad(r,14.1);a.y-=5.08;put(card,a,[1.65,6.4,1.7],paint('#80b9c4'));for(let v of [-1.7,-.8,.4,2])put(card,a.clone().add(V(0,v,-.06)),[1.7,.35,1.78],v===2?brass:dark)
 }
 for(let a of Object.values(w.points)){
 let at=bay(...a,20.88);
 put(mc,at,[1.32,1.32,.18],paint('#070b11'));
 put(mc,bay(...a,21.01),[.83,.83,.12],brass)
 }
 for(let i=0;i<20;i++){let z=i*.68;
  for(let s of [-1,1]){
   put(mc,bay(56.5+8*s,45+z,12.5),[1.5,.27,.6],solder);
   put(mc,bay(50+z,53.5+8*s,12.5),[.27,1.5,.6],solder)
  }
 }
 for(let i=0;i<9;i++)put(mc,bay(33+2.5*i,33,12.6),[1.15,2.7,1.45],i%2?dark:white);
 for(let i=0;i<2;i++)disk(mc,bay(23,50+i*9,15.2),3.5,6.7,solder);
 put(mc,bay(15,26,14),[6,5,4],solder);disk(mc,bay(15,26,16.64),1.7,1.5,paint('#b53928'));
 legend(mc,bay(81,43,12.1),'MEGA 2560','#edf2ec',23,5.7);legend(mc,bay(82,49,12.12),'REV 3','#c4e1d5',13,3.6);
 legend(byName.R_Inline_fuse,bay(76,101,19.65),'F1   0.5 A','#fff9e6',24,4.7);
 for(let x of [32,54]){
  let g=byName.R_Terminals;put(g,bay(x,122,17.6),[15,9.5,.8],paint(x===32?'#172732':'#9c392b'));legend(g,bay(x===32?30:57,122,18.78),x===32?'E.G':'E.L','#ffffee',9,3.8)
 }
 legend(byName.R_DC_adapter,bay(15,101,20.5),'DC  5 V','#eeeeec',21,4.7);
 put(byName.R_PWM,bay(83,124,14),[7,5,3.2],black);put(byName.R_PWM,bay(95,124,14.9),[7,11,5.2],green);for(let y of [121.5,126.5])disk(byName.R_PWM,bay(95,y,17.6),1.55,.45,solder);
 for(const [j,a] of w.details.mega.entries())if(![1,4].includes(j))disk(byName['R_Screw_head_'+j],bay(a[0],140-a[1],14),1,.28,dark,6);
 for(let [j,a] of w.details.drv.entries())disk(byName['R_Screw_head_'+(6+j)],bay(a[0],140-a[1],14),1,.28,dark,6);
 // Location bands over the four tray tie-downs. Their elevations follow the equipment envelopes.
 for(const [x,y,h,z,id] of [[25,100,17,20.5,'R_DC_adapter'],[61,100,16,19.5,'R_Inline_fuse'],[94,100,16,19.5,'R_Inline_fuse'],[37,122,12,18.4,'R_Terminals'],[52,122,12,18.4,'R_Terminals']]){
  put(byName[id],bay(x,y,z),[2.35,h+.9,.42],black)
 }
}
function model(){
 for(const p of d.parts){
  const g=group(p.id,p.g,p.off);g.userData.r=p.r;
  let geo=new T.BufferGeometry();geo.setAttribute('position',new T.Float32BufferAttribute(p.v,3));geo.setIndex(p.f);
  geo.computeVertexNormals();geo.computeBoundingBox();
  let m=paint(d.colors[p.m]||'#566471',['Metal','Steel','Rod','Zinc'].includes(p.m)?.47:.02,['Legend','Index'].includes(p.m));
  object(g,geo,m);delete p.v;delete p.f
 }
 decorate();
 for(const g of items){
  g.updateMatrixWorld(true);g.userData.bb=new T.Box3().setFromObject(g)
 }
}
function tube(arr,col,r=.94,bright=false){
 const pts=arr.filter((p,i)=>!i||p.distanceTo(arr[i-1])>.04);
 if(pts.length<2)return;
 let path=new T.CurvePath();
 for(let i=1;i<pts.length;i++)path.add(new T.LineCurve3(pts[i-1],pts[i]));
 const geom=new T.TubeGeometry(path,Math.max(8,Math.ceil(path.getLength()*.9)),r,8,false);
 return object(cables,geom,paint(col,0,bright))
}
function clearLines(){
 while(cables.children.length){let p=cables.children.pop();p.geometry.dispose()}
}
function pointV(x,y,z){return V(x,y,z)}
const panelH={W1:39,W2:47,W3:55,W4:63,Shell:31};
const boardH={W1:27,W2:26,W3:29,W4:27,Bay:30,Card:27};
function topAt(p,name){
 if(name.startsWith('Mega')||name==='POWER.7 GND')return 21.45;
 if(name.startsWith('C ')||name==='E.L'||name==='E.G')return 20.8;
 if(name.startsWith('F '))return 17;
 if(name==='GS')return 9;
 return 13.4
}
function drawRow(r,half,offset=0,solo=true){
 const f=r.zone,h=panelH[f],a=boardH[f],col=solo?(r.c==='WH'?'#eef2ee':w.hue[r.c]):(cols[f]||cols.Shell);
 const linked=!!r.j,both=half==='through';
 function mark(){
  if(!linked)return;
  const [x,y]=r.s[0],gap=both?130:0;
  const pos=shell(x,y,68+(r.j%2)*6+gap*.52);
  if(both){
   tube([shell(x,y,82),shell(x,y,82+gap)],col,solo?1.2:1.1);
   put(cables,pos,[7,6,11],paint('#ece7d6'));
   put(cables,pos.add(V(0,0,1)),[7.2,6.2,1.4],paint(col));
  }else if(half==='shell'){
   disk(cables,shell(x,y,82),2.15,1.1,paint(col,0,true))
  }
 }
 if(half!=='shell'&&r.a.length){
  const pp=r.a.map(p=>bay(...p,a+offset)),orig=r.a[0],end=r.a.at(-1);
  pp.unshift(bay(...orig,topAt(orig,r.src)));
  pp.push(bay(...end,linked?-1:topAt(end,r.dst)));
  if(both)for(let p of pp)p.z-=130;
  tube(pp,col,solo?.84:.7);
  if(solo){for(const p of [pp[0],pp.at(-1)])disk(cables,p,1.45,.9,paint('#ffdf8d',0,true))}
 }
 if(half!=='bay'&&r.s.length){
  const pp=r.s.map(p=>shell(...p,h+offset)),orig=r.s[0],end=r.s.at(-1);
  pp.unshift(shell(...orig,linked?82:26));pp.push(shell(...end,25));
  tube(pp,col,solo?1.2:1.05);mark();
  if(solo){for(const p of [pp[0],pp.at(-1)])disk(cables,p,1.9,1,paint('#ffde87',0,true))}
 }
}
function cableMap(which,filter,id){
 clearLines();
 if(id){drawRow(w.rows.find(a=>a.id===id),which);return}
 if(filter==='Bay'){
  for(let r of w.rows.filter(r=>r.zone==='Bay'&&r.id!=='L010'||r.zone==='Card'&&r.src.startsWith('Mega ')))drawRow(r,'bay',0,true)
  return
 }
 const included=new Set();
 for(const row of w.rows){
  if(!row.j||filter&&row.zone!==filter)continue;
  let key=which==='through'?row.j:which==='shell'?row.j+'-'+row.dev:row.j+'-'+(row.src.startsWith('Mega A')?'adc':row.src.startsWith('Mega')?'pin':row.src==='GS'?'gs':row.src.slice(0,2));
  if(included.has(key))continue;
  included.add(key);drawRow(row,which,0,false)
 }
}
