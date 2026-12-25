const info={
 U:['Flight instruments & arm','Brightness and 4-position ARM','Seat both locators. NOSE points up. The first trim wiper goes to A0.'],
 S:['Station controls','DIM and six split-lit keys','Fit K1 from the front and K3 from behind. Keep both halves free to move together. Repeat the two-color test on each station.'],
 M:['Main selectors','M1 and M2 · three rotaries','The 13-position DELIVERY index is the white pin. The red-center JETT and the center WPN SEL use 2925 switches. Fit both locator tabs to pilot left.'],
 B:['Release unit','Interval, QTY and multiplier','Use the rear locator above the QTY shaft. Start at P and turn clockwise to S. Check the clockwise pot response on A2.'],
 L:['Indicator bank','HEAT · RDR · RDR · HEAT','Split HEAT left and right, RDR top and bottom. Add one K5 to each blue LED. Use the separate CL TK well on M.'],
 carrier:['Carrier and posts','C1–3 · four J splices · four posts','Join the three parts on a flat surface. Fit the four J straps on the back with eight M4 screw sets. Flush M5 heads retain the posts from the front.'],
 shell:['Four-piece box','D1–D4 · 70 mm posts','D1 and D2 sit on pilot left. D3 and D4 sit on pilot right. Keep the opening clear. Do not trap the harness under the lip.'],
 tray:['Electronics tray','E1 · four slots and tie points','USB faces left from this side. Thread loose leads and ties through E1 before installing boards. The long corner bores take metal compression sleeves.'],
 boards:['Boards and power','Mega, drivers, jack, fuse and PWM','A and B sit on 7 mm bosses. Fit four insulating screws on each. The two upper A pilots stay unused. Secure the low-voltage parts below A.'],
 cover:['Cover and rear plate','E2 · sleeves · adjustable R','E2 takes four short screws. Check headroom with no force, then fit sleeves and R. The demonstration uses the horizontal slot pair.'],
 rail:['Rail adapter','R · trial M8 hardware','Try the gauge on the actual profile. Use the alternative set of slots for a vertical rail. Check the T-nut engagement, screw length and load before mounting.']
};
const angled=[.6,.31,1],back=[-.34,.22,-1],straight=[0,0,-1],along=[1,.30,.53];
function setup(){
 const a=(name,title,groups,cam,amount=0,mid=0,links='')=>plans[name]={title,groups,cam,amount,mid,links};
 a('explode','Control group to rail',mechanical,along,1);a('all','Complete assembly',mechanical,angled);a('front','Pilot view',mechanical,[0,0,1]);a('rear','Rear mount',mechanical,back);
 a('faces','Five control sections',faces,[0,0,1],0);a('controls','Controls and carrier',[...faces,...frame],angled,.5,185);
 for(let k of faces)a(k,info[k][0],[k],[.7,.3,1],.6,220);
 a('carrier','Rear of carrier',frame,back,.46,100);
 a('frame','Carrier · rear side',frame,straight);
 a('shell','Four shell sections',[...frame,'D'],[-.6,.36,-1],.62,-60);
 a('box','Shell · rear side',['D','P'],straight,0);
 a('tray','E1 · rear service side',['E1'],[-.39,.32,-1]);
 a('floor','E1 · USB left',['E1'],straight);
 a('boards','Equipment above E1',intern,[-.65,.5,-1],.84,-230);
 a('bay','Electronics · rear service',intern,straight);
 a('card','Driver card B',['B2'],[-.21,.24,-1],.26,-276);
 a('controller','Mega A · header side',['A'],straight);
 a('power','Logic and fused lamp supply',intern,straight,0,0,'Bay');
 a('wires','Tray routing · USB left',intern,straight,0,0,'full');
 a('shellruns','Harness behind controls',[...faces,...frame],straight,0,0,'full');
 a('bench','Inputs and lamp walk',faces,angled);
 a('cover','Tray, cover and mount',[...intern,'E2','R'],[-1,.4,-.72],.9,-320);
 a('rail','R · horizontal example',['R'],[.18,.2,1],.22,-442);
 a('profile','Side · pilot at left',mechanical,[1,.05,.04]);
 a('under','Rear of control group',[...faces,...frame],back);
 a('boardset','Electronics positions',intern,[-.28,.24,-1]);
 a('cabling','Trace a connection',intern,straight);a('through','Connector breaks · spacing exaggerated',[...faces,...frame,...intern],[-1,.28,-.5],0,0,'through');
 for(let n=1;n<5;n++){
  a('w'+n,'W'+n+' · electronics side',intern,straight,0,0,'W'+n);
  a('p'+n,'W'+n+' · behind controls',[...faces,...frame],straight,0,0,'W'+n)
 }
}
const marks={
 front:[['U',[30,-41,15]],['S',[65,-104,6]],['M',[117,-170,15]],['B',[70,-235,12]],['L',[183,-141,10]]],
 bay:[['A  Mega',[51,48]],['B  Drivers',[148,50]],['C  DC',[19,100]],['F1  Fuse',[80,101]],['E  Buses',[43,122]],['F  PWM',[86,124]]],
 floor:[['W1',[59,11]],['W3',[145,15]],['W2',[52,80]],['W4',[144,124]]],
 frame:[['C1',[86,-108,-7]],['C2',[71,-215,-7]],['C3',[160,-182,-7]],['J',[122,-124,-11]]],
 box:[['D1',[57,-90,-78]],['D2',[59,-250,-79]],['D3',[180,-100,-78]],['D4',[174,-251,-78]]],
 wires:[['W1',[59,11]],['W3',[145,15]],['W2',[52,80]],['W4',[144,124]]]
};
const fullTags=[['Faces','M1',[85,-150,0],-1],['Carrier','C3',[170,-181,-5],1],['Posts','R_Pillar_1',[24.5,-126,-40],-1],['Shell','R_70_mm_shell1',[45,-227,-76],1],['Tray','R_E1',[122,-115,-108],-1],['Boards','R_Drivers',[69,-190,-92],1],['E2','R_E2',[166,-131,-116],-1],['Rail','R_R_-_Adjustable_plate',[64,-228,-136],1]];
function viewLabels(){
 const chart=$('tags');chart.innerHTML='';
 if(!$('labels').checked||capture&&!showtags)return;
 const W=stage.clientWidth,H=stage.clientHeight,compact=W<600;
 let labs=[];
 if(mode==='through'){labs=[['E1',bay(20,42,140),-1],['Plug breaks',shell(150,130,140),1],['Controls',shell(120,82,12),-1]]}else if(mode==='explode'&&phase>.62){
  labs=fullTags.map(([name,id,p,sign])=>[name,V(...p).add(byName[id].position),sign]);
 }else if(mode==='cabling'&&wire){
  let r=w.rows.find(a=>a.id===wire),x=side==='shell'?r.s:r.a;
  if(side==='through'){labs=[[r.dst,shell(...r.s.at(-1),25),-1],[r.id,shell(...r.s[0],139),1],[r.src,bay(...r.a[0],156),-1]]}else if(x.length)labs=[[side==='shell'&&r.j?r.id:r.src,side==='shell'?shell(...x[0],52):bay(...x[0],28),-1],[side==='bay'&&r.j?r.id:r.dst,side==='shell'?shell(...x.at(-1),52):bay(...x.at(-1),28),1]]
 }else if(phase<.01){
  let k=mode==='faces'?'front':mode==='power'?'bay':mode==='shellruns'?'wires':mode;
  let temp=marks[k]||[];
  if(mode.match(/^[wp][1-4]$/))temp=marks.wires.filter(a=>a[0]==='W'+mode[1]);
  labs=temp.map(([t,xyz])=>[t,xyz.length===3?V(...xyz):bay(...xyz,mode==='floor'?2:26),0])
 }
 let out='',used=[];
 for(const [s,v,sign] of labs){
  const u=v.clone().project(cam),x=(1+u.x)*W*.5,y=(1-u.y)*H*.5;
  if(x<3||x>W-3||y<33||y>H-36)continue;
  const text=compact?s.replace(/  .*/,''):s,sw=15+text.length*(compact?6.25:7.35),sh=22;
  let ex=x,ey=sign<0?Math.max(74,H*.16):Math.min(H-78,H*.84);
  if(!sign){
   ex=x>W*.5?W*.88:W*.12;ey=y;
   if(labs.length>4&&y>H*.54){ey=H*.80;ex=x}
   else if(labs.length>4&&y<H*.44){ey=H*.19;ex=x}
  }
  ex=Math.max(sw/2+4,Math.min(W-sw/2-4,ex));
  ey=Math.max(60,Math.min(H-62,ey));
  for(let i=0;i<4&&used.some(a=>Math.abs(a[0]-ex)<(sw+a[2])/2+3&&Math.abs(a[1]-ey)<24);i++)ey+=ey>H/2?-26:26;
  if(Math.hypot(x-ex,y-ey)<9)ey+=24;
  used.push([ex,ey,sw]);
  const color=cols[text]||'#275557';
  out+='<path d="M '+x+' '+y+' L '+ex+' '+ey+'" stroke="#fff" opacity=".76" stroke-width="3"/><path d="M '+x+' '+y+' L '+ex+' '+ey+'" stroke="'+color+'" stroke-width="1.3"/><circle cx="'+x+'" cy="'+y+'" r="3.1" fill="'+color+'" stroke="white"/><rect rx="4" x="'+(ex-sw/2)+'" y="'+(ey-sh/2)+'" width="'+sw+'" height="'+sh+'" fill="#fffffc" stroke="#c7d7d4"/><text x="'+ex+'" y="'+(ey+4)+'" text-anchor="middle" font-size="'+(compact?10:12)+'" font-family="Menlo,monospace" font-weight="600" fill="'+color+'">'+text+'</text>'
 }
 chart.innerHTML=out
}
function render(){if(!renderer)return;renderer.render(scene,cam);viewLabels()}
function arrange(){
 const p=plans[mode];
 box.makeEmpty();
 for(const ob of items){
  let u=ob.userData;ob.visible=p.groups.includes(u.g);
  if(!ob.visible)continue;
  ob.position.fromArray(u.off).sub(V(0,0,p.mid)).multiplyScalar(phase);
  if((mode==='through'||mode==='cabling'&&side==='through')&&intern.includes(u.g))ob.position.z-=130;
  box.union(u.bb.clone().translate(ob.position))
 }
 if(mode==='through')cableMap('through',tab==='wires'&&zone.startsWith('W')?zone:'');else if(p.links)cableMap(mode==='shellruns'||/^p[1-4]$/.test(mode)?'shell':'bay',p.links==='full'?'':p.links);
 else if(mode==='cabling'&&wire)cableMap(side,'',wire);
 else clearLines()
}
function fit(change=true){
 if(!renderer)return;
 let center=box.getCenter(V()),dir=change?V(...plans[mode].cam).normalize():cam.position.clone().sub(orbit.target).normalize();
 const width=stage.clientWidth,height=stage.clientHeight;
 orbit.target.copy(center);cam.position.copy(center).addScaledVector(dir,1550);cam.lookAt(center);cam.updateMatrixWorld();
 let x=0,y=0;
 for(let ob of items.filter(a=>a.visible)){
  let a=ob.userData.bb.clone().translate(ob.position).applyMatrix4(cam.matrixWorldInverse);
  x=Math.max(x,-a.min.x,a.max.x);y=Math.max(y,-a.min.y,a.max.y)
 }
 const space=Math.min(width*(capture?.98:.917)/(x*2),Math.max(120,height-(capture?5:146))/(y*2));
 cam.left=-width/space/2;cam.right=-cam.left;cam.top=height/space/2;cam.bottom=-cam.top;cam.zoom=1;cam.updateProjectionMatrix();orbit.update();render()
}
function show(m,n=null,spin=true){
 mode=m;let p=plans[m];phase=n===null?p.amount:n;
 $('caption').innerHTML='<b>'+p.title.toUpperCase()+'</b>'+(p.links||m==='cabling'?mode==='through'||mode==='cabling'&&side==='through'?'One path per plug · separation and markers illustrative':'Planned paths · crossings do not join wires':'Drag to orbit · Scroll to zoom · Shift-drag to pan');
 $('spread').value=Math.round(phase*100);$('value').textContent=$('spread').value+'%';
 $('spread').disabled=!!p.links||m==='cabling';
 for(let e of Q('[data-v]'))e.setAttribute('aria-pressed',e.dataset.v===mode);
 if(renderer){arrange();fit(spin)}
}
