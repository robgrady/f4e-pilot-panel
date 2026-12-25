const steps=[
 ['explode','Plan the stack','Use this 09 Value 2925 set with 70 mm posts and the adjustable R plate. Reserve 139 mm behind the face plus hardware and side cable bends.','Open the print checklist. The 95 installed prints exclude five coupons. Use only one copy of each alternative.','Disconnect all power before wiring or assembly.'],
 ['faces','Check before committing','Print E0 and 00a–c first at 0.20 mm. Check the sleeve, tap, tie slots, face holes, complete key and rail hardware. Measure both 2925 shafts.','Use 08 to compare Ø3.36, 4.78, 6.30 and 6.60 bores. Substitute a small grip only on a measured Ø4.5 shaft.','Use the reference viewers to prove one key and both push centers.'],
 ['carrier','Join the carrier','Lay C1, C2 and C3 pilot side down on a flat surface. Fit four J straps behind the seams. The left two run vertically, the right two horizontally.','Seat eight M4 × 16 countersunk heads from the front. Add washers and nuts behind. Attach four M5 × 70 female posts with front M5 × 12 flat heads.','Check all heads are flush. The post pattern is 185 × 118 mm.'],
 ['U','Build U and B','Seat FLT INST and ARM on U. Fit INTERVAL, QTY and the multiplier on B. Fit the locator above each C&K shaft.','Check NOSE at noon. Start QTY at P and check that clockwise motion gives S. Tap grip pilots M3 × 0.5 by hand off the shafts.','Check each 10 kΩ wiper with a meter. Use J06 for the three trim wipers.'],
 ['S','Build six illuminated keys','Seat DIM. Fit K4 lenses to each K2, slide into K1 from behind, then seat K3 with a metered B3F-1000. Fit green above yellow and add two K5 seats per key.','Use one 560 Ω resistor per LED. Mount each K1 from the front. Keep the shoulder and plunger clear.','Check free return, independent windows and labels in GUN, LO, LI, CTR, RI, RO order.'],
 ['M','Fit the main face','Use the two M halves. Seat both 2925 tabs at pilot left. Install MASTER, INTLK and center-off RDR MSL. Use the selector guide to install the two sliding centers.','Use the fixed arc on DELIVERY only. Set DIRECT at raw 7. WPN SEL and JETT each need eight distinct throws.','Check each push independently. Black is local test D15. Red is D14.'],
 ['L','Build the indicator wells','Install both HEAT wells and both RDR wells, plus CL TK on M. HEAT splits left/right. RDR splits top/bottom.','Install nine blue LEDs with nine K5 seats and R13–R21. Fit diffusers and matching films. CL TK uses one LED.','Compact nuts must clear the wells. Check for light leakage.'],
 ['controls','Attach the controls','Label pigtails before feeding them through C. Butt M1 to M2 and leave 1 mm between other sections. Keep access to rear terminals.','Use 17 M3 × 12 pan heads with compact nuts. Snug in stages. Do not bow the faceplates.','Check the movement of every knob and button before adding the shell.'],
 ['shell','Trial-fit D1 to D4','From the front, D1 above D2 at left and D3 above D4 at right. Engage the lips around the carrier. Keep the central opening clear.','Leave the quarters removable for dressing the leads. Route behind the switch bodies and away from all posts.','Mock up reach with string. Plan removable connector breaks inside the shell.'],
 ['tray','Prepare E1','Test first on E0. Tap eight active board pilots and four cover towers M2.5 × 0.45. Inspect sleeve bores. Thread ties from below before closing access.','Place loose leads through the four windows before fitting the shells or crimping the plug ends. Keep the slot edges smooth.','USB goes to your left in rear service view. Leave two upper Mega pilots unused.'],
 ['card','Populate card B','Use the 70 × 90 isolated-pad card. Make the four Ø3.2 corner holes on a 62 × 82 pattern before loading. Seat four 20-pin DIP sockets, notches up.','U3 and U4 are the upper pair. U1 and U2 sit below. Use a 100 nF bypass per chip. Fit six 3.3 kΩ and two 10 kΩ pull-ups.','Use the Driver workshop pad maps for the physical layout. Leave chips out until continuity checks pass.'],
 ['boards','Install A and B','Set the Mega USB left. Use only the four marked holes on the board template. Fit B on all four bosses. Use eight M2.5 × 6 low insulating screws in total.','Keep the head at the lower-left Mega hole within Ø4 mm. All other board heads must be at most Ø4.4. Keep tails under 4 mm.','Measure all board plugs and bends within 20 mm above the board surface.'],
 ['power','Route local power and data','Tie C facing left. Strap F1 twice beside C and put its 500 mA fuse in the lamp positive lead. Secure insulated distribution at E. Mount optional F on 2 mm foam and retain it.','Keep USB logic B.V and fused light E.L separate. Join returns at E.G. Use short links from the Mega to B. Route the driver return directly to E.G.','Use atlas sheets 3–7. No external power on the Mega 5 V pin.'],
 ...[['W1','36 leads · switches and selectors','J01 ARM, J02 DELIVERY, J03 WPN SEL, J04 JETT and J05 switches. Pass through the upper-left opening.','Leave D30–38 empty. JETT throw 8 goes to A3.'],['W2','18 leads · trims and quantity','J06 carries the three wipers and their rails. J07 carries the 12 QTY contacts and common. Use the long opening below A.','Keep wiper leads separate from dimming lines.'],['W3','21 leads · keys and lamps','J08 keys, J09 green and J10 yellow enter above B. Station signals each meet an independent pull-up at K1–K6 on B.','Each color uses a separate fused feed. Never join the individual sinks.'],['W4','12 leads · blue and backlight','Pass J11 and J12 below B. J11 carries nine blue returns and one fused feed. Optional J12 supplies strip positive from E.L and negative via F Out.','Without F and the strip, omit J12 and the module wiring.']].map(([k,t,a,b])=>['w'+k[1],k+'  /  '+t,a,'Check both cable ends in Wiring. Use the mating-face sheet to confirm each cavity. Leave a service loop in the shell.',b]),
 ['bench','Prove the harness','With power removed, test every conductor and adjacent pair. Check both rails, fuse isolation and all DIP pins. Fit chips notch up. Ground D21 at reset.','Upload the bundled sketch to the Mega. Test on USB first at 115200. Verify lamp polarity and fit F1 unpowered. Start USB before lamp power. Send w for 21 steps, x to stop.','Stop on heat, resets or a blown fuse. Turn off lamps before USB.'],
 ['cover','Close the rear bay','With both sources off, remove D21. Mate the marked plugs. Stagger housings and secure loose leads. Set E2 down freely before adding four M2.5 × 8 pan heads.','Fit four Ø8/5.3 × 50 metal sleeves. Prepare R for the chosen extrusion before closing up. Keep inward hardware within 10 mm.','If E2 rocks, reopen it. Never use screws to draw a cover over trapped wires.'],
 ['rear','Mount and commission','Support the assembly. Use four M5 × 70 bolts and 1 mm washers from behind through R, sleeves and rear web. Check 8 mm nominal engagement.','Strain-relieve both external cords. Retest after moving any cable. For DCS use the matching P04 bridge instructions and start in the parked pilot seat.','The prototype has no load rating. Verify your rail, fasteners and actual offset.']
];
const quick=[['faces','Faces'],['carrier','Carrier'],['shell','Shell'],['boards','Electronics'],['wires','W1–W4'],['shellruns','Panel leads'],['through','Through box'],['cover','Cover']];
const esc=x=>String(x??'').replaceAll('&','&amp;').replaceAll('<','&lt;').replaceAll('>','&gt;').replaceAll('"','&quot;');
const link=(href,name)=>'<a class="file" href="'+href+'">'+name+' ↗</a>';
const safe=()=>container.scrollTop=0;
function nav(){
 $('rail').innerHTML=quick.map(([v,n])=>'<button data-v="'+v+'">'+n+'</button>').join('');
 document.querySelectorAll('[data-v]').forEach(b=>b.onclick=()=>{openTab('parts',b.dataset.v)});
}
function tabs(t){tab=t;for(let b of Q('[data-tab]'))b.setAttribute('aria-pressed',t===b.dataset.tab)}
function assembly(m){
 tabs('parts');
 let k=info[m];let ids=['U','S','M','B','L','C','D','E1','A–F','E2','R'];
 container.innerHTML='<small>09   /   Bay 70   •   Rail 80</small><h2>'+(k?k[0]:'Explore the assembly')+'</h2>'+(k?'<p>'+k[2]+'</p><button id="restore">Show all parts</button>':'<p class="muted">Select a section or drag the slider. The shop handles permanent wiring. Start with the plug-in guide for home assembly.</p>')+
 Object.entries(info).map(([v,[name,sub]],i)=>'<button class="row" data-isolate="'+v+'" aria-pressed="'+(v===m)+'"><b>'+ids[i]+'</b><span>'+name+'<em>'+sub+'</em></span><i>›</i></button>').join('')+
 '<div class="note">95 installed prints · five test files. Hardware shapes represent the space required. Use the drawings to confirm actual terminals and mounting dimensions.</div>'+
 link('Reference/Button viewer.html','Single station button')+link('Reference/Selector viewer.html','Both push-center selectors')+link('Plug-in budget.xlsx','Plug-in budget and suppliers')+
 '<div class="msg">The shop builds both electrical assemblies. Use the Driver workshop for current pad locations and home setup.</div>';
 if(k)$('restore').onclick=()=>assembly('explode');
 for(let b of Q('[data-isolate]'))b.onclick=()=>assembly(m===b.dataset.isolate?'explode':b.dataset.isolate);
 show(m);safe()
}
const checks=new Set();
function walkthrough(n){
 tabs('build');step=n;
 let [v,name,a,b,c]=steps[n];
 container.innerHTML='<div id="meter"><small>Shop reference · Step '+(n+1)+' of 20</small><small id="total"></small></div><progress id="prog" max="20"></progress><div class="steps">'+steps.map((row,i)=>'<button class="step" data-step="'+i+'" title="'+esc(row[1])+'" aria-pressed="'+(i===n)+'">'+(checks.has(i)?'✓ ':'')+(i+1)+'</button>').join('')+'</div><h2>'+name+'</h2><p>'+a+'</p><p>'+b+'</p><div class="note">'+c+'</div>'+
 (n>=13&&n<=16?'<div class="actions"><button id="other">Panel side</button><button id="trace">Trace leads</button></div>':'')+
 (n===3?'<button id="lower">Inspect B</button>':n===4?link('Reference/One button.pdf','Station key assembly'):n===5?link('Reference/Selector workshop.pdf','Push-center assembly'):n===9||n===11?link('Reference/Board templates.pdf','Full-size board template'):n===10?link('Schedules/Shop card build.csv','Pad-by-pad checks'):n===17?link('Rig firmware/F4E_P03_Detent/F4E_P03_Detent.ino','Mega sketch'):'')+
 '<label class="check"><input type="checkbox" id="done">Checked during this session</label><div class="actions"><button id="prev">Back</button><button class="primary" id="next">'+(n===19?'Finish':'Next step')+'</button></div>';
 $('done').checked=checks.has(n);$('total').textContent=checks.size+' checked';$('prog').value=checks.size;
 $('done').onchange=()=>{checks.has(n)?checks.delete(n):checks.add(n);walkthrough(n)};
 $('prev').disabled=!n;$('prev').onclick=()=>walkthrough(n-1);$('next').onclick=()=>n===19?assembly('all'):walkthrough(n+1);
 for(let e of Q('[data-step]'))e.onclick=()=>walkthrough(+e.dataset.step);
 if($('other'))$('other').onclick=()=>{show(mode===v?'p'+v[1]:v);$('other').textContent=mode===v?'Panel side':'Tray side'};
 if($('trace'))$('trace').onclick=()=>wiring('W'+v[1]);
 if($('lower'))$('lower').onclick=()=>{show(mode==='U'?'B':'U');$('lower').textContent=mode==='U'?'Inspect B':'Inspect U'};
 show(v);safe()
}
function wiring(z='All'){
 tabs('wires');zone=z;query='';wire='';side='bay';
 container.innerHTML='<small>198 connections   /   12 plugs</small><h2>Trace a wire</h2><select id="zone" aria-label="Harness group">'+Object.entries({All:'All connections',W1:'W1   /   Switches and selectors',W2:'W2   /   Trims and quantity',W3:'W3   /   Keys and two colors',W4:'W4   /   Blue and backlight',Bay:'Power and local bay',Card:'Card and driver links',Shell:'Local panel wiring'}).map(([k,s])=>'<option value="'+k+'">'+s+'</option>').join('')+'</select><input type="search" aria-label="Find a connection" placeholder="Try D15, J03.02, LED07 or B06" id="find"><div class="actions" style="margin:0 0 11px"><button id="baySide">Tray side</button><button id="shellSide">Panel side</button><button id="throughSide">Through</button></div><div id="found"></div><div class="results" id="list"></div><div class="msg">Planning paths are projected above the hardware for visibility. No joint is implied at a crossing. Check exact pins on the wiring atlas and confirm lengths with string.</div>'+link('Reference/Connection checklist.csv','Connection checklist')+link('Reference/Mating faces.csv','Mating faces');
 $('zone').value=z;$('zone').onchange=()=>wiring($('zone').value);
 $('find').oninput=()=>{wire='';query=$('find').value.toLowerCase().trim();results()};
 $('throughSide').onclick=()=>{side='through';results()};$('baySide').onclick=()=>{side='bay';results()};$('shellSide').onclick=()=>{side='shell';results()};
 results();safe()
}
function results(){
 let rows=w.rows.filter(r=>(zone==='All'||r.zone===zone)&&(!query||[r.id,r.src,r.dst,r.via,r.note,r.ss,r.ee,r.dev,r.zone].join(' ').toLowerCase().includes(query)));
 if(query&&rows.length===1)wire=rows[0].id;
 const r=rows.find(x=>x.id===wire);
 if(!r)wire='';
 let isBay=r?!!r.a.length:zone!=='Shell',isPanel=r?!!r.s.length:!['Bay','Card'].includes(zone);
 if(!isPanel)side='bay';if(!isBay)side='shell';
 $('throughSide').disabled=!(isBay&&isPanel);
 $('throughSide').setAttribute('aria-pressed',side==='through');$('baySide').disabled=!isBay;$('shellSide').disabled=!isPanel;
 $('baySide').setAttribute('aria-pressed',side==='bay');$('shellSide').setAttribute('aria-pressed',side==='shell');
 if(r){
  let kit=r.j?w.connect[r.j-1]:null;
  $('found').innerHTML='<div class="read"><b>'+r.id+'   /   '+r.zone+'</b><br>'+esc(r.src)+' → '+esc(r.dst)+'<br><em>'+esc(r.c+' '+w.names[r.c]+' · '+r.aw+' AWG')+'<br>'+esc(r.note)+'</em></div>'+
  '<p class="muted">'+esc([r.ss,r.via,r.ee].filter(x=>x).join('  /  '))+'</p>'+
  (kit?'<p class="muted"><strong>'+r.mating[0]+' row</strong> · from left, key up<br>Bay socket '+r.mating[1]+' · shell pin '+r.mating[2]+'<br>'+kit['Bay housing']+' / '+kit['Shell housing']+'</p>':'')+
  (r.cuts?'<p class="muted">Stock plan before reserve<br>'+r.cuts.map(([end,len,c,tag])=>esc(end+' · '+len+' mm · '+c+(tag?' · '+tag:''))).join('<br>')+'</p>':'')+
  '<p><a href="Reference/Panel atlas.pdf#page='+r.page+'">Atlas sheet '+r.page+'</a> &nbsp; <button id="clear">Clear</button></p>';
  $('clear').onclick=()=>{wire='';query='';$('find').value='';results()};
  plans.cabling.groups=side==='through'?plans.through.groups:side==='bay'?intern:[...faces,...frame];plans.cabling.cam=side==='through'?plans.through.cam:straight;plans.cabling.title=r.id+'   /   '+(side==='through'?'Separated view':side==='bay'?'Electronics side':'Control side');show('cabling')
 }else{
  $('found').innerHTML='<div class="msg">'+rows.length+' matches · choose one lead for its two endpoints.</div>'+
  (zone==='All'?['W1','W2','W3','W4'].map((v,i)=>'<button class="row" data-z="'+v+'"><b style="background:'+cols[v]+'">'+v+'</b><span>'+['Switches · 36','Trims and QTY · 18','Station keys · 21','Blue and strip · 12'][i]+'</span><i>'+['J01–05','J06–07','J08–10','J11–12'][i]+'</i></button>').join(''):'');
  for(let b of Q('[data-z]'))b.onclick=()=>{let s=side;wiring(b.dataset.z);if(s==='shell')$('shellSide').click()};
  show(side==='through'?'through':zone[0]==='W'?(side==='bay'?'w':'p')+zone[1]:zone==='Bay'?'power':zone==='Card'?'card':side==='bay'?'wires':'shellruns')
 }
 $('list').innerHTML=rows.map(x=>'<button class="row" aria-pressed="'+(x.id===wire)+'" data-wire="'+x.id+'"><b style="background:'+w.hue[x.c]+'">'+x.id+'</b><span>'+esc(x.src+' → '+x.dst)+'</span></button>').join('');
 for(let e of Q('[data-wire]'))e.onclick=()=>{wire=e.dataset.wire;results();safe()}
}
function openTab(t,m){if(t==='parts')assembly(m||'explode');if(t==='build')walkthrough(step);if(t==='wires')wiring()}
function start(){
 setup();nav();
 for(let b of Q('[data-tab]'))b.onclick=()=>openTab(b.dataset.tab);
 try{
  renderer=new T.WebGLRenderer({antialias:true,alpha:true,preserveDrawingBuffer:true});
 }catch(err){$('poster').hidden=false;$('busy').hidden=true;for(let e of Q('#zoom,#views,.foot,#lbl'))e.hidden=true;assembly('explode');$('caption').textContent='Static preview • Use the PDF or a WebGL 2 browser';return}
 renderer.setPixelRatio(Math.min(2,devicePixelRatio));stage.prepend(renderer.domElement);
 cam=new T.OrthographicCamera(-250,250,160,-160,1,4500);
 cam.position.set(520,260,870);orbit=new OrbitControls(cam,renderer.domElement);orbit.minZoom=.36;orbit.maxZoom=15;
 const pm=new T.PMREMGenerator(renderer),rm=new RoomEnvironment();scene.environment=pm.fromScene(rm,.05).texture;scene.environmentIntensity=.53;pm.dispose();rm.dispose();
 for(const [x,y,z,c,p] of [[250,405,415,0xfff6e6,1.74],[-245,188,-370,0xeef6ff,1.7],[-190,-353,245,0xe6f1ff,.45]]){
 let l=new T.DirectionalLight(c,p);l.position.set(x,y,z);scene.add(l)
 }
 model();$('busy').hidden=true;
 $('spread').oninput=()=>show(mode,+$('spread').value/100,false);
 $('fit').onclick=()=>fit(true);$('labels').onchange=render;
 for(let [k,t] of [['plus',1.25],['minus',.8]])$(k).onclick=()=>{cam.zoom=T.MathUtils.clamp(cam.zoom*t,.4,14);cam.updateProjectionMatrix();render()};
 renderer.setSize(stage.clientWidth,stage.clientHeight,false);assembly('explode');
 orbit.addEventListener('change',render);
 new ResizeObserver(()=>{renderer.setSize(stage.clientWidth,stage.clientHeight,false);fit(false)}).observe(stage);
 window.shot=(m,t=false,e=null)=>{capture=true;showtags=t;show(m,e);return true};window.ok=true
}
start()
