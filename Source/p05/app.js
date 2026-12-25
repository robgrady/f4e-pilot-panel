import {steps,groups} from './guide.js'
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
let trialOnly=false
const items=d.rows.map((r,i)=>({...r,i,unitPrice:r.price,owned:0}))
let view=matchMedia('(max-width:575px)').matches?'Front':'Exploded',tab='Parts',lit=true,show=()=>{},render=()=>{},budget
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
let pendingTrial=false
const customTrial=()=>$('tactile').value==='gold'||$('toggles').value==='gold'
$('starter').onclick=e=>{
 if(!offline&&!customTrial())return
 e.preventDefault()
 if(!files['First build/Trial parts.csv']){
  // Keep the selected list with the matching plates even if the user clicks during initial loading.
  if(!offline){pendingTrial=true;txt('starter','Preparing trial…')}
  return
 }
 const pack=Object.fromEntries(Object.entries(files).filter(([k])=>/^(First build\/|Plates\/Trial\/|Electrical\/|Artwork\/|Build guide.pdf|P05 BOM.csv|P05 No-solder BOM.xlsx)/.test(k)))
 pack['START HERE.txt']=pack['First build/Print sequence.txt']
 if(customTrial())pack['First build/Trial parts.csv']=strToU8(trialCSV(false))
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
 const pack={'Selected hardware.txt':strToU8(hardwareNotes()),'My order.csv':strToU8(order()),'Selected setup.txt':strToU8('P05  /  '+$('printer').selectedOptions[0].text+'\nMONSTERTECH  /  '+$('rail').value+'\n'+$('choice').textContent+'\nSee My order.csv for the selected prices. The workbook has editable defaults.\n')}
 for(const [k,v] of Object.entries(files)){
  if(k.startsWith('_ink/')||k.includes('/'+exclude()+'/'))continue
  if(/^(Print|Plates)\/.*\.csv$/.test(k))pack[k]=strToU8(strFromU8(v).split('\n').filter(s=>!s.startsWith(exclude()+',')).join('\n'))
  else pack[k]=v
 }
 if(customTrial())pack['First build/Trial parts.csv']=strToU8(trialCSV(false))
 save(zipSync(pack,{level:3}),'F-4E P05 '+$('printer').value+($('rail').selectedIndex?' vertical':' horizontal')+'.zip','application/zip')
 }finally{$('kit').disabled=false;txt('kit','Download selected build')}
}
function element(parent,tag,t,cls){
 const e=document.createElement(tag);if(cls)e.className=cls;if(t!==undefined)e.textContent=t;parent.appendChild(e);return e
}
function highlight(id,val){for(const b of $(id).children)b.setAttribute('aria-pressed',(b.dataset.tab||b.textContent)===val)}
// Keep the two supply leads last. The trial adds DELIVERY after the first lamp test.
function orderedWires(which){
 const filters=[r=>d.trial.includes(r[0]),()=>true,r=>/^LED sink$|^Limited \+$/.test(r[2])]
 const phase=([id])=>['W001','W002'].includes(id)?1:which===0&&/^W(08[4-6]|10[89]|11[01])$/.test(id)?2:0
 return d.wires.filter(filters[which]).sort((a,b)=>phase(a)-phase(b))
}
function table(){
 const tbody=$('rows'),q=$('find').value.trim().toLowerCase()
 const plate=tab==='Plates'
 const trialView=trialOnly&&(plate||tab==='Parts')
 $('regular').hidden=trialView
 $('firstList').hidden=!trialView
 $('gathered').hidden=!trialView||plate
 if(trialView){
  highlight('tabs',tab)
  tbody.replaceChildren()
  return firstBuild(q)
 }
 const [headers,desc,list]=({
 Parts:[['Component','Total qty','On hand','To buy','USD each','Estimate','Source','Fit and selection'],'Quantities include spares. Check stock and pack sizes. Verify the trial before buying multiples.',items.filter(r=>r.group!=='Tool'||$('tools').checked)],
 Plates:[['Plate','Pieces','Size in mm','Slicer settings','Contents','File'],'Print each selected plate once. Skip 01 after a completed trial. Keep spare copies or omit parts you can reuse. Individual STLs are alternatives.',filtered(d.plates)],
 STLs:[['Individual part','Copies','Process','Material','Size in mm','Total g','Files'],'Individual parts are alternatives to grouped plates. A matching inlay file replaces its plain STL for two-color printing.',filtered(d.parts)],
 Wiring:[['ID','Use','Bus or signal','From','To','Cut mm'],trialOnly?'43 trial connections. With USB unplugged, check isolation before W001 and W002. Test GUN, then unplug USB again for W084–086 and W108–111.':'125 connections. Confirm lengths in the open case. Check isolation before connecting W001 and W002.',orderedWires(trialOnly?0:1)],
 Lamps:[['Row','Resistor','Leg 1','Leg 2','Resistance','Long lead','Lamp','Short lead'],'E and F are the two resistor ends. J connects to the long LED lead. The short lead runs to the digital pin. Each LED has its own series resistor.',trialOnly?d.led.filter(r=>['1','7'].includes(r[0])):d.led]
 })[tab]
 txt('intro',desc);highlight('tabs',tab);tbody.replaceChildren();$('thead').replaceChildren()
 const hr=element($('thead'),'tr')
 headers.forEach(h=>element(hr,'th',h))
 tbody.parentElement.className=['Lamps','Wiring'].includes(tab)?'wire':''
 for(const r of list){
  if(q&&!Object.values(r).join(' ').toLowerCase().includes(q))continue
  const tr=element(tbody,'tr'),cell=(v,cls)=>{
   const t=element(tr,'td',v,cls)
   t.dataset.heading=headers[t.cellIndex]
   return t
  }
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
   if(plate){
    const process=cell(undefined,'process')
    element(process,'strong',material(r[1]))
    element(process,'span',settings(r[1]))
    cell(r[6],'line')
   }else cell(r[9].toFixed(1),'num')
   const target=cell(),button=(s,f)=>{element(target,'button',s,'download').onclick=()=>one(f)}
   button(plate?'3MF':'STL',(plate?'Plates/':'Print/')+r[0]+'/'+r[1])
   const ink='Optional inlays/'+r[1].slice(0,-4)+'.3mf'
   if(!plate&&d.inlays.includes(ink))button('Inlay',ink)
  }else r.forEach(x=>cell(x))
 }
 if(!tbody.children.length)element(element(tbody,'tr'),'td','No matches. Clear the filter to see all rows.').colSpan=headers.length
 tbody.parentElement.parentElement.scrollTop=0
}

const setupKey='f4e-p05-workshop-v1'
const progress={steps:[],wires:[],gathered:[],last:-1}
let local=true,step=-1,area='build',original=null,cameraState=()=>null,applyCamera=()=>{}
try{
 const data=JSON.parse(localStorage.getItem(setupKey)||'{}')
 if(Array.isArray(data.gathered))progress.gathered=data.gathered.filter(x=>typeof x==='string')
 if(Array.isArray(data.steps))progress.steps=steps.map((_,i)=>data.steps[i]===true)
 if(Array.isArray(data.wires))progress.wires=data.wires.filter(w=>d.wires.some(r=>r[0]===w))
 if(steps[data.last])progress.last=data.last
 for(const id of ['printer','rail','toggles','tactile'])if([...$(id).options].some(o=>o.value===data[id]))$(id).value=data[id]
}catch{local=false}
function storeProgress(){
 try{
  for(const id of ['printer','rail','toggles','tactile'])progress[id]=$(id).value
  localStorage.setItem(setupKey,JSON.stringify(progress))
 }catch{local=false}
}
const replacements=[
 ['B3F-1000','B3F-1002-G','tactile',2.655,'aratas-formerly-omron-components/B3F-1002-G/664748','4.3 mm flat plunger, 1.76 N. Check K3 and T return. Two switches under each cap increase force.'],
 ['A-4567 SPDT ON-ON','C&K 7101SYZBE','toggles',12.34,'c-k/7101SYZBE/13113','SPDT ON-ON for MASTER, INTLK and multiplier. Check for a 1/4-40 nut. Trial S first.'],
 ['A-5108 SPDT ON-OFF-ON','C&K 7103SYZBE','toggles',12.28,'c-k/7103SYZBE/6802','SPDT ON-OFF-ON for radar only. Check for a 1/4-40 nut. Confirm center is open.']
].map(([base,part,field,price,link,note])=>{
 const standard=items.find(r=>r.part===base)
 const gold={...standard,part,price,unitPrice:price,note,url:'https://www.digikey.com/en/products/detail/'+link,source:'DigiKey',basis:'Estimate'}
 return {standard,gold,field}
})
const switches=()=>replacements.map(({standard})=>items[standard.i])
function trialParts(){
 return d.trialParts.map(([stage,qty,base,note])=>{
  const part=items[d.rows.findIndex(r=>r.part===base)]
  return {stage,qty,part,note:part.part===base?note:note+' '+part.note}
 })
}
function trialCSV(checks){
 const rows=[['Stage','Trial quantity','Part','Use','Supplier','URL',...(checks?['Gathered']:[])]]
 for(const {stage,qty,part:r,note} of trialParts())rows.push([stage,qty,r.part,note,r.source,r.url,
  ...(checks?[progress.gathered.includes(r.part)?'Yes':'No']:[])])
 return '\ufeff'+rows.map(r=>r.map(v=>'"'+v.replaceAll('"','""')+'"').join(',')).join('\r\n')+'\r\n'
}
$('trialCsv').onclick=()=>save(trialCSV(true),'P05 trial parts.csv','text/csv')
function refreshSamples(){
 const [a,b]=switches()
 if($('sampleChoice'))txt('sampleChoice',step===2?'Use one '+a.part+'.':step===0?'Fit sample · '+b.part+'.':'Trial parts · 3 × '+a.part+' and 1 × '+b.part+'.')
}
function platePath(code){
 const plate=d.plates.find(r=>r[1].startsWith(code+' '))
 return plate?'Plates/'+plate[0]+'/'+plate[1]:d.trialPlates.find(k=>k.startsWith('First build/'+code+' '))
}
function settings(name){
 const [,walls,top,infill]=d.settings[name]
 return walls+' walls · '+top+' top / '+top+' bottom · '+infill+(infill==='100%'?' solid':' gyroid')
}
const material=name=>/^(01D|06) /.test(name)?'Natural PETG':'Black PETG'
function firstBuild(query){
 const parent=$('firstList')
 parent.replaceChildren()
 const match=(...terms)=>terms.join(' ').toLowerCase().includes(query)
 if(tab==='Parts'){
  const parts=trialParts()
  const tally=()=>txt('gathered',parts.filter(({part})=>progress.gathered.includes(part.part)).length+' / '+parts.length+' gathered')
  tally()
  txt('intro',local?'Checks stay in this browser.':'Save the CSV to keep your checks.')
  let last
  for(const {stage,qty,part:r,note} of parts){
   if(!match(stage,qty,r.part,note,r.source))continue
   if(last!==stage)element(parent,'h3',stage)
   last=stage
   const row=element(parent,'div',undefined,'supply')
   const label=element(row,'label'),check=element(label,'input')
   check.type='checkbox';check.checked=progress.gathered.includes(r.part)
   check.onchange=()=>{
    progress.gathered=progress.gathered.filter(x=>x!==r.part)
    if(check.checked)progress.gathered.push(r.part)
    storeProgress();tally()
   }
   const desc=element(label,'span')
   element(desc,'strong',r.part);element(desc,'span',note)
   element(row,'b',qty)
   if(r.url){
    const a=element(row,'a',r.source+' ↗')
    a.href=r.url;a.target='_blank';a.rel='noopener'
    a.setAttribute('aria-label',r.part+' at '+r.source)
   }else element(row,'span','Local')
  }
 }else{
  txt('intro','Both printers use these files. Print 01D before 01C so you can finish the key first.')
  for(const [i,s] of steps.entries())for(const code of s.files||[]){
   const path=platePath(code),file=path.split('/').pop()
   if(!match(path,s.name,material(file),settings(file)))continue
   const row=element(parent,'div',undefined,'trialPrint')
   const info=element(row,'div')
   element(info,'strong','Step '+(i+1)+' · '+s.name)
   element(info,'span',path)
   const spec=element(row,'div')
   element(spec,'strong',material(file));element(spec,'span',settings(file))
   action(row,code+' · 3MF ↓',()=>one(path))
  }
 }
 if(!parent.children.length)element(parent,'p','No matches. Clear the filter to see everything.')
}
function selectHardware(){
 for(const {standard,gold,field} of replacements)items[standard.i]=$(field).value==='gold'?gold:standard
 refreshSamples()
 const [key,sw,center]=switches()
 for(const id of ['tactile','toggles']){
  const opt=$(id).options[1]
  opt.dataset.label??=opt.text
  const extra=replacements.filter(r=>r.field===id).reduce((n,{gold,standard})=>n+cents(gold.price*gold.qty)-cents(standard.price*standard.qty),0)
  opt.text=opt.dataset.label+' · +'+usd(extra)
 }
 function partLink(r){return '<a target="_blank" rel="noopener" href="'+r.url+'">'+r.part+'</a>'}
 $('tactileInfo').innerHTML='10 × '+partLink(key)+'. '+($('tactile').value==='gold'?'1.76 N per switch instead of 0.98 N. Test key return and the added force under each two-switch cap.':'0.98 N. Six keys and four under the two push centers.')
 $('toggleInfo').innerHTML='3 × '+partLink(sw)+' and 1 × '+partLink(center)+' for radar. '+($('toggles').value==='gold'?'Check the 1/4-40 nut and 4.70 mm lug pitch. The 2.03 × 0.76 mm solder lugs use experimental spring sockets here. Test each in S without solder.':'Fit each blade in S and meter the common and throws.')
}
function hardwareNotes(){
 return ['F-4E P05 / Selected controls',...switches().map(r=>r.qty+' × '+r.part+'\n'+r.note+'\n'+r.url),
 'Use the printed K3 and T sockets for the buttons, S for the toggles. The socket dimensions are nominal. Test each switch family with power disconnected. Do not force the blades. Stop if contact resistance changes on a gentle tug, the clips spread or continuity crosses to another pole.',
 'The printed spring sockets are a prototype. Manufacturers do not specify this assembly. Gold applies to the switch contacts. It does not certify socket retention or a longer service life.',
 'The selected CSV covers the chosen contacts. The standard workbook and default BOM remain available for comparison.'].join('\n\n')
}
$('saveOptions').onclick=()=>save(hardwareNotes(),'P05 selected controls.txt','text/plain')
function showSheet(key,trial=false){
 tab=key;trialOnly=trial;$('find').value=''
 const buying=tab==='Parts',plates=tab==='Plates',printing=plates||tab==='STLs'
 const small=trial&&(buying||plates)
 $('scope').hidden=tab==='STLs'
 $('justTrial').setAttribute('aria-pressed',trial)
 $('wholeBuild').setAttribute('aria-pressed',!trial)
 $('pricing').hidden=!buying||small
 $('refUpgrades').hidden=!buying
 $('trialBuy').hidden=!buying||!small
 $('trialLinks').hidden=!plates||!small
 $('printHelp').hidden=!plates
 $('printLinks').hidden=!printing||small
 $('refDock').hidden=small||(!buying&&!printing)
 $('refDock').append($('setup'));$('refOptions').append($('options'))
 $('costLink').hidden=true
 txt('refTitle',({Parts:small?'What to buy for the trial':'Full panel parts & costs',STLs:'Individual parts',Plates:small?'Four trial prints':'Full panel prints',Wiring:trial?'Trial wiring':'Full wire schedule',Lamps:trial?'GUN lamp test':'All 21 lamps'})[tab])
 table()
 if(!$('references').open)$('references').showModal()
 $('references').scrollTop=0
}
$('justTrial').onclick=()=>showSheet(tab,true)
$('wholeBuild').onclick=()=>showSheet(tab,false)
$('gauge').onclick=()=>one('Print/Rig/00c - Slot gauge.stl')
$('goTrial').onclick=()=>{$('references').close();instruction(0)}
$('references').onclose=()=>{
 $('dock').append($('setup'));$('optionsDock').append($('options'));$('costLink').hidden=false
}
for(const b of document.querySelectorAll('[data-close]'))b.onclick=()=>b.closest('dialog').close()
for(const b of $('tabs').children)b.onclick=()=>showSheet(b.dataset.tab,trialOnly)
$('find').oninput=table
$('clear').onclick=()=>{
 for(const r of [...items,...replacements.flatMap(({standard,gold})=>[standard,gold])]){r.owned=0;r.unitPrice=r.price}
 $('extras').value=0;$('tools').checked=false;update();table()
}
for(const id of ['printer','rail','tactile','toggles','tools'])$(id).onchange=()=>{
 selectHardware();storeProgress();update();table();show(false)

}
$('extras').oninput=update;$('extras').onchange=()=>$('extras').value=number($('extras').value)
$('old').onchange=()=>{const val=$('old').value;if($('old').selectedIndex){$('old').selectedIndex=0;location.href='Previous builds.html#'+encodeURIComponent(val)}}
function chooseArea(next){
 area=next
 for(const b of $('sections').children){
  b.setAttribute('aria-pressed',b.dataset.area===area)
  $(b.dataset.area).hidden=b.dataset.area!==area
 }
 const home=area==='build'&&step===-1
 if(home)$('quickOptions').append($('upgrades'))
 else $('versions').before($('upgrades'))
 $('upgrades').open=false
 $('wireBack').hidden=area!=='wires'||step<0
 if(step>=0)txt('returnStep','← Back to step '+(step+1))
 $('drawer').scrollTop=0
}
for(const b of $('sections').children)b.onclick=()=>chooseArea(b.dataset.area)
function chooseView(next,amount,remember=true){
 if(remember&&!original&&next!==view)original={view,amount:+$('explode').value,pose:cameraState()}
 if(!remember)original=null
 view=next
 $('backView').hidden=!original
 if(original)$('shortcuts').scrollLeft=0
 $('explode').value=amount??(view==='Exploded'?100:['Key','Delivery','Jett','Mount','Shell','Carrier'].includes(view)?80:0)
 txt('percent',$('explode').value+'%')
 show()
}
$('backView').onclick=()=>{
 if(!original)return
 const {view:v,amount,pose}=original
 chooseView(v,amount,false);applyCamera(pose)
}
function toModel(){
 if(matchMedia('(max-width:920px)').matches)$('studio').scrollIntoView({block:'start'})
}
function row(parent,number,name,detail,action){
 const button=element(parent,'button',undefined,'item')
 element(button,'b',number,'stepnum')
 const desc=element(button,'div')
 element(desc,'strong',name);element(desc,'span',detail)
 button.onclick=action
 return button
}
for(const [name,code,title,detail] of groups){
 const b=row($('groups'),code,title,detail,()=>{chooseView(name);toModel()})
 b.dataset.group=name
}
function overview(){
 const done=progress.steps.filter(Boolean).length
 txt('progress',done+' / '+steps.length+' checked')
 txt('record',local?'Checks are saved in this browser. Verify fit and wiring on the bench.':'Browser storage is unavailable. Checks last until reload.')
 $('sequence').replaceChildren()
 for(const [i,s] of steps.entries()){
  const ok=progress.steps[i]
  const b=row($('sequence'),ok?'✓':String(i+1).padStart(2,'0'),s.name,s.short,()=>instruction(i))
  b.classList.toggle('done',!!ok)
  b.setAttribute('aria-label','Step '+(i+1)+' '+s.name+(ok?', checked':''))
 }
 const first=steps.findIndex((s,i)=>!progress.steps[i])
 const resume=progress.last>=0&&!progress.steps[progress.last]?progress.last:first
 txt('begin',first===-1?'Review steps':progress.last<0?'Start building →':'Resume step '+(resume+1)+' →')
 $('begin').onclick=()=>instruction(resume<0?0:resume)
}
function action(parent,label,click,css){
 const b=element(parent,'button',label,css);b.onclick=click;return b
}
function openSettings(id){
 const box=$(id)
 box.open=true
 box.scrollIntoView({block:'nearest'})
 box.querySelector('select')?.focus({preventScroll:true})
}
function trialDownload(){
 $('starter').click()
}
function downloadMonitor(){
 const entries=['read_panel.py','DCS-BIOS map.csv','Position check.csv'].map(k=>'Electrical/'+k)
 if(!entries.every(k=>files[k])){trialDownload();return}
 save(zipSync(Object.fromEntries(entries.map(k=>[k,files[k]]))),'P05 DCS monitor.zip','application/zip')
}
function downloadFirmware(){
 const pack=Object.fromEntries(Object.entries(files).filter(([k])=>k.startsWith('Electrical/F4E_P05/')))
 if(!Object.keys(pack).length){trialDownload();return}
 save(zipSync(pack),'F4E_P05.zip','application/zip')
}
const actions={
 trial:['Trial kit ↓',trialDownload],
 supplies:['What to buy',()=>showSheet('Parts',true)],
 firstPlates:['4 trial prints',()=>showSheet('Plates',true)],
 materials:['Full parts list',()=>showSheet('Parts')],
 railGauge:['00c gauge ↓',()=>one('Print/Rig/00c - Slot gauge.stl')],
 stack:['Dry fit',()=>{chooseView('Exploded');toModel()}],
 options:['Switch options',()=>openSettings('upgrades')],
 trialWires:['Trial wires',()=>openWires(0)],
 wires:['Wire checklist',()=>openWires(1)],
 firmware:['Mega sketch ↓',downloadFirmware],
 setup:['Printer & mount',()=>openSettings('settings')],
 plates:['Choose plates',()=>showSheet('Plates')],
 stls:['Print parts',()=>showSheet('STLs')],
 lamps:['Lamp table',()=>showSheet('Lamps')],
 calibration:['ADC sheet ↓',()=>one('Electrical/ADC calibration.csv')],
 positions:['Check sheet ↓',()=>one('Electrical/Position check.csv')],
 monitor:['DCS monitor ZIP ↓',downloadMonitor]
}
function instruction(i,move=true){
 const panel=$('step')
 step=i;$('start').hidden=i>=0;panel.hidden=i<0;panel.replaceChildren()
 chooseArea('build')
 if(i<0){
  overview()
  if(original)$('backView').click()
  if(move&&matchMedia('(max-width:920px)').matches)$('sections').scrollIntoView({block:'start'})
  return
 }
 const s=steps[i]
 if(move){
  progress.last=i;storeProgress()
  chooseView(s.view);toModel()
 }
 const top=element(panel,'div',undefined,'between')
 action(top,'‹ All steps',()=>instruction(-1))
 element(top,'small','Step '+(i+1)+' / '+steps.length)
 element(panel,'h2',s.name)
 if(i===0)element(panel,'p','Steps 1–5 use only the trial kit. Wait to buy the remaining parts until both controls pass.','hint')
 element(panel,'p',s.need)
 if(i<3)element(panel,'p').id='sampleChoice'
 refreshSamples()
 const tools=element(panel,'div',undefined,'actions')
 if(i===0)action(tools,...actions.supplies)
 for(const code of s.files||[])action(tools,code+' · 3MF ↓',()=>one(platePath(code)))
 for(const a of s.actions||[])action(tools,...actions[a])
 if(s.art)action(tools,'View diagram',()=>drawing(s.art))
 const guide=element(tools,'a','Guide p. '+s.page+' ↗','btn')
 guide.href=$('pdf').href+'#page='+s.page
 guide.target='_blank';guide.rel='noopener'
 const ol=element(panel,'ol')
 for(const task of s.tasks)element(ol,'li',task)
 const check=element(panel,'div',undefined,'hint')
 element(check,'strong','Check before continuing');element(check,'p',s.pass)
 const bottom=element(panel,'div',undefined,'stepfoot')
 const mark=element(bottom,'label',undefined,'check'),toggle=element(mark,'input')
 toggle.type='checkbox';toggle.checked=!!progress.steps[i]
 element(mark,'span','I checked this step')
 toggle.onchange=()=>{progress.steps[i]=toggle.checked;storeProgress();overview()}
 const controls=element(bottom,'div',undefined,'actions')
 if(i>0)action(controls,'← Previous',()=>instruction(i-1))
 action(controls,'Show part',()=>{chooseView(s.view);toModel()})
 action(controls,i===steps.length-1?'Review steps':'Next →',()=>instruction(i+1===steps.length?-1:i+1),'primary')
}
$('returnStep').onclick=()=>{
 chooseArea('build')
 if(matchMedia('(max-width:920px)').matches)$('step').scrollIntoView({block:'start'})
}
function openWires(index){
 $('wireSet').selectedIndex=index;$('wireFind').value='';listWires();chooseArea('wires')
 if(matchMedia('(max-width:920px)').matches)$('sections').scrollIntoView({block:'start'})
}
function listWires(){
 const which=$('wireSet').selectedIndex,query=$('wireFind').value.trim().toLowerCase()
 const data=orderedWires(which)
 const list=$('wireList')
 list.replaceChildren()
 function countWires(){txt('wireProgress',data.filter(r=>progress.wires.includes(r[0])).length+' / '+data.length+' connections checked')}
 for(const r of data.filter(r=>r.join(' ').toLowerCase().includes(query))){
  const [id,name,role,a,b,mm]=r
  if(!query&&id==='W001')element(list,'h3','After checking isolation, connect power leads')
  if(!query&&which===0&&id==='W030')element(list,'h3','First fit 2.2 kΩ resistors across E1–F1 and E7–F7')
  if(!query&&which===0&&id==='W084')element(list,'h3','After testing GUN, unplug USB to add DELIVERY')
  const label=element(list,'label',undefined,'check'),tick=element(label,'input')
  tick.type='checkbox';tick.checked=progress.wires.includes(id)
  const group=element(label,'div')
  element(group,'span',id+' · '+role+' · '+mm+' mm','wire-num')
  element(group,'b',name);element(group,'span',a+' → '+b)
  tick.onchange=()=>{
   progress.wires=progress.wires.filter(w=>w!==id)
   if(tick.checked)progress.wires.push(id)
   storeProgress();countWires()
  }
 }
 if(!list.children.length)element(list,'p','No match in this list. Try Full panel or clear the search.')
 countWires()
}
$('wireSet').onchange=listWires;$('wireFind').oninput=listWires
function drawing(name){
 const key='Artwork/'+name+'.svg'
 const url=files[key]?URL.createObjectURL(new Blob([files[key]],{type:'image/svg+xml'})):'P05/'+key
 $('art').src=url;$('art').alt=name;txt('artTitle',name);$('saveArt').onclick=()=>one(key)
 $('drawing').onclose=()=>{if(url.startsWith('blob:'))URL.revokeObjectURL(url)}
 $('drawing').showModal()
}
document.addEventListener('click',e=>{
 const b=e.target.closest('button')
 if(!b)return
 if(b.dataset.sheet){
  const starting=step<0?!progress.steps[4]:step<5
  showSheet(b.dataset.sheet,b.hasAttribute('data-trial-only')||(b.hasAttribute('data-start')&&starting))
 }
 if(b.dataset.art)drawing(b.dataset.art)
 if(b.dataset.view)chooseView(b.dataset.view)
 if(b.hasAttribute('data-trial'))trialDownload()
})
const main=document.querySelector('main')
function expand(on){
 main.classList.toggle('wide',on);$('wide').setAttribute('aria-pressed',on)
 $('wide').title=on?'Show instructions':'Expand model';$('wide').setAttribute('aria-label',$('wide').title)
}
$('wide').onclick=()=>expand(!main.classList.contains('wide'))
window.addEventListener('keydown',e=>{if(e.key==='Escape'&&!document.querySelector('dialog[open]'))expand(false)})
function viewLink(){
 const setup=new URLSearchParams({p05:'1',printer:$('printer').value,rail:$('rail').selectedIndex,view,tab,area,step,separation:$('explode').value,lamps:+lit,tactile:$('tactile').value,toggles:$('toggles').value})
 const pose=cameraState()
 if(pose)setup.set('camera',pose.join(','))
 return 'https://robgrady.github.io/f4e-pilot-panel/#'+setup.toString()
}
let incomingPose
function restore(){
 if(location.hash==='#feedback'){
  $('feedback').click()
  return
 }
 const state=new URLSearchParams(location.hash.slice(1))
 if(state.get('p05')!=='1')return
 original=null
 for(const id of ['printer','tactile','toggles'])if([...$(id).options].some(o=>o.value===state.get(id)))$(id).value=state.get(id)
 if(state.has('rail'))$('rail').selectedIndex=state.get('rail')==='1'?1:0
 for(const b of $('tabs').children)if(b.dataset.tab===state.get('tab'))tab=b.dataset.tab
 const n=Number(state.get('step'))
 instruction(state.has('step')&&Number.isInteger(n)&&steps[n]?n:-1,false)
 if(['parts','wires','build'].includes(state.get('area')))chooseArea(state.get('area'))
 lit=state.get('lamps')!=='0';$('lamps').checked=lit
 const name=state.get('view')
 const modes=[...groups.map(r=>r[0]),...[...$('views').children].map(b=>b.textContent)]
 selectHardware();update();table()
 chooseView(modes.includes(name)?name:steps[step]?.view??view,state.has('separation')?Math.min(100,number(state.get('separation'))):undefined,false)
 incomingPose=state.get('camera')?.split(',').map(Number)
 applyCamera(incomingPose)
 if(!state.has('area')&&state.has('tab'))showSheet(tab,state.get('trial')==='1')
 if(state.get('options')==='1')openSettings('upgrades')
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
$('explode').value=view==='Exploded'?100:0
chooseArea('build');selectHardware();update();table();overview();listWires();restore()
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
 const depth={Control:139,Front:49,Moving:104,Wire:-16,H2C:-64,U1:-64,Shell:-165,Tray:-366,Rail:-423,Clicks:82}
 const palette={Front:0x202329,Control:0x30353a,Wire:0x216c69,Moving:0xd4c8b1,H2C:0x64787d,U1:0x64787d,Shell:0x46555a,Tray:0x649492,Rail:0x59656e}
 for(const [name,pos,rot,cat,hue] of d.scene){
  const file=d.parts.find(([s,f])=>f===name+'.stl')
  const g=new T.Group()
  const glow=hue==='green'?0x60e1a2:hue==='amber'?0xffae42:name.includes('diffuser')?0x57b6fa:0
  const color=glow||((cat==='Clicks')?(name.endsWith('Rotor')?0x1b9fb3:0xf8933a):name==='M - Jett button'?0xd13f26:palette[cat])
  const obj=mesh('Print/'+file[0]+'/'+file[1],color,!!glow)
  g.name=name;g.add(obj)
  g.rotation.set(...rot.map(x=>x*rad),'ZYX')
  const min=new T.Box3().setFromObject(g,true).min
  g.position.set(...pos).sub(min)
  if(files['_ink/'+name+'.stl']){
   const ink=mesh('_ink/'+name+'.stl',0xfef8e6)
   ink.position.z=.025;g.add(ink)
  }
  if(name.endsWith('collar'))add(g,'Post',name.includes('54 mm')?-101:-369)
  else add(g,cat,depth[cat]+(name.endsWith('button')?41:0)+(glow?10:0))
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
  g.name='Lever';add(g,'Control',99)
 }
 function label(g,x,y,z,w,h,str,col='#142c3c'){
  const c=document.createElement('canvas');c.width=512;c.height=160
  const ct=c.getContext('2d');ct.font='bold 124px sans-serif';ct.textAlign='center';ct.textBaseline='middle';ct.fillStyle=col;ct.fillText(str,256,80,488)
  const map=new T.CanvasTexture(c);map.colorSpace=T.SRGBColorSpace
  const l=new T.Mesh(new T.PlaneGeometry(w,h),new T.MeshBasicMaterial({map,transparent:true,depthWrite:false}))
  l.position.set(x,y,z);g.add(l)
 }
 for(const [x,y] of [[42.5,-164],[193,-231.5]]){
 const rods=new T.Group();for(const deg of [60,180,300])
  shaft(rods,x+9.35*Math.cos(deg*rad),y+9.35*Math.sin(deg*rad),14.3,1.5,18,16,0xbfcbc7)
 add(rods,'Rods',162)
 }
 const films=new T.Group()
 for(const [x,t] of [[156.5,'HEAT'],[176.5,'RDR'],[196.5,'RDR'],[216.5,'HEAT']]){
  label(films,x,-142.5,2.87,13,4.8,t)
 }
 label(films,182,-180.5,2.87,13,4.8,'CL TK')
 films.name='Film';add(films,'Control',149)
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
 pcb.name='Mega';board.name='Breadboard';add(pcb,'Boards',-306);add(board,'Boards',-306)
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

 // Simplified hardware for the build sequence. It is deliberately separate from the print files.
 function hardware(tag,name,delta){
  const g=new T.Group();g.name=name;add(g,tag,delta)
  return g
 }
 for(const [x,y,code] of [[33,18.5,'A0'],[82.8,82.4,'A1'],[46,229,'A2'],[28,61,'A3'],[42.5,164,'A4'],[110,163,'A5'],[193,231.5,'A6'],[111.5,229,'A7']]){
  const g=hardware('Pots',code+' pot',7)
  shaft(g,x,-y,-8,8.45,9.5,24,0x79858b)
  shaft(g,x,-y,-12.9,7,1.6,24,0x946b36)
  shaft(g,x,-y,0,3.45,6,24,0x838c91)
  shaft(g,x,-y,10,2.92,13.6,24,0xc6c8c5)
  const nut=hardware('Nut',code+' nut',95)
  shaft(nut,x,-y,1.3,5.72,2.5,6,0xb8bcba)
 }
 for(const [x,y] of [[144,89],[158,182.5],[202,182.5],[81,229]]){
  const g=hardware('Pots','Toggle',7)
  block(g,x,-y,-7.75,7.9,13.2,9.5,0x4c6270)
  for(const off of [-4.7,0,4.7])block(g,x,-y+off,-14.5,2,.76,4,0xb9b5a7)
 }
 function button(x,y,z,tag,code,offset){
  const g=hardware(tag,code,offset)
  block(g,x,y,z+1.6,6,6,3.2,0x33373a);block(g,x,y,z+3.3,5.8,5.8,.25,0xc9ceb9)
  shaft(g,x,y,z+3.85,1.7,.9,18,0xebe9cc)
  for(const dx of [-3.25,3.25])for(const dy of [-2.25,2.25])block(g,x+dx,y+dy,z-1.35,.46,.7,3.7,0xbcc0be)
 }
 for(const [x,y,id] of [[42.5,164,'A4'],[193,231.5,'A6']]){
  for(const dy of [-12.8,12.8])button(x,-y+dy,0,'Center',id+' tactile',55)
 }
 for(const [x,y] of [[60.2,82.4],...[0,1,2,3,4].map(i=>[15+22.6*i,105])]){
  button(x,-y,-5.55,'Tact','Key switch',31)
 }
 for(const side of [1,-1]){
  const g=hardware('LED','Key LED',-24)
  const y=-82.4+side*5.2
  shaft(g,60.2,y,-5.2,1.5,4.4,20,side>0?0x30ac7c:0xefac3c)
  shaft(g,60.2,y,-7.5,1.85,.7,24,0xb7cead)
  for(const dy of [-1.4,1.4])shaft(g,60.2,y+dy,-15.55,.23,15.4,12,0xbcc5c6)
  const holder=hardware('LampSocket','L - LED socket',0)
  const socket=mesh('Print/Sockets/L - LED socket.stl',0x216c69)
  socket.rotation.x=Math.PI
  socket.position.set(60.2-2.055,y+3.125,side>0?-17.5:-20)
  holder.add(socket)
 }
 for(const x of [24.5,209.5])for(const y of [126,244]){
  const g=hardware('Bolt','M5',-480)
  shaft(g,x,-y,-53,2.5,100,20,0xb7bebe)
  shaft(g,x,-y,-4.25,4.6,2.5,18,0xa3b4b8)
  shaft(g,x,-y,-92.5,4.7,5,6,0xb0babe)
 }
 function sample(name,category,x,y,depth){
  const f=d.parts.find(r=>r[1]===name+'.stl')
  const object=mesh('Print/'+f[0]+'/'+f[1],category==='Trial'?0x415359:0x337e77)
  object.name=name;object.position.set(x,y,0)
  add(object,category,depth)
 }
 sample('00 - Mode and key trial','Trial',0,0,0)
 sample('00 - Spring gauge','Trial',106,21,0)
 for(const [name,x,y] of [['K3 - Spring seat',0,19],['T - Center switch',23,23],['P - Pot socket',0,4],['S - Toggle socket',25,0],['L - LED socket',45,4]])sample(name,'Sockets',x,y,0)
 const catTilt={Front:[.14,.085,1],Assembled:[.68,.36,1],Exploded:[1.48,.42,1],Rear:[.18,.12,-1],
  Tray:[.08,-.13,1],Detents:[0,0,1],Carrier:[.42,.2,1],Shell:[.67,.42,1],Mount:[1.1,.51,1],
  Delivery:[1.42,.55,1],Jett:[1.42,.55,1],Key:[1.4,.5,1],Sockets:[.22,-.32,1],Trial:[.32,-.43,1],Faces:[.18,.08,1]}
 const full=['Exploded','Assembled','Front','Rear']
 const titles={Exploded:'Pilot controls to rail plate',Assembled:'Assembled panel',Front:'Pilot view',Rear:'Rear and rig profile',
  ...Object.fromEntries(groups.map(([key,code,title])=>[key,title]))}
 // Measure bounds once per object, before moving any of the sections.
 for(const o of objects){
  o.name=o.group.name
  const bounds=new T.Box3().setFromObject(o.group)
  o.center=bounds.getCenter(new T.Vector3())
  o.corners=[]
  for(const x of [bounds.min.x,bounds.max.x])for(const y of [bounds.min.y,bounds.max.y])for(const z of [bounds.min.z,bounds.max.z])o.corners.push(new T.Vector3(x,y,z))
 }
 const keyDepth={K1:1,K2:15,K3:-22,K4:24,Tact:-10,LED:-34,LampSocket:-45}
 function layout(o,f){
  const {cat:c,group:g,name:n,center:p}=o
  g.position.copy(o.origin)
  if(c===exclude()||o.dir&&o.dir!==$('rail').selectedIndex+1)return false
  if(['Trial','Sockets'].includes(view)||['Trial','Sockets'].includes(c))return c===view
  if(view==='Key'){
   const z=keyDepth[c]??keyDepth[n.slice(0,2)]
   if(z===undefined||Math.abs(p.x-60.2)>2||Math.abs(p.y+82.4)>7)return false
   g.position.z+=f*z;return true
  }
  if(c==='LED'||c==='LampSocket')return false
  if(['Delivery','Jett'].includes(view)){
   const first=view==='Delivery',id=first?'A4':'A6',x=first?42.5:193,y=first?-164:-231.5
   if(Math.abs(p.x-x)>25||Math.abs(p.y-y)>25)return false
   const z=n.endsWith('button')?88:n.endsWith('grip')?47:n.endsWith('Rotor')?27:
    n.endsWith('Spring')?6:c==='Rods'?70:c==='Moving'?10:c==='Center'?-14:n.startsWith('T -')?-31:
    c==='Pots'?-56:c==='Nut'?-5:n.startsWith('P -')?-56:null
   if(z===null||n.startsWith('A')&&!n.startsWith(id))return false
   g.position.z+=z*f;return true
  }
  if(view==='Detents')return ['Front','Clicks'].includes(c)&&!n.startsWith('K1')&&!n.includes('well')
  if(view==='Tray'){
   if(c==='Boards')g.position.z+=f*35
   return ['Boards','Tray'].includes(c)
  }
  if(view==='Mount'){
   if(c==='Profile')g.position.z-=f*107
   return c==='Rail'||c==='Profile'
  }
  if(view==='Carrier'){
   if(c==='Post')g.position.z-=f*45
   return c==='Post'||c==='U1'||c==='H2C'
  }
  if(view==='Faces')return ['Front','Control','Clicks','Moving','Rods','Pots','Center','Tact','Wire','Nut'].includes(c)
  if(view==='Shell'&&c!=='Shell')return false
  if(c==='Profile'&&view!=='Rear')return false
  if(c==='Shell'){
   const gap=(view==='Shell'?27:12)*f
   g.position.x+=(n.startsWith('D1')||n.startsWith('D2'))?-gap:gap
   g.position.y+=(n.startsWith('D1')||n.startsWith('D3'))?gap:-gap
   if(view==='Shell')return true
  }
  g.position.z+=f*o.mult
  return true
 }
 function projectCenter(obj){
  const point=obj.center.clone()
  if(obj.cat==='Rail')point.set(198,-193,-84)
  if(obj.name==='Mega'&&view==='Exploded')point.set(127,-151,-57)
  if(obj.name.startsWith('K1 -'))point.x+=7.8
  if(obj.cat==='LED')point.z=-6.4
  if(obj.cat==='Moving')point.y+=12
  if(obj.cat==='Center')point.x-=2
  if(obj.name.endsWith('Rotor')&&view!=='Detents')point.y+=20
  return point.add(obj.group.position).sub(obj.origin).project(cam)
 }
 const tags=$('leaders')
 function annotate(){
  tags.replaceChildren()
  if(!$('labels').checked)return
  const W=stage.clientWidth,H=stage.clientHeight,narrow=W<590
  const sep=Number($('explode').value)
  let labels=[]
  if(view==='Exploded'&&sep>35)labels=[
   ['Controls','U - Brightness',0],['Faces','M - No-solder main',1],['Carrier',split()?'C3 -':'C -',0],
   ['Shell','D2 -',1],['Mega','Boards',0],['Tray','E5 - USB',1],['Rail plate','Rail',0]]
  else if(view==='Key'&&sep>25)labels=[['K4 lenses','K4 -',0],['K2 shuttle','K2 -',1],['K1 bezel','K1 -',0],['Switch','Tact',1],['K3 seat','K3 -',0],['LEDs','LED',1],['L sockets','LampSocket',0]]
  else if(['Jett','Delivery'].includes(view)&&sep>25)labels=[['Push cap','button',0],['Pins','Rods',1],['Grip','grip',0],['Rotor','Rotor',0],['Ring','Moving',1],['Switches','Center',0],['T socket','T -',1],['Pot','Pots',0]]
  else if(view==='Trial')labels=[['Face sample','00 - Mode',0],['Spring gauge','00 - Spring',1]]
  else if(view==='Sockets')labels=[['K3','K3 -',0],['T','T -',0],['P','P -',1],['S','S -',1],['L','L -',1]]
  else if(view==='Tray')labels=[['Mega 2560','Boards',0],['Breadboard','Breadboard',1],['E5 tray','E5 - USB',0]]
  else if(view==='Mount'||view==='Rear')labels=[['R plate','Rail',0],['Rig profile','Profile',1]]
  else if(view==='Carrier')labels=[['Carrier',split()?'C3 -':'C -',0],['Spacer','Post',1]]
  else if(view==='Shell')labels=[['D1','D1 -',0],['D3','D3 -',0],['D2','D2 -',1],['D4','D4 -',1]]
  else if(view==='Detents')labels=[['ARM','A3 ARM - Rotor',0],['DELIVERY','A4 DELIVERY - Rotor',1],['WPN SEL','A5 WPN SEL - Rotor',0],['QTY','A7 QTY - Rotor',1],['JETT','A6 JETT - Rotor',1]]
  else labels=[['Brightness','U - Brightness',0],['DELIVERY','M - Mode button',1],['QTY','B - Quantity dial',1],['JETT','M - Jett button',1],['GUN','K2 -',0],['HEAT','L - HEAT',0]]
  const occupied=[[],[]],ns='http://www.w3.org/2000/svg'
  function addSvg(tag,attrs){
   const s=document.createElementNS(ns,tag)
   for(const [k,v]of Object.entries(attrs))s.setAttribute(k,v)
   tags.append(s);return s
  }
  for(const [label,key,side] of labels){
   const obj=objects.find(o=>o.group.visible&&o.cat===key)||objects.find(o=>o.group.visible&&o.name.includes(key))
   if(!obj)continue
   const pos=projectCenter(obj)
   const px=(pos.x+1)*W/2,py=(1-pos.y)*H/2
   if(px<0||px>W||py<44||py>H-34)continue
   const w=label.length*(narrow?6.5:7.5)+15
   const y=side?H-(narrow?49:76):(narrow?59:82)
   let x=Math.max(w/2+7,Math.min(W-w/2-7,px))
   function overlaps(x){return occupied[side].some(([a,b])=>Math.abs(x-a)<(w+b)/2+6)}
   let end=x
   for(let i=1;i<60&&overlaps(end);i++)end=x+(i%2?-1:1)*Math.ceil(i/2)*4
   if(end<w/2||end>W-w/2||overlaps(end)||Math.abs(py-y)<16)continue
   occupied[side].push([end,w])
   addSvg('path',{d:'M'+px+' '+py+'L'+px+' '+(y+(side?-20:20))+'L'+end+' '+y})
   addSvg('circle',{cx:px,cy:py,r:3.25})
   addSvg('rect',{x:end-w/2,y:y-11,width:w,height:22,rx:4})
   addSvg('text',{x:end,y:y+4,'text-anchor':'middle'}).textContent=label
  }
 }
 let raf=0
 render=()=>{if(!raf)raf=requestAnimationFrame(()=>{renderer.render(scene,cam);annotate();raf=0})}
 orbit.addEventListener('change',render)
 orbit.minZoom=.2;orbit.maxZoom=10
 function fit(align=true){
  const w=stage.clientWidth,h=stage.clientHeight
  if(!w||!h)return
  const axis=align?new T.Vector3(...catTilt[view]).normalize():cam.position.clone().sub(orbit.target).normalize()
  const right=new T.Vector3().crossVectors(cam.up,axis).normalize(),up=new T.Vector3().crossVectors(axis,right)
  const area=new T.Box3()
  for(const o of objects)if(o.group.visible){
   const delta=o.group.position.clone().sub(o.origin)
   for(const corner of o.corners){
    const p=corner.clone().add(delta)
    area.expandByPoint(new T.Vector3(p.dot(right),p.dot(up),p.dot(axis)))
   }
  }
  const center=area.getCenter(new T.Vector3()),dim=area.getSize(new T.Vector3())
  const small=w<590,labels=$('labels').checked
  const padding=labels?(small?146:194):(small?84:118)
  const scale=Math.max(dim.x/(w*(small?.92:.94)),dim.y/Math.max(120,h-padding))
  Object.assign(cam,{left:-w*scale/2,right:w*scale/2,top:h*scale/2,bottom:-h*scale/2})
  orbit.target.copy(right.multiplyScalar(center.x)).add(up.multiplyScalar(center.y+scale*(small?6:4))).addScaledVector(axis,center.z)
  cam.position.copy(orbit.target).addScaledVector(axis,1100)
  if(align)cam.zoom=1
  cam.updateProjectionMatrix();orbit.update();render()
 }
 function size(){
  renderer.setSize(stage.clientWidth,stage.clientHeight,false)
  fit(false)
 }
 cameraState=()=>[...cam.position.toArray(),...orbit.target.toArray(),cam.zoom].map(v=>+v.toFixed(4))
 applyCamera=pose=>{
  if(pose?.length!==7||!pose.every(n=>Number.isFinite(n)&&Math.abs(n)<5000)||pose[6]<.2||pose[6]>10)return
  if(Math.hypot(pose[0]-pose[3],pose[1]-pose[4],pose[2]-pose[5])<1)return
  cam.position.fromArray(pose);orbit.target.fromArray(pose,3)
  cam.zoom=pose[6];cam.updateProjectionMatrix();orbit.update();render()
 }
 show=(reset=true)=>{
  highlight('views',view)
  for(const b of document.querySelectorAll('[data-view]'))b.setAttribute('aria-pressed',b.dataset.view===view)
  for(const b of $('groups').children)b.classList.toggle('active',b.dataset.group===view)
  const a=+$('explode').value/100
  for(const o of objects)o.group.visible=layout(o,a)
  for(const [m,c] of lamps){m.color.set(lit?c:0x879399);m.emissive.set(lit?c:0);m.emissiveIntensity=.22}
  $('explode').disabled=['Sockets','Trial'].includes(view)
  $('explode').parentElement.hidden=$('explode').disabled
  txt('percent',Math.round(a*100)+'%')
  txt('viewTitle',titles[view])
  txt('status',view==='Detents'?'Blue rotors · Orange springs':view==='Tray'?'USB on the left · Board outlines are approximate':view==='Rear'||view==='Mount'?'Verify 40 mm centers on the actual rail':'Drag to orbit · Scroll to zoom · Shift-drag to pan')
  if(reset)fit()
  render()
 }
 for(const b of $('views').children)b.onclick=()=>chooseView(b.textContent,undefined,false)
 $('explode').oninput=()=>{
  const a=+$('explode').value
  if(full.includes(view)&&view!=='Exploded')chooseView('Exploded',a,false)
  else if(['Detents','Faces'].includes(view))chooseView('Exploded',a)
  else{show(false);if(cam.zoom===1)fit(false)}
 }
 $('lamps').onchange=()=>{lit=$('lamps').checked;show(false)}
 $('labels').onchange=()=>fit(false)
 $('minus').onclick=()=>zoomBy(.8)
 $('plus').onclick=()=>zoomBy(1.25)
 function zoomBy(scale){
  cam.zoom=Math.max(orbit.minZoom,Math.min(orbit.maxZoom,cam.zoom*scale))
  cam.updateProjectionMatrix();orbit.update();render()
 }
 $('resetview').onclick=()=>fit()
 renderer.setSize(stage.clientWidth,stage.clientHeight,false)
 show()
 let currentSize=stage.clientWidth+':'+stage.clientHeight
 new ResizeObserver(()=>{
  const next=stage.clientWidth+':'+stage.clientHeight
  if(next!==currentSize){size();currentSize=next}
 }).observe(stage)
 applyCamera(incomingPose)
}

async function start(){
 try{
  files=await loadFiles()
 }catch(err){
  console.error(err)
  txt('loading','3D unavailable · Reload to retry')
  txt('status','The BOM, trial kit and individual print files remain available.')
  txt('kit','Selected build unavailable')
  $('starter').onclick=null
  if(pendingTrial)trialDownload()
  txt('starter','Standard trial ZIP ↓')
  for(const id of ['views','zoom','shortcuts','switches'])$(id).hidden=true
  $('explode').parentElement.hidden=true
  return
 }
 bundle.remove();$('loading').remove();$('poster').remove()
 $('kit').disabled=false
 if(pendingTrial){txt('starter','Trial kit · 45 g ↓');trialDownload()}
 try{viewer()}catch(err){
 console.warn('3D unavailable',err)
 const img=new Image();img.alt='P05 front proof';img.src=URL.createObjectURL(new Blob([files['Artwork/Front proof.svg']],{type:'image/svg+xml'}))
 $('stage').replaceChildren(img);for(const id of ['views','zoom','shortcuts','switches'])$(id).hidden=true
 $('explode').parentElement.hidden=true;txt('viewTitle','P05 front proof')
 txt('status','Static proof · Enable WebGL 2 for interactive views. All downloads remain available.')
}
}
start()
