import * as T from 'three';
import {OrbitControls} from 'three/examples/jsm/controls/OrbitControls.js';
import {RoomEnvironment} from 'three/examples/jsm/environments/RoomEnvironment.js';
import {toCreasedNormals} from 'three/examples/jsm/utils/BufferGeometryUtils.js';
const $=id=>document.getElementById(id),V=(...a)=>new T.Vector3(...a),stage=$('stage');
const parts=[
 ['K1','Bezel','Fixed outer frame',['k1'],'The 15.75 mm sleeve enters the 16.2 mm test opening from the front. Keep the inner ledge free of glue. The 17.8 mm lip stays visible.'],
 ['K2','Shuttle','Moving black cap',['k2'],'Load the narrow face from the rear of K1. The wide shoulder stays inside. Keep adhesive off all sliding surfaces.'],
 ['K3','Socket','Tact and LED carrier',['k3'],'Switch on the tongue side. Four small holes carry the switch legs. The two larger holes admit the LEDs from behind.'],
 ['K4','Lenses','Opal • two identical inserts',['lG','lY'],'Use two identical translucent lenses, one in each shallow recess. Only the upper lens carries the GUN legend. The colors come from the LEDs.'],
 ['K5','LED seats','Recess toward the flange',['sG','sY'],'Thread the two leads of each LED through its seat. The recessed side cups the LED flange. Insulate the leads separately.'],
 ['SW','Tactile switch','B3F-1000 • normally open',['sw'],'Fit a 6 × 6 mm B3F-1000 with the plunger facing the shuttle. Meter diagonal legs 1 and 4. They must be open until pressed.'],
 ['G','Upper LED','WP710A10SGD • 3 mm',['g'],'Use a 560 Ω resistor on the anode. Cathode to D22 on the USB bench only. On the panel use J09.01 to U1 pin 4.'],
 ['Y','Lower LED','WP710A10YD • 3 mm',['y'],'Use its own 560 Ω resistor on the anode. Cathode to D23 on the USB bench only. On the panel use J10.01 to U2 pin 4.']
];
const guide=[
 ['Print two plates','Choose the opaque plate first. It contains K1, K2, K3, two K5 seats and a test frame. The opal plate contains two K4 lenses.','0.40 mm nozzle · 0.20 mm layers and first layer · 0.42 mm line width · solid fill · 5 top and bottom layers. Use 4 walls for black and 3 for opal. Start with supports off.','Use millimeters at 100%. Keep the supplied orientation and choose your own printer and filament profiles.','layout','prints'],
 ['Check the test opening','Let the parts cool. Remove only burrs and brim. Put K1 through the test frame from the front. The lip should sit flat without squeezing.','Insert K2 from behind K1 with the window pockets forward. Its shoulder stays captive. Remove K2 again to fit the lenses.','K2 must slide without scraping. Test both loose and mounted.','plate'],
 ['Fit the lenses','Seat the two K4 inserts in the front pockets of K2. Check the fit under a light. Use a tiny spot of clear, compatible adhesive around each stationary lens edge if needed.','Let the adhesive cure before sliding K2 into K1 from the rear. Keep the raised face toward the pilot.','The two lenses lie flat. No glue reaches K1 or the moving shoulder.','lenses'],
 ['Seat the switch','With no power, find a diagonal B3F-1000 contact pair that is open at rest and closes on press. Mark those two legs.','Put the switch on the tongue side of K3. Feed the four legs through the small holes. Bring K3 up behind K1 with the actuator facing the moving key.','Use removable tape across the outer K1/K3 seam. A light press must click and release. Stop if K3 needs force or holds the input closed.','switch'],
 ['Fit both LEDs','Insert green above and yellow below from the back of K3. The rounded ends point toward the lenses. Confirm polarity with diode mode or the part drawing before trimming.','Slide K5 over each pair of leads with its recessed side against the flange. Leave room for insulation. Keep the socket removable during testing.','A = anode, K = cathode. The rear view assumes both A leads on your left. Verify orientation on your parts.','leds'],
 ['Wire a bare Mega','Leave the test harness unplugged from the Mega until the sketch is loaded. The switch goes between D7 and GND. Fit a 3.3 kΩ pull-up from D7 to 5V. Use a separate 560 Ω resistor for each LED.','5V → 560 Ω → green A\nGreen K → D22\n5V → 560 Ω → yellow A\nYellow K → D23','USB test only. Disconnect the panel, drivers and external lamp supply. Page 7 of the guide shows exact breadboard holes. Check for shorts before power.','rear'],
 ['Run the test sketch','Upload P04_One_Key.ino to the bare board before attaching the test harness. Reconnect the checked harness with USB removed, then connect USB. Open Serial Monitor at 115200 baud.','Press and release 20 times. Expect green → yellow → both → off. A held press must count once. Send r to reset or ? for status.','The on-screen Press key simulates this cycle. Check the actual switch, display and serial output on the bench.','front','ino'],
 ['Approve the prototype','Check that 20 full releases leave both lights off. Press near each edge and confirm a free return. Check for light bleeding between cells. Keep K3 temporarily taped to K1 in the test plate. Unplug USB, take K3 out the rear and remove K1 from the front. The K5 seats span the full opening. Bond fixed parts only at final installation.','Unplug USB and remove all bench jumpers. Restore the matching panel firmware on the bare Mega before reconnecting anything. Use the final J08, J09 and J10 paths in the guide.','Never leave D22 or D23 wired to LEDs in the panel. Do not duplicate the pull-up or series resistors.','built','guide']
];
const printPart=n=>parts[n][3].length;
let renderer,cam,scene,orbit,phase=1,mode='exploded',single=-1,step=-1,lights=3,clicks=0,down=false,group={},mat={},fake=false,hideTags=false;
const all=['k1','k2','k3','lG','lY','g','y','sG','sY','sw'];
const views={
 exploded:[all,[1,.43,.38],1],
 built:[all,[.59,.37,1],0],
 front:[all,[0,0,1],0],rear:[all,[0,0,-1],0],
 plate:[['sample','k1','k2'],[.66,.46,1],0],
 lenses:[['k2','lG','lY'],[.77,.35,.88],.46],
 switch:[['k1','k2','lG','lY','sw','k3'],[1,.48,.39],.83],
 leds:[['k3','sw','sG','sY','g','y'],[1,.46,-.58],.95],
 layout:[['k1','k2','k3','sG','sY','lG','lY','sample'],[0,0,1],0],
 tact:[['sw','k3'],[.76,.55,.86],.90],
 holder:[['g','y','sG','sY','k3'],[1,.41,-.68],.98],
 rearAngle:[all,[.6,.48,-1],0]
};
const custom={lG:[20,19,0],lY:[20,18,0],k1:[-16,19,0],k2:[-15,-4,0],k3:[-16,-24,0],sample:[15,-13,0],sG:[6,18,0],sY:[6,19,0]};
const bytes=x=>Uint8Array.from(atob(x),c=>c.charCodeAt(0));
function save(key){
 const [name,raw]=asset.files[key];if(!raw)return;
 const blob=URL.createObjectURL(new Blob([bytes(raw)],{type:key==='guide'?'application/pdf':'application/octet-stream'})),a=document.createElement('a');
 a.href=blob;a.download=name;a.click();setTimeout(()=>URL.revokeObjectURL(blob),30000)
}
for(const key of ['guide','stp','prints'])$(key).onclick=()=>save(key);
function material(color,rough=.58,metal=.03){return new T.MeshStandardMaterial({color,roughness:rough,metalness:metal})}
function add(p,geo,mt,x=0,y=0,z=0){
 let m=new T.Mesh(geo,mt);m.position.set(x,y,z);p.add(m);return m
}
function cyl(p,r,h,mt,x,y,z){
 let g=new T.CylinderGeometry(r,r,h,54);g.rotateX(Math.PI/2);return add(p,g,mt,x,y,z)
}
function mesh(m){
 const g=new T.BufferGeometry();g.setAttribute('position',new T.Float32BufferAttribute(m.v,3));g.setIndex(m.f);
 return toCreasedNormals(g,.55)
}
const black=material('#262b30'),front=material('#3a4146'),metal=material('#bdc5c7',.31,.68),nickel=material('#bdc6cb',.34,.48),plunger=material('#302e2e'),seat=material('#363e41');
let actuator;
function model(){
 for(const [k,item] of Object.entries(asset.parts)){
  let g=group[k]=new T.Group();g.name=k;scene.add(g);
  if(k==='sw'){
   const sw=add(g,new T.BoxGeometry(6,6,3.25),black,0,0,-3.925);
   add(g,new T.BoxGeometry(5.92,5.92,.15),nickel,0,0,-2.225);
   cyl(g,2.06,.10,black,0,0,-2.11);actuator=cyl(g,1.73,.96,plunger,0,0,-1.73);
   for(let x of [-1,1])for(let y of [-1,1]){
    cyl(g,.35,.14,black,x*2.27,y*2.27,-2.08);
    add(g,new T.BoxGeometry(.49,.68,3.97),metal,x*3.25,y*2.25,-6.905);
    add(g,new T.BoxGeometry(.86,.68,.60),metal,x*3,y*2.25,-5.25)
   }
  }else if(['g','y'].includes(k)){
   let y=k==='g'?5.2:-5.2;const mt=mat[k]=material(k==='g'?'#55bd57':'#ffbe1c',.24);
   cyl(g,1.98,.90,mt,0,y,-7.60);cyl(g,1.50,3.5,mt,0,y,-5.4);
   add(g,new T.SphereGeometry(1.50,40,22),mt,0,y,-3.65);
   for(let x of [-1.27,1.27]){
    let len=x>0?5:4.2;
    add(g,new T.BoxGeometry(.45,.45,len),metal,x,y,-8.05-len/2)
   }
  }else{
   let mt=k==='k1'?black:k==='k2'?front:k==='k3'?black:k.startsWith('s')&&k!=='sample'?seat:k==='sample'?material('#819399'):mat[k]=material('#efece1',.34);
   add(g,mesh(item),mt);
   if(k==='lG'){
    let c=document.createElement('canvas');c.width=640;c.height=260;
    let ctx=c.getContext('2d');ctx.fillStyle='#132120';ctx.textAlign='center';ctx.textBaseline='middle';ctx.font='700 181px Arial';ctx.fillText('GUN',320,144);
    let tx=new T.CanvasTexture(c);tx.colorSpace=T.SRGBColorSpace;
    add(g,new T.PlaneGeometry(9.83,3.95),new T.MeshBasicMaterial({map:tx,transparent:true,depthWrite:false}),0,3.1,3.815)
   }
  }
 }
}
function fit(reorient){
 if(!renderer)return;
 const bounds=new T.Box3().makeEmpty();
 for(let p of Object.values(group))if(p.visible)bounds.expandByObject(p,true);
 const target=bounds.getCenter(V()),dir=reorient?V(...(single>=0?[.64,.45,1]:views[mode][1])).normalize():cam.position.clone().sub(orbit.target).normalize();
 orbit.target.copy(target);cam.position.copy(target).addScaledVector(dir,160);cam.lookAt(target);cam.updateMatrixWorld();
 const w=stage.clientWidth,h=stage.clientHeight;let maxX=0,maxY=0;
 for(const g of Object.values(group))if(g.visible)g.traverse(o=>{
  if(!o.geometry)return;
  const p=o.geometry.attributes.position,m=cam.matrixWorldInverse.clone().multiply(o.matrixWorld),v=V();
  for(let i=0;i<p.count;i+=2){v.fromBufferAttribute(p,i).applyMatrix4(m);maxX=Math.max(maxX,Math.abs(v.x));maxY=Math.max(maxY,Math.abs(v.y))}
 });
 let availH=h-(hideTags?35:130),availW=w*(hideTags?.96:.88);
 if(mode==='rear'&&single<0&&!hideTags)availW=Math.min(w-194,availW);
 let px=Math.max(2,Math.min(availW/(2*maxX),Math.max(120,availH)/(maxY*2),Math.max(150,h*(hideTags?.87:.65))/Math.max(2*maxY,8)));
 cam.left=-w/px/2;cam.right=-cam.left;cam.top=h/px/2;cam.bottom=-cam.top;
 cam.zoom=1;cam.updateProjectionMatrix();orbit.update();draw()
}
function place(){
 const include=single<0?views[mode][0]:parts[single][3];
 for(let [k,g] of Object.entries(group)){
  g.visible=include.includes(k);
  g.position.fromArray(asset.parts[k].offset).multiplyScalar(phase);
  if(single>=0){g.position.set(0,0,0);if(k.startsWith('s')&&k!=='sw')g.position.y=k==='sG'?-1:1}
  else if(mode==='layout'&&g.visible){g.position.fromArray(custom[k]);if(k==='k1')g.rotation.x=Math.PI}
  if(mode!=='layout'||single>=0)g.rotation.x=0;
  if(mode==='plate'&&k==='k2')g.position.z=0;
  if(down&&['lG','lY','k2'].includes(k))g.position.z-=.55;
 }
 actuator.position.z=-1.73-(down?.25:0);
}
function illuminate(v){
 lights=v;
 for(let b of document.querySelectorAll('[data-lit]'))b.setAttribute('aria-pressed',+b.dataset.lit===v);
 if(!renderer)return;
 for(const [k,n,lit,glow] of [['G',1,'#91ed81','#62d13c'],['Y',2,'#ffcc56','#ed9300']]){
  const l=mat['l'+k],on=!!(v&n)&&mode!=='layout';
  l.color.set(on?lit:'#b8bcaf');l.emissive.set(on?glow:'#000000');l.emissiveIntensity=on?.43:0;
  mat[k.toLowerCase()].emissive.copy(l.emissive);mat[k.toLowerCase()].emissiveIntensity=.37
 }
 draw()
}
function labelOverlay(){
 const e=$('overlay');e.innerHTML='';
 if(!$('tags').checked||hideTags||single>=0)return;
 const w=stage.clientWidth,h=stage.clientHeight,small=w<620;
 let labels=[];
 if(mode==='rear'&&cam.position.z<-105&&phase===0){
  labels=[['g',[1.27,5.2,-13.05],'Green A',-1,'#17664c'],['g',[-1.27,5.2,-12.25],'Green K',1,'#17664c'],['sw',[-3.25,2.25,-8.89],'1  /  D7',1],['sw',[3.25,-2.25,-8.89],'4  /  GND',-1],['y',[1.27,-5.2,-13.05],'Yellow A',-1,'#946207'],['y',[-1.27,-5.2,-12.25],'Yellow K',1,'#946207']];
 }else if(phase>.50&&mode==='exploded'){
  labels=[['lG',[0,3.1,3.75],'K4   Lenses',-1],['k1',[0,-8.4,1],'K1   Bezel',1],['k2',[0,6.2,.8],'K2   Shuttle',-1],['sw',[1,-2,-3],'B3F-1000',1],['k3',[0,7,-6],'K3   Socket',-1],['y',[0,-5.2,-5],'LEDs',1,'#856010'],['sG',[0,6,-9],'K5   Seats',-1]];
 }else return;
 let loc=new Map(),out='';
 for(const [k,p,label,side,color='#274c52'] of labels){
  const v=V(...p).applyMatrix4(group[k].matrixWorld).project(cam);
  let x=w*(v.x+1)/2,y=h*(1-v.y)/2;
  if(x<0||x>w||y<45||y>h-50)continue;
  let title=small&&mode!=='rear'?label.split(' ')[0].replace('B3F-1000','SW'):label;
  const bw=(small?6.6:7.1)*title.length+16,bh=23;
  let dx=Math.max(8+bw/2,Math.min(w-bw/2-8,x)),dy=side<0?Math.max(79,(h*.5-90)*.28+60):Math.min(h-83,h-60-(h*.5-90)*.28);
  if(mode==='rear'){dx=w/2+side*Math.min(w/2-bw/2-8,Math.abs(x-w/2)+(small?95:170));dy=y}
  if(mode!=='rear'&&Math.abs(y-dy)<16)continue;
  const taken=loc.get(side)||[];
  if(taken.some(a=>Math.abs(a[0]-dx)<(a[1]+bw)*.5+4&&Math.abs(a[2]-dy)<bh+4))continue;
  taken.push([dx,bw,dy]);loc.set(side,taken);
  out+='<path d="M '+x+' '+y+' L '+dx+' '+dy+'" stroke="'+color+'" stroke-width="1.15"/><circle cx="'+x+'" cy="'+y+'" r="3.3" fill="'+color+'" stroke="white"/><rect rx="4" x="'+(dx-bw/2)+'" y="'+(dy-bh/2)+'" width="'+bw+'" height="'+bh+'" fill="#fffffc" stroke="#c7d4d1"/><text x="'+dx+'" y="'+(dy+4)+'" text-anchor="middle" font-size="'+(small?11:12)+'" font-family="Menlo, monospace" font-weight="600" fill="'+color+'">'+title+'</text>';
 }
 e.innerHTML=out
}
function draw(){if(renderer){renderer.render(scene,cam);labelOverlay()}}
function update(){
 for(let b of document.querySelectorAll('[data-mode]'))b.setAttribute('aria-pressed',single<0&&b.dataset.mode===mode);
 for(let b of document.querySelectorAll('[data-key]'))b.setAttribute('aria-pressed',+b.dataset.key===single);
 $('info').textContent=single>=0?parts[single][4]:'Slide the assembly apart or use Press key to preview the four lamp states. The real switch needs the separate bench sketch.';
 $('home').hidden=single<0;
 $('spread').value=Math.round(phase*100);$('value').textContent=$('spread').value+'%';
 $('caption').innerHTML='<b>'+(single>=0?parts[single][0]+'   /   '+parts[single][1].toUpperCase():mode==='rear'?'REAR   /   VERIFY LEAD POLARITY':mode==='layout'?'TWO PLATES   /   PART INVENTORY':'GUN   /   10 PIECES')+'</b>'+(fake?'Static view • WebGL 2 unavailable':mode==='rear'?'Assumes anodes on your left · Sketch pins only':'Drag to orbit · Scroll to zoom · Shift-drag to pan');
 if(renderer){place();fit(true)}
}
function view(m,i=-1){mode=m;single=i;phase=i>=0?0:views[m][2];down=false;update()}
function stepTo(i){
 step=i;$('parts').hidden=i>=0;$('steps').hidden=i<0;
 $('inspect').setAttribute('aria-pressed',i<0);$('walk').setAttribute('aria-pressed',i>=0);
 if(i<0){view('exploded');illuminate(3);return}
 let [name,a,b,hint,m,key]=guide[i];$('chapter').textContent='Step '+(i+1)+' / 8';$('stepTitle').textContent=name;
 $('stepList').innerHTML=guide.map((g,j)=>'<button data-step="'+j+'" aria-pressed="'+(i===j)+'" aria-label="'+g[0]+'">'+(j+1)+'</button>').join('');
 $('instructions').innerHTML='<p>'+a+'</p>'+(i===5?'<pre>'+b+'</pre>':'<p>'+b+'</p>')+'<div class="hint">'+hint+'</div>'+(key?'<button class="get" id="stepFile">'+({ino:'Test sketch',guide:'Bench guide',prints:'Print files'})[key]+' ↓</button>':'');
 if(key)$('stepFile').onclick=()=>save(key);
 $('prev').disabled=i===0;$('next').textContent=i===7?'Back to parts':'Next step';
 view(m);if(i===6){clicks=0;$('count').textContent='0'}illuminate(i===7?3:0)
}
function press(on){
 if(!renderer||on===down)return;
 if(on){
  if(single>=0||!['built','front'].includes(mode)||phase>0)view('built');
  clicks++;$('count').textContent=clicks;illuminate(clicks%4)
 }
 down=on;$('press').classList.toggle('hold',on);place();draw()
}
$('pieces').innerHTML=parts.map(([id,title,desc],i)=>'<button data-key="'+i+'"><b class="'+(i>4?'buy':'')+'">'+id+'</b><span>'+title+'<small>'+desc+'</small></span><i>×'+printPart(i)+'</i></button>').join('');
$('pieces').onclick=e=>{let b=e.target.closest('[data-key]');if(b)view('exploded',single===+b.dataset.key?-1:+b.dataset.key)};
$('home').onclick=()=>view('exploded');$('inspect').onclick=()=>stepTo(-1);$('walk').onclick=()=>stepTo(0);
$('stepList').onclick=e=>{if(e.target.dataset.step)stepTo(+e.target.dataset.step)};
$('next').onclick=()=>stepTo(step===7?-1:step+1);$('prev').onclick=()=>stepTo(step-1);
for(let b of document.querySelectorAll('[data-mode]'))b.onclick=()=>view(b.dataset.mode);
for(let b of document.querySelectorAll('[data-lit]'))b.onclick=()=>{if(single>=0||mode==='layout')view('built');illuminate(+b.dataset.lit)};
$('spread').oninput=e=>{
 if(single>=0||mode!=='exploded'){single=-1;mode='exploded'}
 phase=+e.target.value/100;update()
};
$('tags').onchange=draw;
$('fit').onclick=()=>fit(false);
for(let [n,f] of [['minus',.8],['plus',1.25]])$(n).onclick=()=>{cam.zoom=T.MathUtils.clamp(cam.zoom*f,.5,7);cam.updateProjectionMatrix();draw()};
$('press').onpointerdown=e=>{if(e.button===0){e.preventDefault();$('press').setPointerCapture(e.pointerId);press(true)}};
for(let s of ['pointerup','lostpointercapture','pointercancel'])$('press').addEventListener(s,()=>press(false));
$('press').onkeydown=e=>{if(['Enter',' '].includes(e.key)){e.preventDefault();if(!e.repeat)press(true)}};
$('press').onkeyup=()=>press(false);window.addEventListener('blur',()=>press(false));
function start(){
 scene=new T.Scene();cam=new T.OrthographicCamera(-45,45,32,-32,.1,600);cam.position.set(120,50,40);
 renderer=new T.WebGLRenderer({antialias:true,alpha:true,preserveDrawingBuffer:true});
 renderer.setPixelRatio(Math.min(2.5,devicePixelRatio));stage.prepend(renderer.domElement);
 const pm=new T.PMREMGenerator(renderer),room=new RoomEnvironment();scene.environment=pm.fromScene(room,.045).texture;scene.environmentIntensity=.66;pm.dispose();room.dispose();
 const sun=new T.DirectionalLight('#fffaf2',2.05);sun.position.set(55,90,55);scene.add(sun);
 const back=new T.DirectionalLight('#e1ecff',1.36);back.position.set(-60,45,-80);scene.add(back);
 orbit=new OrbitControls(cam,renderer.domElement);orbit.minZoom=.45;orbit.maxZoom=7;orbit.addEventListener('change',draw);
 model();const resize=()=>{renderer.setSize(stage.clientWidth,stage.clientHeight,false);fit(false)};
 resize();new ResizeObserver(resize).observe(stage);view('exploded');illuminate(3);
 window.shot=(m,light,tag=false)=>{hideTags=!tag;$('tags').checked=tag;view(m);illuminate(light);return true};
 window.ok=true
}
try{start()}catch(err){
 console.warn(String(err));fake=true;renderer=null;$('poster').src='data:image/png;base64,'+asset.poster;$('poster').hidden=false;
 for(let el of document.querySelectorAll('#modes,#zoom,#labels,.foot'))el.hidden=true;
 $('home').hidden=true;$('pieces').onclick=e=>{let b=e.target.closest('[data-key]');if(b)$('info').textContent=parts[+b.dataset.key][4]};
 $('parts').querySelector('.lead').textContent='Select a part for details. Open the STEP files in a CAD viewer for 3D inspection.';update()
}