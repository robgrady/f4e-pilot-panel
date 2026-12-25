import * as T from 'three'
import {OrbitControls} from 'three/examples/jsm/controls/OrbitControls.js'
import {STLLoader} from 'three/examples/jsm/loaders/STLLoader.js'
import {unzipSync,zipSync,strToU8,strFromU8} from 'three/examples/jsm/libs/fflate.module.js'
const $=id=>document.getElementById(id), txt=(id,t)=>$(id).textContent=t
const d=JSON.parse($('d').textContent)
const bundle=$('bin'), offline=!bundle.dataset.url
let files={}
async function loadFiles(){
 if(offline)return unzipSync(Uint8Array.from(atob(bundle.textContent),x=>x.charCodeAt(0)))
 const response=await fetch(bundle.dataset.url)
 if(!response.ok)throw Error('Asset download failed ('+response.status+')')
 return unzipSync(new Uint8Array(await response.arrayBuffer()))
}
const usd=n=>'$'+(n/100).toFixed(2), number=x=>Math.max(0,Number(x)||0), cents=n=>Math.round(100*n+.0000001)
const split=()=>$('printer').value==='U1', exclude=()=>split()?'H2C':'U1',filtered=a=>a.filter(r=>r[0]!==exclude())
const items=d.rows.map((r,i)=>({...r,i,unitPrice:r.price,owned:0}))
let view='Front',tab='Parts',lit=true,show=()=>{},render=()=>{},budget
function count(r){
 const need=split()?r.u1:r.qty, buy=Math.max(0,need-r.owned)
 return {need,buy,cost:cents(r.unitPrice*buy)}
}
function update(){
 let materials=0,tools=0
 for(const r of items){
  const {buy,cost}=count(r)
  if(r.group==='Tool')tools+=cost
  else materials+=cost
  if($('line'+r.i)){txt('line'+r.i,usd(cost));txt('buy'+r.i,buy)}
 }
 const fees=cents(number($('extras').value)),t=$('tools').checked?tools:0,total=materials+t+fees
 budget={materials,tools:t,fees,total}
 txt('cost',usd(materials));txt('total',usd(total))
 txt('saving',total>20000?usd(total-20000)+' over the $200 budget':usd(20000-total)+' left in the $200 budget')
 $('saving').className=total>20000?'warn':'ok'
 const p=filtered(d.parts)
 txt('detail',p.reduce((n,r)=>n+(+r[2]),0)+' printed pieces · '+(p.reduce((n,r)=>n+r[9],0)/1000).toFixed(2)+' kg estimated PETG · '+usd(tools)+' tools '+(t?'included':'optional'))
 txt('choice',(split()?'Use 09 + 10 with four splice links and eight M4 sets.':$('printer').value==='Both'?'Print 08 on the H2C. Use either printer for the rest.':'Use one carrier on 08. Skip 09 and 10.')+' Check your '+($('rail').selectedIndex?'vertical':'horizontal')+' slots with gauge 00c on plate 11.')
}
function save(data,name,type='application/octet-stream'){
 const a=document.createElement('a')
 a.href=URL.createObjectURL(new Blob([data],{type}));a.download=name;document.body.append(a);a.click();a.remove()
 setTimeout(()=>URL.revokeObjectURL(a.href),30000)
}
function one(file){
 if(files[file])return save(files[file],file.split('/').pop())
 const a=document.createElement('a')
 a.href='P05/'+file;a.download=file.split('/').pop();a.click()
}
if(offline)$('starter').onclick=e=>{
 e.preventDefault()
 const pack=Object.fromEntries(Object.entries(files).filter(([k])=>/^(First build\/|Plates\/Trial\/|Electrical\/|Artwork\/|Build guide.pdf|P05 BOM.csv|P05 No-solder BOM.xlsx)/.test(k)))
 save(zipSync(pack,{level:3}),'F-4E P05 Trial.zip','application/zip')
}
function order(){
 const rows=[['P05', $('printer').selectedOptions[0].text, $('rail').value],['Group','Purchase unit','Unit','Need','Have','Buy','USD per unit','USD to order','Source','Basis','URL','Note']]
 for(const r of items)if(r.group!=='Tool'||$('tools').checked){
  const {need,buy,cost}=count(r)
  rows.push([r.group,r.part,r.unit,need,r.owned,buy,r.unitPrice,(cost/100).toFixed(2),r.source,r.basis,r.url,r.note])
 }
 for(const [k,n] of Object.entries(budget))rows.push([k==='fees'?'Tax + shipping':k,'','','','','','',(n/100).toFixed(2)])
 return '\ufeff'+rows.map(r=>r.map(x=>'"'+String(x).replaceAll('"','""')+'"').join(',')).join('\r\n')+'\r\n'
}
$('csv').onclick=()=>save(order(),'P05 '+$('printer').value+' order.csv','text/csv')
if(offline)$('pdf').onclick=e=>{e.preventDefault();one('Build guide.pdf')}
if(offline)$('xls').onclick=e=>{e.preventDefault();one('P05 No-solder BOM.xlsx')}
$('kit').onclick=async()=>{
 $('kit').disabled=true;txt('kit','Packing files…')
 await new Promise(r=>setTimeout(r,30))
 try {
 const pack={'My order.csv':strToU8(order()),'Selected setup.txt':strToU8('P05  /  '+$('printer').selectedOptions[0].text+'\nMONSTERTECH  /  '+$('rail').value+'\n'+$('choice').textContent+'\nSee My order.csv for the selected prices. The workbook has editable defaults.\n')}
 for(const [k,v] of Object.entries(files)){
  if(k.startsWith('_ink/')||k.includes('/'+exclude()+'/'))continue
  if(/^(Print|Plates)\/.*\.csv$/.test(k))pack[k]=strToU8(strFromU8(v).split('\n').filter(s=>!s.startsWith(exclude()+',')).join('\n'))
  else pack[k]=v
 }
 save(zipSync(pack,{level:3}),'F-4E P05 '+$('printer').value+($('rail').selectedIndex?' vertical':' horizontal')+'.zip','application/zip')
 }finally{$('kit').disabled=false;txt('kit','Download selected build')}
}
function element(parent,tag,t,cls){
 const e=document.createElement(tag);if(cls)e.className=cls;if(t!==undefined)e.textContent=t;parent.appendChild(e);return e
}
function highlight(id,val){for(const b of $(id).children)b.setAttribute('aria-pressed',b.textContent===val)}
function table(){
 const tbody=$('rows'),q=$('find').value.trim().toLowerCase()
 const plate=tab==='Plates'
 const [headers,desc,list]=({
 Parts:[['Part / pack','Need','Owned','Buy','USD each','Line','Source','Fit and selection'],'Purchase quantities include spares. Enable tools above to add them. Prices are estimates, subject to availability.',items.filter(r=>r.group!=='Tool'||$('tools').checked)],
 Plates:[['Print group','Pieces','Size in mm','Contents','File'],'Complete grouped sets for your carrier. Each plate runs once. Import as geometry and use the settings in the guide.',filtered(d.plates)],
 STLs:[['Individual part','Copies','Process','Material','Size in mm','Total g','Files'],'Individual parts are alternatives to grouped plates. A matching inlay file replaces its plain STL for two-color printing.',filtered(d.parts)],
 Wiring:[['ID','Use','Bus or signal','From','To','Cut mm'],'125 point-to-point cuts. Confirm lengths in the open case before cutting. See the board and socket diagrams in the kit.',d.wires],
 Lamps:[['Row','Resistor','Leg 1','Leg 2','Resistance','Long lead','Lamp','Short lead'],'E and F are the two resistor ends. J connects to the long LED lead. The short lead runs to the digital pin. Each LED has its own series resistor.',d.led]
 })[tab]
 txt('intro',desc);highlight('tabs',tab);tbody.replaceChildren();$('thead').replaceChildren()
 const hr=element($('thead'),'tr')
 headers.forEach(h=>element(hr,'th',h))
 tbody.parentElement.className=['Lamps','Wiring'].includes(tab)?'wire':''
 for(const r of list){
  if(q&&!Object.values(r).join(' ').toLowerCase().includes(q))continue
  const tr=element(tbody,'tr'),cell=(v,cls)=>element(tr,'td',v,cls)
  if(tab==='Parts'){
   const {need,buy,cost}=count(r),c=cell()
   element(c,'strong',r.part);element(c,'small',r.group+' · '+r.unit)
   cell(need,'num')
   for(const field of ['owned','unitPrice']){
    if(field==='unitPrice')cell(buy,'num').id='buy'+r.i
    const e=element(cell(),'input')
    e.type='number';e.min=0;e.step=field==='owned'?1:0.001;e.value=r[field];e.setAttribute('aria-label',r.part+(field==='owned'?' on hand':' price'))
    e.oninput=()=>{r[field]=field==='owned'?Math.floor(number(e.value)):number(e.value);update()}
    e.onchange=()=>e.value=r[field]
   }
   cell(usd(cost),'num').id='line'+r.i
   const v=cell()
   if(r.url){const a=element(v,'a',r.source+' ↗');a.href=r.url;a.target='_blank';a.rel='noopener'}
   else element(v,'span',r.source)
   element(v,'small',r.basis);cell(r.note,'line')
  }else if(plate||tab==='STLs'){
   const c=cell();element(c,'strong',r[1].slice(0,-4));element(c,'small',r[0])
   cell(r[2],'num')
   if(!plate){cell(r[3]);cell(r[4])}
   cell((plate?r.slice(3,6):r.slice(5,8)).join(' × '))
   if(plate)cell(r[6],'line');else cell(r[9].toFixed(1),'num')
   const target=cell(),button=(s,f)=>{element(target,'button',s,'download').onclick=()=>one(f)}
   button(plate?'3MF':'STL',(plate?'Plates/':'Print/')+r[0]+'/'+r[1])
   const ink='Optional inlays/'+r[1].slice(0,-4)+'.3mf'
   if(!plate&&d.inlays.includes(ink))button('Inlay',ink)
  }else r.forEach(x=>cell(x))
 }
 if(!tbody.children.length)element(element(tbody,'tr'),'td','No matches. Clear the filter to see all rows.').colSpan=headers.length
 tbody.parentElement.parentElement.scrollTop=0
}
$('clear').onclick=()=>{items.forEach(r=>{r.owned=0;r.unitPrice=r.price});$('extras').value=0;$('tools').checked=false;update();table()}
for(const id of ['printer','rail','tools'])$(id).onchange=()=>{update();table();show(false)}
$('extras').oninput=update;$('extras').onchange=()=>$('extras').value=number($('extras').value)
$('find').oninput=table
for(const b of $('tabs').children)b.onclick=()=>{tab=b.textContent;$('find').value='';table()}
$('old').onchange=()=>{const val=$('old').value;if($('old').selectedIndex){$('old').selectedIndex=0;location.href='Previous builds.html#'+encodeURIComponent(val)}}
function viewLink(){
 const setup=new URLSearchParams({p05:'1',printer:$('printer').value,rail:$('rail').selectedIndex,view,tab,separation:$('explode').value,lamps:+lit})
 return 'https://robgrady.github.io/f4e-pilot-panel/#'+setup.toString()
}
function restore(){
 const state=new URLSearchParams(location.hash.slice(1))
 if(state.get('p05')!=='1')return
 if(['U1','H2C','Both'].includes(state.get('printer')))$('printer').value=state.get('printer')
 $('rail').selectedIndex=state.get('rail')==='1'?1:0
 for(const b of $('tabs').children)if(b.textContent===state.get('tab'))tab=b.textContent
 for(const b of $('views').children)if(b.textContent===state.get('view'))view=b.textContent
 $('explode').value=Math.min(100,number(state.get('separation')))
 lit=state.get('lamps')!=='0'
 update();table();show()
}
$('copyView').onclick=async()=>{
 try{await navigator.clipboard.writeText(viewLink());txt('copyView','Link copied')}
 catch{window.prompt('Copy this public setup link',viewLink())}
}
function feedback(){
 const s=$('msg').value+'\n\nP05 / '+$('printer').value+' / '+$('rail').value+' / '+view+' / '+tab+'\n'+viewLink()
 const query=encodeURIComponent(s),subject=encodeURIComponent('F-4E P05 panel feedback')
 $('email').href='mailto:rob@robgrady.com?subject='+subject+'&body='+query
 $('issue').href='https://github.com/robgrady/f4e-pilot-panel/issues/new?title='+subject+'&body='+query
 return s
}
$('msg').oninput=feedback;$('feedback').onclick=()=>{feedback();txt('copy','Copy feedback');txt('copyView','Copy view link');$('fb').showModal()}
$('close').onclick=()=>$('fb').close()
$('copy').onclick=async()=>{try{await navigator.clipboard.writeText(feedback());txt('copy','Copied')}catch{$('msg').select();txt('copy','Select and copy text')}}
update();table();restore()
window.addEventListener('hashchange',restore)

function viewer(){
 const stage=$('stage'),renderer=new T.WebGLRenderer({alpha:true,antialias:true,preserveDrawingBuffer:true})
 renderer.setPixelRatio(Math.min(2,devicePixelRatio));stage.appendChild(renderer.domElement)
 const cam=new T.OrthographicCamera(-150,150,150,-150,.1,4000)
 const orbit=new OrbitControls(cam,renderer.domElement),scene=new T.Scene(),loader=new STLLoader(),geos={},objects=[],lamps=[]
 const rad=Math.PI/180
 function mesh(file,color,light=false){
  const g=geos[file]||(geos[file]=loader.parse(files[file].slice().buffer))
  const m=new T.MeshStandardMaterial({color,roughness:.62,metalness:.05})
  if(light)lamps.push([m,color])
  return new T.Mesh(g,m)
 }
 function add(group,cat,mult,dir=0){
  scene.add(group);objects.push({group,cat,mult,dir,origin:group.position.clone()})
 }
 const depth={Control:85,Front:25,Moving:57,Wire:-4,H2C:-31,U1:-31,Shell:-51,Tray:-108,Rail:-145,Clicks:47}
 const palette={Front:0x202329,Control:0x30353a,Wire:0x216c69,Moving:0xd4c8b1,H2C:0x52646b,U1:0x52646b,Shell:0x37474b,Tray:0x517d78,Rail:0x59656e}
 for(const [name,pos,rot,cat,hue] of d.scene){
  const file=d.parts.find(([s,f])=>f===name+'.stl')
  const g=new T.Group()
  const glow=hue==='green'?0x60e1a2:hue==='amber'?0xffae42:name.includes('diffuser')?0x57b6fa:0
  const color=glow||((cat==='Clicks')?(name.endsWith('Rotor')?0x1b9fb3:0xf8933a):name==='M - Jett button'?0xd13f26:palette[cat])
  const obj=mesh('Print/'+file[0]+'/'+file[1],color,!!glow)
  g.add(obj)
  g.rotation.set(...rot.map(x=>x*rad),'ZYX')
  const min=new T.Box3().setFromObject(g,true).min
  g.position.set(...pos).sub(min)
  if(files['_ink/'+name+'.stl']){
   const ink=mesh('_ink/'+name+'.stl',0xfef8e6)
   ink.position.z=.025;g.add(ink)
  }
  add(g,cat,depth[cat]+(name.endsWith('button')?38:0)+(glow?12:0))
 }
 function block(g,x,y,z,w,h,l,color){
  const m=new T.Mesh(new T.BoxGeometry(w,h,l),new T.MeshStandardMaterial({color}))
  m.position.set(x,y,z);g.add(m);return m
 }
 function shaft(g,x,y,z,r,h,n,col){
  const s=new T.Mesh(new T.CylinderGeometry(r,r,h,n),new T.MeshStandardMaterial({color:col,metalness:.22}))
  s.rotation.x=Math.PI/2;s.position.set(x,y,z);g.add(s);return s
 }
 for(const [x,y] of [[144,89],[158,182.5],[202,182.5],[81,229]]){
  const g=new T.Group()
  shaft(g,x,-y,1.2,4.8,2.4,6,0xc3c5bc)
  shaft(g,x,-y,4,3,4,24,0x777d80)
  shaft(g,x,-y+2,10,1.7,11,18,0xc9cfd4).rotation.x-=.45
  add(g,'Control',85)
 }
 function label(g,x,y,z,w,h,str,col='#142c3c'){
  const c=document.createElement('canvas');c.width=512;c.height=160
  const ct=c.getContext('2d');ct.font='bold 124px sans-serif';ct.textAlign='center';ct.textBaseline='middle';ct.fillStyle=col;ct.fillText(str,256,80,488)
  const map=new T.CanvasTexture(c);map.colorSpace=T.SRGBColorSpace
  const l=new T.Mesh(new T.PlaneGeometry(w,h),new T.MeshBasicMaterial({map,transparent:true,depthWrite:false}))
  l.position.set(x,y,z);g.add(l)
 }
 const rods=new T.Group()
 for(const [x,y] of [[42.5,-164],[193,-231.5]])for(const deg of [60,180,300])
  shaft(rods,x+9.35*Math.cos(deg*rad),y+9.35*Math.sin(deg*rad),14.3,1.5,18,16,0xbfcbc7)
 add(rods,'Control',113)
 const films=new T.Group()
 for(const [x,t] of [[156.5,'HEAT'],[176.5,'RDR'],[196.5,'RDR'],[216.5,'HEAT']]){
  label(films,x,-142.5,2.87,13,4.8,t)
 }
 label(films,182,-180.5,2.87,13,4.8,'CL TK')
 add(films,'Control',97)
 const pcb=new T.Group()
 block(pcb,95,-152,-59.1,102,54,1.8,0x007273)
 block(pcb,48,-140,-52,14,11,12,0xb3bdc0);block(pcb,48,-172,-52,13,9,12,0x242930)
 block(pcb,93,-152,-57,16,16,2,0x121e25).rotation.z=.785
 for(const y of [-128,-176])for(let i=0;i<4;i++)block(pcb,66+i*20.8,y,-54,19.8,2.6,9,0x16242d)
 for(const x of [140,143])block(pcb,x,-152,-54,2.55,45,9,0x16242d)
 label(pcb,119,-152,-57,23,7,'MEGA','#fff')
 const board=new T.Group()
 block(board,116.5,-212.5,-57.75,165,55,8.5,0xf0efda)
 block(board,116.5,-212.5,-53.48,161,3.6,.1,0xbec8c7)
 for(const y of [-236,-189])block(board,116.5,y,-53.47,158,.55,.1,0xa74038)
 const holes=new T.InstancedMesh(new T.BoxGeometry(.94,.94,.14),new T.MeshBasicMaterial({color:0x64665f}),630)
 for(let i=0;i<63;i++)for(let j=0;j<10;j++)holes.setMatrixAt(i*10+j,new T.Matrix4().makeTranslation(116.5+2.54*(i-31),-212.5+2.54*(j-4.5+(j>=5?1:-1)),-53.48))
 board.add(holes)
 add(pcb,'Boards',-93);add(board,'Boards',-93)
 for(const dir of [1,2]){
  const g=new T.Group()
  for(const center of [-20,20]){
   block(g,0,center,-109,330,39.6,40,0x6b797e)
   block(g,0,center,-129,330,8,.8,0x263c47)
   for(const dy of [-17,17])block(g,0,center+dy,-129,330,.75,.8,0xa8b1ae)
  }
  g.rotation.z=dir===1?0:Math.PI/2;g.position.set(117,-185,0)
  add(g,'Profile',-205,dir)
 }
 const sky=new T.HemisphereLight(0xffffff,0xd9e2eb,1.64);scene.add(sky)
 for(const [x,y,z,i] of [[-200,360,220,2.1],[290,-140,-270,1.43],[70,-90,300,.61]]){
  const lamp=new T.DirectionalLight(0xfffbf3,i);lamp.position.set(x,y,z);scene.add(lamp)
 }
 let raf=0
 render=()=>{if(!raf)raf=requestAnimationFrame(()=>{renderer.render(scene,cam);raf=0})}
 orbit.addEventListener('change',render)
 function size(){
  const w=stage.clientWidth,h=stage.clientHeight,aspect=w/h
  let [mw,mh]=view==='Exploded'?[555,452]:view==='Tray'?[260,184]:view==='Rear'?[380,405]:view==='Detents'?[269,290]:[292,309]
  const y=Math.max(mh,mw/aspect)/2,x=y*aspect
  Object.assign(cam,{left:-x,right:x,top:y,bottom:-y});cam.updateProjectionMatrix();renderer.setSize(w,h,false);render()
 }
 show=(reset=true)=>{
  highlight('views',view)
  const a=+$('explode').value/100
  for(const {group,cat,mult,dir,origin} of objects){
   group.visible=cat!==exclude()&&(view!=='Detents'||['Front','Clicks'].includes(cat))&&(view!=='Tray'||['Tray','Boards'].includes(cat))&&(!dir||((view==='Rear'||view==='Exploded')&&dir===$('rail').selectedIndex+1))
   group.position.copy(origin);group.position.z+=a*mult
  }
  for(const [m,c] of lamps){m.color.set(lit?c:0x879399);m.emissive.set(lit?c:0);m.emissiveIntensity=.21}
  if(reset){
   const [target,dir]=({Front:[[117,-132,-21],[.14,.085,1]],Exploded:[[117,-150,-74],[1.48,.42,1]],Detents:[[117,-132,0],[0,0,1]],Tray:[[117,-185,-51],[.08,-.13,1]],Rear:[[117,-173,-65],[.18,.12,-1]]})[view]
   cam.zoom=1;orbit.target.set(...target);cam.position.copy(orbit.target).add(new T.Vector3(...dir).normalize().multiplyScalar(750));orbit.update();size()
  }
  txt('status',({Front:'Drag to orbit · Scroll to zoom · Hardware is schematic',Exploded:'Drag to orbit · Wiring and fasteners omitted',Detents:'Blue rotors and orange springs · Colors for identification',Tray:'USB to the left · Board outlines are approximate · See wiring below',Rear:'Rail illustration · Verify 40 mm centers on your rig'})[view])
  txt('lamps',lit?'Lights off':'Lights on');render()
 }
 for(const b of $('views').children)b.onclick=()=>{view=b.textContent;$('explode').value=view==='Exploded'?88:0;show()}
 $('explode').oninput=()=>{
  if(view!=='Exploded'&&view!=='Tray'&&view!=='Rear'&&view!=='Detents'){view='Exploded';show()}else show(false)
 }
 $('lamps').onclick=()=>{lit=!lit;show(false)}
 $('resetview').onclick=()=>{view='Front';$('explode').value=0;show()}
 new ResizeObserver(size).observe(stage);show()
}
async function start(){
 try{
  files=await loadFiles()
 }catch(err){
  console.error(err)
  txt('loading','Could not load the model. Reload to retry, or use the direct downloads below.')
  txt('status','The BOM, trial kit and individual print files remain available.')
  txt('kit','Selected build unavailable')
  return
 }
 bundle.remove();$('loading').remove()
 $('kit').disabled=false
 try{viewer()}catch(err){
 console.warn('3D unavailable',err)
 const img=new Image();img.alt='P05 front proof';img.src=URL.createObjectURL(new Blob([files['Artwork/Front proof.svg']],{type:'image/svg+xml'}))
 $('stage').replaceChildren(img);$('views').style.display='none';$('explode').parentElement.parentElement.style.display='none'
 txt('status','Static proof · Enable WebGL 2 for interactive views. All downloads remain available.')
}
}
start()
