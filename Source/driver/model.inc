import * as T from 'three'
import d from './data.json'
import {OrbitControls} from 'three/examples/jsm/controls/OrbitControls.js'
import {RoundedBoxGeometry} from 'three/examples/jsm/geometries/RoundedBoxGeometry.js'
const $=id=>document.getElementById(id),all=q=>[...document.querySelectorAll(q)], V=(...p)=>new T.Vector3(...p), C=d.colors;
const stage=$('stage'),flat=$('flat'),scene=new T.Scene,cam=new T.OrthographicCamera(-80,80,70,-70,.1,1200);
let mode=0,view='exp',focus='',section=-1,query='',zoom=1,spread=.88,labels=true,plug='J09',cavity='J09.01',renderer,orbit,graph,base,objects=[],guide=[],mat=new Map,bench=()=>mode===1,set=()=>d.sets[+bench()],find=()=>set().find(r=>r.id===focus),plan=()=>d.labels[+bench()];
function light(x,y,z,power){let l=new T.DirectionalLight(0xfff9ee,power);l.position.set(x,y,z);scene.add(l)}
scene.add(new T.HemisphereLight(0xffffff,0xc1d3e4,1.8));light(-20,50,70,1.86);light(30,-20,-40,1.12)
function paint(c){if(typeof c!='string')return c;if(!mat.has(c))mat.set(c,new T.MeshStandardMaterial({color:c,roughness:.63,metalness:c==silver?.42:.05}));return mat.get(c)}
const silver='#b7c6d0',dark='#182a34',gold='#efb758'
function mesh(g,geo,c,x,y,z){let m=new T.Mesh(geo,paint(c));m.position.set(x,-y,z);g.add(m);return m}
function box(g,x,y,z,w,h,l,c,r=0){return mesh(g,r?new RoundedBoxGeometry(w,h,l,2,r):new T.BoxGeometry(w,h,l),c,x,y,z)}
function tube(g,pts,r,c,smooth=false){
 let v=pts.map(([x,y,z])=>V(x,-y,z)),path
 if(smooth)path=new T.CatmullRomCurve3(v)
 else {path=new T.CurvePath();for(let i=1;i<v.length;i++)path.add(new T.LineCurve3(v[i-1],v[i]))}
 return mesh(g,new T.TubeGeometry(path,smooth?28:Math.max(2,v.length*4),r,9,false),c,0,0,0)
}
function ink(w,h,draw,lit=false){
 let cv=document.createElement('canvas');cv.width=Math.round(w*18);cv.height=Math.round(h*18);let k=cv.getContext('2d');k.scale(cv.width/w,cv.height/h);draw(k);
 let map=new T.CanvasTexture(cv);map.colorSpace=T.SRGBColorSpace;map.anisotropy=4
 return lit?new T.MeshBasicMaterial({map,transparent:true,depthWrite:false}):new T.MeshStandardMaterial({map,roughness:.77})}
function poster(g,x,y,z,w,h,draw){return mesh(g,new T.PlaneGeometry(w,h),ink(w,h,draw),x,y,z)}
function print(k,str,x,y,n,c='#fff'){k.font='bold '+n+'px Arial';k.fillStyle=c;k.textAlign='center';k.textBaseline='middle';k.fillText(str,x,y)}
function round(k,x,y,r,col){k.beginPath();k.arc(x,y,r,0,2*Math.PI);k.fillStyle=col;k.fill()}
function tag(g,x,y,z,str,c='#133441',w=18,h=4.6){
 let m=ink(w,h,k=>{k.fillStyle=c;k.beginPath();k.roundRect(0,0,w,h,.85);k.fill();print(k,str,w/2,h/2+.13,Math.min(h*.57,1.62*w/str.length))},true);
 let a=new T.Sprite(new T.SpriteMaterial({map:m.map,depthTest:false,depthWrite:false,transparent:true}));a.position.set(x,-y,z);a.scale.set(w,h,1);a.renderOrder=20;g.add(a);guide.push(a);return a
}
function board(){
 if(!bench()){
 box(base,35,45,-.82,70,90,1.6,'#11483f',.38);
 for(let side of [1,-1]){
 let m=poster(base,35,45,side>0?0:-1.64,70,90,k=>{
 k.fillStyle='#126457';k.fillRect(0,0,70,90)
 for(let i=0;i<26;i++)for(let j=0;j<34;j++){
 let x=3.25+2.54*i,y=3.09+2.54*j
 if(Math.min(x-.75,70-x-.75)<7&&Math.min(y,90-y)<8)continue
 round(k,x,y,.87,'#d2a36d');round(k,x,y,.45,'#122f39')
 }
 for(let x of [4,66])for(let y of [4,86]){round(k,x,y,2.31,'#d0d9cb');round(k,x,y,1.61,'#243743')}
 for(let i=0;i<26;i++)print(k,String.fromCharCode(65+i),3.25+2.54*i,1.18,1.48)
 for(let j=3;j<31;j++)print(k,(j+1)+'',1.12,3.09+j*2.54,1.24)
 if(side>0){for(let r of d.sets[0].filter(r=>r.kind==='Socket')){
 let [x,y]=r.xyz[0];k.strokeStyle='#b6e0c9';k.lineWidth=.22;k.strokeRect(x-1.62,y-1.72,10.86,26.3)
 print(k,'U'+r.id[1],x+3.8,y+11,2.4)}
 k.fillStyle='#0d493e';k.fillRect(16,81,39,8);print(k,'P04    •    LED DRIVER     /    B',35.5,85.3,2.3)
 }
 })
 if(side<0){m.rotation.y=Math.PI;m.material.map.repeat.x=-1;m.material.map.offset.x=1}
 }
 }else for(let u=1;u<=4;u++){
 let a=39*((u-1)%2),b=u<=2?49:0
 box(base,a+17.8,b+22.85,-4.75,35.6,45.7,9.4,'#c8d4d9',.6)
 poster(base,a+17.8,b+22.85,0,35.6,45.7,k=>{
 k.fillStyle='#fcf8ec';k.fillRect(0,0,35.6,45.7);k.fillStyle='#b1bec6';k.fillRect(16,0,3.6,45.7)
 for(let i=0;i<10;i++){let x=13.97+(i-4+(i>4?2:0))*2.54;print(k,'ABCDEFGHIJ'[i],x,.86,1.18,dark)
 for(let j=0;j<17;j++){let y=2.53+j*2.54;k.fillStyle='#acb5b4';k.fillRect(x-.86,y-.86,1.72,1.72);k.fillStyle='#182c37';k.fillRect(x-.55,y-.55,1.1,1.1);if(i===0)print(k,j+1,1.2,y,1.2,dark)}}
 print(k,'U'+u,17.8,2.2,1.82,dark)})
 tag(base,a+17.8,b+44,2,'U'+u,'#09655c',7,3.7)
 }}
function ic(g,r){
 let [x,y]=r.xyz[0],chip=r.kind==='Chip',h=bench()?0:4.5,cx=x+3.81,cy=y+11.43
 if(!chip){
 for(let a of [x,x+7.62])box(g,a,cy,2.1,2.55,25.3,4.15,'#1c2731',.26);
 for(let dy of [0,5.08,12.7,17.78,22.86])box(g,cx,y+dy,2,6,1.28,3.6,'#233340',.15)
 for(let [i,j]of r.xyz){box(g,i,j,4.22,1.63,1.67,.25,silver,.12);box(g,i,j,4.38,.73,1.01,.09,'#132027');box(g,i,j,-1,.43,.48,4.5,silver)}
 }else{
 box(g,cx,cy,h+2.1,6.58,25.12,3.9,'#1c252e',.42)
 for(let [i,j] of r.xyz){let n=i<cx?1:-1;box(g,i,j,h+.55,.31,.78,2.85,silver);box(g,i+n*.4,j,h+1.86,1.04,.92,.37,silver)}
 let k=poster(g,cx,cy,h+4.08,24.27,5.79,a=>{a.fillStyle='#233039';a.fillRect(0,0,25,6)
 print(a,'TPIC6B595N',12.8,2.15,1.88,'#f8f8e4');print(a,'U'+r.id[1]+'     •     P04',12.7,4.36,1.3,'#8ac4c1');round(a,.96,1,.49,'#ffba51');round(a,0,2.895,1.05,'#090f18')});k.rotation.z=-Math.PI/2
 tag(g,cx,cy-8,h+6,r.id,'#153449',7.5,4)
 }}
function part(g,r){
 let [[x,y],[a,b]]=r.xyz,cx=(x+a)/2,cy=(y+b)/2,under=bench()?-2:-2.8
 if(r.id==='LED'){
  for(let [i,j] of r.xyz)tube(g,[[i,j,under],[i,j,3.8]],.23,silver)
  box(g,cx,cy,5.7,3.1,3.1,4.18,'#11b764',1.48);return
 }
 let cap=r.co==='C',z=cap?3.9:1.64;
 for(let [i,j] of r.xyz){tube(g,[[i,j,under],[i,j,z-.49],[i+(cx-i)*.21,j+(cy-j)*.21,z],[cx,cy,z]],.235,silver,true)}
 if(cap)box(g,cx,cy,z,4,2.6,4.2,'#d87422',.77)
 else{
 let h=new T.Group;h.position.set(cx,-cy,z);if(y===b)h.rotation.z=Math.PI/2;g.add(h)
 function shaft(y,len,rad,color){mesh(h,new T.CylinderGeometry(rad,rad,len,20),color,0,y,0)}
 shaft(0,6,1.13,'#e0bc8a')
 let bands=r.co==='RE'?['#67341d','#17161a','#ee691a']:r.id==='Rtest'?['#098460','#1851b6','#79401f']:['#eb6c17','#eb6c17','#af182c']
 ;[...bands,gold].forEach((c,i)=>shaft([-1.96,-1.03,-.1,1.87][i],.48,1.15,c))
 }}
function path(g,r){
 let [[x,y],pt]=r.xyz,col=C[r.co],k=r.kind;
 if(k==='Tail'){
 let dx=(x<34?-1:1)*2.5,dy=(y<43?-1:1)*4;
 tube(g,[[x,y,-2.3],[x,y,.9]],.28,silver);
 tube(g,[[x,y,.68],[x,y,5.2],[x+dx*.45,y+dy*.25,8],[x+dx,y+dy,9.1]],.67,col,true)
 return}
 let [a,b]=pt;
 if(k==='Strap'){
 tube(g,[[x,y,-2],[a,b,-2]],.31,'#e4ac61')
 for(let [i,j] of r.xyz)mesh(g,new T.SphereGeometry(.71,10,7),silver,i,j,-1.98)
 return}
 let z=k==='Back'?-1:1,base=z<0?-2:.41,dist=Math.hypot(a-x,b-y),h=z<0?-3.3:(dist<9?3.2:Math.min(16,5+dist*.2)),dx=(a-x)*.19,dy=(b-y)*.19
 for(let [i,j]of r.xyz)tube(g,[[i,j,-2.38],[i,j,base]],.24,silver)
 tube(g,[[x,y,base],[x,y,base+z*1.3],[x+dx,y+dy,h],[a-dx,b-dy,h],[a,b,base+z*1.3],[a,b,base]],z<0?.47:.53,col,true)
}
function build(){
 if(graph){scene.remove(graph);graph.traverse(m=>{if(m.geometry&&!m.isSprite)m.geometry.dispose();if(m.material?.map){m.material.map.dispose();m.material.dispose()}})}
 graph=new T.Group;base=new T.Group;graph.add(base);objects=[];guide=[];scene.add(graph);board()
 for(let r of set()){
 let g=new T.Group;g.userData.r=r;graph.add(g);objects.push(g)
 if(['Chip','Socket'].includes(r.kind))ic(g,r);else if(r.kind==='Part')part(g,r);else path(g,r)
 let lift={Chip:bench()?27:41,Socket:14,Part:20,Tail:9,Back:-18,Plug:7,Top:6,Strap:-8}[r.kind];g.userData.lift=lift
 }
}
function resize(){
 if(!renderer)return;
 let w=stage.clientWidth,h=stage.clientHeight,ar=w/h,l=Math.max(bench()?66:71,(bench()?65:79)/ar)
 cam.left=-ar*l;cam.right=ar*l;cam.top=l;cam.bottom=-l;cam.updateProjectionMatrix()
 renderer.setSize(w,h,false);render()
}
function render(){if(renderer)renderer.render(scene,cam)}
function angle(type='exp'){
 if(!renderer)return
 let c=V(bench()?37:35,bench()?-47:-45,view==='exp'?spread*(bench()?11:13):0);
 orbit.target.copy(c);cam.up.set(0,1,0);
 cam.position.copy(c).add(type==='rear'?V(0,0,-220):type==='face'?V(0,0,220):V(-136,-97,164));cam.zoom=1;cam.updateProjectionMatrix();orbit.update();resize()
}
function display(){
 let z=spread;
 for(let g of objects){let r=g.userData.r;
 g.visible=focus?r.id===focus:(section>=0?r.g===section:(!bench()||r.g<7)&&!['Tail'].includes(r.kind))
 if(mode===2)g.visible=r.id===cavity||r.kind==='Chip'||r.kind==='Socket'
 g.position.z=z*g.userData.lift}
 for(let a of guide)a.visible=labels
 render()
}
function init(){
 try{
 renderer=new T.WebGLRenderer({antialias:true,alpha:true,preserveDrawingBuffer:true});renderer.setPixelRatio(Math.min(devicePixelRatio,2))
 stage.prepend(renderer.domElement);orbit=new OrbitControls(cam,renderer.domElement);orbit.minZoom=.6;orbit.maxZoom=6;orbit.addEventListener('change',render)
 let start;renderer.domElement.onpointerdown=e=>start=[e.clientX,e.clientY]
 renderer.domElement.onpointerup=e=>{if(!start||mode===2||Math.hypot(e.clientX-start[0],e.clientY-start[1])>4)return
 let a=renderer.domElement.getBoundingClientRect(),ray=new T.Raycaster
 ray.setFromCamera(new T.Vector2(2*(e.clientX-a.x)/a.width-1,1-2*(e.clientY-a.y)/a.height),cam)
 let m=ray.intersectObjects([base,...objects.filter(g=>g.visible)],true)[0]?.object
 while(m&&!m.userData.r)m=m.parent
 if(m)choose(m.userData.r.id)}
 new ResizeObserver(resize).observe(stage)
 }catch(e){$('error').textContent='3D unavailable. Use the pad maps.';renderer=null}
}

