import * as T from 'three';
import {OrbitControls} from 'three/examples/jsm/controls/OrbitControls.js';
import {RoomEnvironment} from 'three/examples/jsm/environments/RoomEnvironment.js';
import {toCreasedNormals} from 'three/examples/jsm/utils/BufferGeometryUtils.js';
const $=id=>document.getElementById(id),V=(...a)=>new T.Vector3(...a),stage=$('stage');
const bytes=x=>Uint8Array.from(atob(x),c=>c.charCodeAt(0));
function save(key){
 const [name,raw]=asset.files[key];if(!raw)return;
 const blob=URL.createObjectURL(new Blob([bytes(raw)],{type:key==='guide'?'application/pdf':'application/octet-stream'})),a=document.createElement('a');
 a.href=blob;a.download=name;a.click();setTimeout(()=>URL.revokeObjectURL(blob),30000)
}
for(const key of ['guide','stp','prints'])$(key).onclick=()=>save(key==="stp"&&j?"jstp":key);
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
function fit(reorient){
 if(!renderer)return;
 const bounds=new T.Box3().makeEmpty();
 for(let p of Object.values(group))if(p.visible)bounds.expandByObject(p,true);
 const target=bounds.getCenter(V()),dir=reorient?V(...(single>=0?[.64,.45,1]:views[mode][1])).normalize():cam.position.clone().sub(orbit.target).normalize();
 orbit.target.copy(target);cam.position.copy(target).addScaledVector(dir,300);cam.lookAt(target);cam.updateMatrixWorld();
 const w=stage.clientWidth,h=stage.clientHeight;let maxX=0,maxY=0;
 for(const g of Object.values(group))if(g.visible)g.traverse(o=>{
  if(!o.geometry)return;
  const p=o.geometry.attributes.position,m=cam.matrixWorldInverse.clone().multiply(o.matrixWorld),v=V();
  for(let i=0;i<p.count;i+=2){v.fromBufferAttribute(p,i).applyMatrix4(m);maxX=Math.max(maxX,Math.abs(v.x));maxY=Math.max(maxY,Math.abs(v.y))}
 });
 let availH=h-(hideTags?8:155),availW=w*(hideTags?.97:.92);
 if(mode==='rear'&&single<0&&!hideTags)availW=Math.min(w-194,availW);
 let px=Math.max(.25,Math.min(availW/(2*maxX),Math.max(120,availH)/(maxY*2),Math.max(150,h*(hideTags?.97:.65))/Math.max(2*maxY,8)));
 cam.left=-w/px/2;cam.right=-cam.left;cam.top=h/px/2;cam.bottom=-cam.top;
 cam.zoom=1;cam.updateProjectionMatrix();orbit.update();draw()
}
let renderer,cam,scene,orbit,phase=1,mode='exploded',single=-1,step=-1,clicks=0,down=false,group={},fake=false,hideTags=false,j=0,idx=6,parts,guide,views;
const models=[],acts=[[],[]],dials=[['INST O/S','LOFT','O/S','T LAD','TL','OFF','DIRECT','TGT FIND','DT','DL','L','OFF SET','AGM-45'],['OFF','R FWD','R WING','R AFT','STORES','L AFT','L WING','L FWD']];
const mech=['cap','grip','rods','ring','pin','screw'],slide=['cap','rods','ring'];
function load(n){
 j=n;idx=j?0:6;clicks=0;down=false;
 const data=asset.parts[j],keys=Object.keys(data),sel=j?'JETT':'DELIVERY',pin=j?'D14':'D15';
 $('inside').onclick=()=>view(mode==='mechanism'?'built':'mechanism');
 $('del').setAttribute('aria-pressed',j===0);$('jet').setAttribute('aria-pressed',j===1);
 $('selector').textContent=sel+'  /  '+(j?'Red center':'Black center');
 parts=[
 ['01',j?'Red center':'Black center',j?'Jett button · Ø25.2':'Mode button · Ø28.5',['cap'],'Three blind sockets face the grip. Seat rod ends 2 mm deep. The face artwork turns with the grip.'],
 ['02','Slide rods','Polished Ø3 × 18 mm',['rods'],'Match the three lengths. Bond only the ends into the cap and ring, never to the grip.',3],
 ['03',j?'Octagonal grip':'Ribbed grip',j?'Jett grip · standard bore shown':'Mode grip · Ø3.36 bore',['grip'],'The grip turns with the shaft. Tap the side pilot M3 × 0.5. Set the underside 7.40 mm above the test plate.'],
 ['04','Thrust ring','Blind holes toward pilot',['ring'],'The smooth back presses both tacts. Insert each rod 1.5 mm into the front. The center opening clears the shaft.'],
 ...j?[]:[['05','Index pin','White · Ø3.1 × 8 mm',['pin'],'The white end sits flush with the front of the flange. The other end projects 4.8 mm toward the plate.'],['06','Fixed stop','Black · below the shaft',['stop'],'Seat both feet in the two lower holes. The pin should meet the arc just beyond each end detent.']],
 ['07','Test plate','Noon notch · 60 × 60 × 3 mm',['plate'],'Smooth face toward pilot. The solder pockets open at the rear. Each narrow radial slot marks a position.'],
 ['08','Push switches',j?'T3 + T4 · D14':'T1 + T2 · D15',['tacts'],'Two B3F-1000 switches in parallel. Check both separately before linking them. Only the plungers move.',2],
 ['09','Rotary switch',j?'Adafruit 2925 · SP8T':'NKK FR01AR16PB-S',['switch'],j?'Locate the tab at pilot left. Meter common A and label the contacts in clockwise order.':'Verify codes 0 through F without stops. Set code 7 at DIRECT before clamping.'],
 ['10','Washer + nut','Retain rotary from front',['washer','nut'],'The washer goes against the front face. Verify full engagement and free ring movement.',2],
 ['11','Set screw','M3 × 4 mm · socket',['screw'],'A long hex key reaches the recessed screw through the rim. The model shows the screw core without threads.',1]
 ];
 const fixed=keys.filter(k=>!mech.includes(k)&&k!=='stop'),angle=[.59,.37,1];
 views={exploded:[keys,[1,.35,.42],1],built:[keys,angle,0],front:[keys,[0,0,1],0],rear:[keys,[0,0,-1],0],
 plate:[['plate'],[.46,.35,-1],0],base:[fixed,[.4,.5,1],0], mount:[fixed,[1,.3,.55],.8],stop:[fixed.concat(['stop','pin','grip']),[.54,.8,1],.41],
 shuttle:[['cap','rods','ring','grip'],[1,.36,.48],.77],mechanism:[['cap','rods','ring','tacts','switch','nut','washer'],[1,.16,.18],0],side:[keys,[1,0,0],0],bottom:[mech,[.44,.37,-1],.18]};
 guide=[
 ['Print one test station','Use the supplied orientation and 100% scale. Print the '+sel+' plate, cap, grip and one thrust ring.'+(j?' Measure the 2925 shaft before choosing the grip.':' Add the black arc and white stop pin.'),'Use 0.20 mm first and normal layers and 0.42 mm lines. See page 2 for wall counts and material.','This view shows the two rear solder pockets. Keep the noon notch at the top.','plate','prints'],
 ['Check the contacts','Check each B3F diagonal unpowered. It should close only while pressed. Meter the rotary before installing it.',j?'The middle terminal is common A. Choose OFF, then mark the other seven throws in clockwise order.':'Find C and weights 1, 2, 4, 8. Check 16 positions with the arc and pin removed. Mark code 7.','The terminal models are for clearance. Use the meter and part drawings for identification.','mount'],
 ['Seat the fixed parts','Install the two tacts on the front, plungers toward the pilot. Route their leads into the rear recesses. Verify each contact before joining the pair.',j?'Install the 2925 from the rear with the locating tab on pilot left. Fit washer then nut.':'Install the NKK from the rear. Fit the washer and nut. Seat the arc at six o’clock and fit the pin flush in the grip rim.',j?'Leave the red selector unrestricted.':'Test the arc with the white pin aligned to DIRECT at code 7.',''+(j?'base':'stop')],
 ['Dry-fit the sliders','Use three smooth Ø3 × 18 mm rods. Deburr both ends. Check that they slide freely through all three Ø3.50 guides.','Seat rods 1.5 mm in the ring, pass them through the grip and seat 2 mm into the cap. The ring faces the tacts smooth side down.','After checking fit, bond the ends off the shaft in two stages as shown on page 5.','shuttle'],
 ['Set the height','Tap the Ø2.5 pilot M3 × 0.5 before installing the grip. Set its underside 7.40 mm above the plate. Align '+(j?'the triangle to OFF.':'the white pin to DIRECT on 7.'),'Snug the M3 × 4 screw. Check about 1.08 mm under the cap and 0.10 mm over the tacts in the nominal position.','The tacts supply the return force. Verify both contacts open when released.','side'],
 ['Wire the Mega','USB unplugged. Link the metered diagonals in parallel. Follow the rear diagram on page 6.',j?'A → GND\nCW 1–7 → D47–D53\nCW 8 → A3\nT3.1 + T4.1 → D14\nT3.4 + T4.4 → GND':'C → GND\n1 / 2 / 4 / 8 → D26 / 27 / 28 / 29\nT1.1 + T2.1 → D15\nT1.4 + T2.4 → GND','No external power or lamps. Upload the test sketch to the bare board before plugging in the harness.','rear','ino'],
 ['Sweep and press','Connect USB. Open Serial Monitor at 115200 baud. Check both directions. Press once at each position and watch '+pin+'.','Check that the code stays put during a press. Send r while released and count 20 full press and release cycles.','The buttons below operate only the 3D preview. The actual test runs over USB.','front'],
 ['Move to the panel','Check return at each edge and detent. Rotation alone must never count as a press. Record the results in the bench CSV.','Unplug USB. Loosen the side screw and lift the captive assembly together. Remove the nut, washer and rotary. Use fresh tacts on the final face if removal risks damage.','Restore the 09 panel firmware on the bare Mega and retest the installed mechanism before connecting DCS.','built','guide']];
 $('pieces').innerHTML=parts.map(([id,title,desc,keys,hint,q],i)=>'<button data-key="'+i+'"><b class="'+(q?'buy':'')+'">'+id+'</b><span>'+title+'<small>'+desc+'</small></span><i>×'+(q||1)+'</i></button>').join('');
 if(renderer){
  for(const g of Object.values(group))g.visible=false;
  group=models[j];
 }else if(fake){$('poster').src='data:image/png;base64,'+asset.poster[j]}
 stepTo(-1);document.querySelector('aside').scrollTop=0
}
function model(){
 const black=material('#242729'),shiny=material('#b5bbbd',.34,.52),white=material('#eee2c9');
 asset.parts.forEach((data,n)=>{
 let set=models[n]={};
 for(const [k,item] of Object.entries(data)){
  let g=set[k]=new T.Group();g.name=k;scene.add(g);g.visible=false;
  if(k==='tacts'){
   for(const side of [1,-1]){
    let d=(n?11.5:11)*side;
    add(g,new T.BoxGeometry(6,6,3.25),black,0,d,1.625);
    add(g,new T.BoxGeometry(5.94,5.94,.15),shiny,0,d,3.325);
    acts[n].push(cyl(g,1.75,.9,white,0,d,3.85));
    for(const a of [-1,1])for(const b of [-1,1]){
     add(g,new T.BoxGeometry(.46,.7,4),shiny,a*3.25,d+b*2.25,-1.5);
     add(g,new T.BoxGeometry(.91,.66,.67),shiny,a*3,d+b*2.25,.33);
     cyl(g,.34,.12,black,a*2.3,d+b*2.3,3.46)
    }
   }
  }else{
   const metal=['nut','washer','screw','rods','switch'].includes(k);
   add(g,mesh(item),material(item.color,metal?.34:.56,metal?.52:.035));
   for(let layer of item.marks||[])add(g,mesh(layer),new T.MeshBasicMaterial({color:layer.color,side:T.DoubleSide}));
   if(k==='switch'){
    if(n)cyl(g,8.12,3.3,black,0,0,-11.22);
    else add(g,new T.BoxGeometry(13.11,11.01,6.4),material('#273443'),0,0,-11.6)
   }
  }
 }
 })
}
function place(){
 const include=single<0?views[mode][0]:parts[single][3];
 const theta=single>=0?0:-(idx-(j?0:6))*(j?45:22.5)*Math.PI/180;
 for(const [k,g] of Object.entries(group)){
  g.visible=include.includes(k);
  g.position.fromArray(asset.parts[j][k].offset).multiplyScalar(phase);
  g.rotation.z=mech.includes(k)?theta:0;
  if(mech.includes(k))g.position.applyAxisAngle(V(0,0,1),theta);
  if(down&&slide.includes(k))g.position.z-=.35;
  if(single>=0&&k==='nut')g.position.z=3;
 }
 for(let p of acts[j])p.position.z=3.85-(down?.25:0)
}
function labelOverlay(){
 const e=$('overlay');e.innerHTML='';
 if(!$('tags').checked||hideTags||single>=0)return;
 const w=stage.clientWidth,h=stage.clientHeight,small=w<620;
 let labels=[];
 if(mode==='rear'&&cam.position.z<-105&&phase===0){
 for(const s of [1,-1]){
  const y=(j?11.5:11)*s,num=(j?3:1)+(s<0?1:0);
  labels.push(['tacts',[-3.25,y+2.25,-3.5],'T'+num+'.1   D'+(j?14:15),1],['tacts',[3.25,y-2.25,-3.5],'T'+num+'.4   GND',-1])
 }
 }else if(phase>.5&&mode==='exploded'){
 labels=[['cap',[0,8,25.4],'01 Cap',-1],['rods',[4.68,-8.1,14],'02 Rods',1],['grip',[0,15,19],'03 Grip',-1],['ring',[0,-12,5],'04 Ring',1],['tacts',[0,j?11.5:11,4.3],'08 Tacts',-1],['plate',[9,-23,0],'07 Plate',1],['switch',[0,6,-8],'09 Rotary',-1]];
 if(!j)labels.push(['pin',[0,19.7,6],'05 Pin',-1],['stop',[1,-19,6],'06 Stop',1]);
 labels.push(['nut',[.2,2,2],'10 Nut',-1],['screw',[j?6:4.55,0,9.25],'11 Screw',1]);
 }else return;
 let loc=new Map(),out='';
 for(const [k,p,label,side,color='#274c52'] of labels){
  const v=V(...p).applyMatrix4(group[k].matrixWorld).project(cam);
  let x=w*(v.x+1)/2,y=h*(1-v.y)/2;
  if(x<0||x>w||y<45||y>h-50)continue;
  let title=small&&mode!=='rear'?label.split(' ')[0].replace('B3F-1000','SW'):label;
  const bw=(small?6.6:7.1)*title.length+16,bh=23;
  let dx=Math.max(8+bw/2,Math.min(w-bw/2-8,x)),dy=side<0?Math.max(79,(h*.5-118)*.28+60):Math.min(h-83,h-60-(h*.5-118)*.28);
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
 $('info').textContent=single>=0?parts[single][4]:'';
 $('home').hidden=single<0;
 $('spread').value=Math.round(phase*100);$('value').textContent=$('spread').value+'%';
 $('caption').innerHTML='<b>'+(single>=0?parts[single][1].toUpperCase():j?'JETT    /    8 DETENTS':'DELIVERY    /    13 DETENTS')+'</b>'+(fake?'Open the PDF for detailed assembly views':mode==='rear'?'Rear view · Verify each diagonal before soldering':mode==='mechanism'?'Grip hidden · Hold Press center to move the ring':'Drag to orbit · Scroll to zoom · Shift-drag to pan');
 $('inside').setAttribute('aria-pressed',mode==='mechanism'&&single<0);
 readout();
 if(renderer){place();fit(true)}
}
function view(m,i=-1){mode=m;single=i;phase=i>=0?0:views[m][2];down=false;$('press').classList.remove('hold');update()}
function stepTo(i){
 step=i;$('parts').hidden=i>=0;$('steps').hidden=i<0;
 $('inspect').setAttribute('aria-pressed',i<0);$('walk').setAttribute('aria-pressed',i>=0);
 if(i<0){view('exploded');return}
 let [name,a,b,hint,m,key]=guide[i];$('chapter').textContent='Step '+(i+1)+' / 8';$('stepTitle').textContent=name;
 $('stepList').innerHTML=guide.map((g,j)=>'<button data-step="'+j+'" aria-pressed="'+(i===j)+'" aria-label="'+g[0]+'">'+(j+1)+'</button>').join('');
 $('instructions').innerHTML='<p>'+a+'</p>'+(i===5?'<pre>'+b+'</pre>':'<p>'+b+'</p>')+'<div class="hint">'+hint+'</div>'+(key?'<button class="get" id="stepFile">'+({ino:'Test sketch',guide:'Bench guide',prints:'Print files'})[key]+' ↓</button>':'');
 if(key)$('stepFile').onclick=()=>save(key);
 $('prev').disabled=i===0;$('next').textContent=i===7?'Back to parts':'Next step';
 view(m);if(i===6){clicks=0;$('count').textContent='0'}readout()
}
function readout(){
 const l=dials[j],p=j?(idx===7?'A3':'D'+(47+idx)):'Code '+(idx+1).toString(16).toUpperCase();
 $('readout').innerHTML=l[idx]+'<small>'+p+' · '+(idx+1)+' / '+l.length+'</small>';
 $('cc').disabled=!j&&!idx;$('cw').disabled=!j&&idx===12;$('count').textContent='D'+(j?14:15)+(down?' LOW':' HIGH')+' · '+clicks;
}
function turn(d){
 if(!renderer||down)return;
 idx=d===0?(j?0:6):j?(idx+d+8)%8:Math.max(0,Math.min(12,idx+d));
 if(single>=0||mode!=='front'&&mode!=='built'||phase>0)view('front');
 else{place();draw();readout()}
}
function press(on){
 if(!renderer||on===down)return;
 if(on){
 if(single>=0||!['built','front','mechanism','side'].includes(mode)||phase>0)view('mechanism');
 clicks++
 }
 down=on;$('press').classList.toggle('hold',on);readout();place();draw()
}
$('cc').onclick=()=>turn(-1);$('cw').onclick=()=>turn(1);$('zen').onclick=()=>turn(0);
$('del').onclick=()=>load(0);$('jet').onclick=()=>load(1);
$('pieces').onclick=e=>{let b=e.target.closest('[data-key]');if(b)view('exploded',single===+b.dataset.key?-1:+b.dataset.key)};
$('home').onclick=()=>view('exploded');$('inspect').onclick=()=>stepTo(-1);$('walk').onclick=()=>stepTo(0);
$('stepList').onclick=e=>{if(e.target.dataset.step)stepTo(+e.target.dataset.step)};
$('next').onclick=()=>stepTo(step===7?-1:step+1);$('prev').onclick=()=>stepTo(step-1);
for(let b of document.querySelectorAll('[data-mode]'))b.onclick=()=>view(b.dataset.mode);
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
 model();load(0);const resize=()=>{renderer.setSize(stage.clientWidth,stage.clientHeight,false);fit(false)};
 resize();new ResizeObserver(resize).observe(stage);
 window.shot=(n,m,tag=false)=>{hideTags=!tag;$('tags').checked=tag;load(n);view(m);return true};
 window.ok=true;
}
try{start()}catch(err){
 console.warn(String(err));fake=true;renderer=null;$('poster').hidden=false;
 for(let el of document.querySelectorAll('#modes,#zoom,#labels,.foot'))el.hidden=true;
 load(0)
}