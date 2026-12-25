let checked={};try{checked=JSON.parse(localStorage.getItem('p04driverA')||'{}')}catch{}
function map(){
 let br=bench(),under=view==='under',W=br?84:80,H=br?105:100
 let out='<svg xmlns="http://www.w3.org/2000/svg" viewBox="-5 -5 '+W+' '+H+'" style="height:'+(zoom*100)+'%;width:'+(zoom*100)+'%">'
 let ox=x=>under?70-x:x,txt=(x,y,v,s=1.5,c='#133043')=>out+='<text x="'+ox(x)+'" y="'+y+'" text-anchor="middle" dominant-baseline="central" font-size="'+s+'" font-weight="bold" fill="'+c+'">'+v+'</text>',dot=(x,y,r,c)=>out+='<circle cx="'+ox(x)+'" cy="'+y+'" r="'+r+'" fill="'+c+'"/>',line=(a,b,c,w,dash='')=>out+='<path d="M'+ox(a[0])+' '+a[1]+' L'+ox(b[0])+' '+b[1]+'" stroke="'+c+'" stroke-width="'+w+'" stroke-linecap="round" '+dash+'/>'
 for(let u=0;u<(br?4:1);u++){
 let dx=br?39*(u%2):0,dy=br?(u<2?49:0):0,w=br?35.6:70,h=br?45.7:90
 out+='<rect x="'+dx+'" y="'+dy+'" width="'+w+'" height="'+h+'" rx="1" fill="#fffdf6" stroke="#466472" stroke-width=".24"/>'
 if(br){txt(dx+17.8,dy+1.85,'U'+(u+1),1.72);line([dx+17.8,dy+4],[dx+17.8,dy+45],'#d3dcd9',1.22)}
 for(let i=0;i<(br?10:26);i++){
 let x=br?dx+13.97+(i-4+(i>=5?2:0))*2.54:3.25+i*2.54
 txt(x,dy-1.42,String.fromCharCode(65+i),1.57)
 for(let j=0;j<(br?17:34);j++){
 let y=br?dy+2.53+j*2.54:3.09+j*2.54
 if(i===0){if(!br||!dx)txt(dx-1.83,y,j+1,1.52);if(!br||dx)txt(dx+w+1.83,y,j+1,1.52)}
 if(br){line([x-1,y],[x+1,y],'#cbdbd9',.49);dot(x,y,.49,'#81999d')}else dot(x,y,.45,'#bdc9c5')
 }}
 if(!br)for(let x of [4,66])for(let y of [4,86])dot(x,y,1.75,'#8fa5a6')
 }
 const fg=focus||mode===2
 for(let r of set()){
 if((mode===2?r.id!==cavity:focus?r.id!==focus:section>=0?r.g!==section:br?(r.g===7||r.kind==='Plug'||r.kind==='Tail'):under?!['Strap','Back','Tail'].includes(r.kind):!['Socket','Part','Tail'].includes(r.kind)))continue
 let col=C[r.co],p=r.xyz,ic=['Socket','Chip'].includes(r.kind)
 if(!ic&&p.length>=2){line(p[0],p.at(-1),'#244355',1.16);line(p[0],p.at(-1),col,.77)}
 out+='<g style="cursor:pointer" data-id="'+r.id+'">'
 p.forEach(([x,y],i)=>{dot(x,y,1.01,'#1e3c50');dot(x,y,.76,(ic&&i===0)?'#ff9a36':col);if(ic)txt(x,y,i+1,1.07,i?'#fff':'#102137')})
 if(ic)txt((p[0][0]+p[10][0])/2,(p[0][1]+p[10][1])/2,r.id,2)
 if(fg&&!ic)for(let i of p.length===1?[0]:[0,p.length-1]){let [x,y]=p[i];txt(x,y,i?'B':'A',1.17,['BK','BN','BU'].includes(r.co)?'white':'#152c35')}
 out+='</g>'
 }
 flat.innerHTML=out+'</svg>';all('[data-id]').forEach(m=>m.onclick=()=>{if(mode!==2)choose(m.dataset.id)})
}
function refresh(reset=false){
 if(!renderer&&(view==='exp'||view==='fit'))view='top'
 let two=['top','under'].includes(view);flat.style.display=two?'block':'none'
 if(renderer)renderer.domElement.style.display=two?'none':'block'
 $('scale').hidden=$('level').hidden=$('tags').hidden=two
 $('level').value=100*spread
 all('[data-v]').forEach(e=>{e.classList.toggle('active',e.dataset.v===view);if(e.dataset.v==='under')e.hidden=bench()})
 $('guide').textContent=two?(view==='under'?'Mirrored • keep the top edge up':'Component side • top edge up')+'   /   '+(focus?'A = start    B = end    •    '+focus:'Choose a row for exact endpoints'):'Drag to orbit  •  Scroll to zoom  •  Select a part to isolate it'
 if(two)map();else{display();if(reset)angle()}
}
function vset(v){
 if(v==='reset'){section=-1;focus=query='';panel();v='exp'}
 zoom=1;view=v;spread=v==='exp'?.88:0;refresh(true)
}
function change(m){
 mode=m;focus='';query='';section=-1;zoom=1;view=m===2?'top':'exp';spread=.88;
 all('[data-m]').forEach(x=>x.classList.toggle('active',+x.dataset.m===m))
 if(renderer)build();panel();refresh(true)
}
function choose(id){
 focus=focus===id?'':id
 if(focus&&section>=0&&find().g!==section)section=-1
 if(mode!==2&&focus&&['Back','Strap'].includes(find().kind)&&view==='top')view='under'
 panel();refresh();if(view==='exp'&&focus&&['Back','Strap'].includes(find().kind))angle('rear')
 else if(view==='exp'&&focus)angle()
}
const c=$('content')
function table(rs){return '<table>'+rs.map(r=>'<tr>'+r.map(v=>'<td>'+v+'</td>').join('')+'</tr>').join('')+'</table>'}
function plugs(){
 let p=d.pairs.find(r=>r.Plug===plug),ms=d.mates.filter(r=>r['Cavity ID'].startsWith(plug)),q=ms.find(r=>r['Cavity ID']===cavity)
 let mat=(k)=>'<div style="grid-template-columns:repeat('+ms.length/2+',1fr)">'+[...ms].sort((a,b)=>100*((a.Row==='Lower')-(b.Row==='Lower'))+a[k+' column from left']-b[k+' column from left']).map(m=>'<b class="'+(q===m?'lit':m.Bay==='OPEN'?'empty':'')+'">'+m['Cavity ID'].slice(-2)+'</b>').join('')+'</div>'
 c.innerHTML='<h1>Join the two assemblies</h1><p>Power off. Match the printed IDs, even when two plugs fit the same housing.</p><div class="nav">'+d.pairs.map(x=>'<button data-plug="'+x.Plug+'" class="'+(plug===x.Plug?'active':'')+'">'+x.Plug+'</button>').join('')+'</div><h2>'+p.Opening+'　/　'+p['Atlas group']+'</h2><small>Bay　 /　 Panel　 •　 key edges up</small><div class="faces">'+mat('Bay')+mat('Shell')+'</div><p class="muted">Look into the mating faces. Numbers are project labels. Gray cavities stay empty.</p><div class="note"><b>'+cavity+'　'+q.Function+'</b><p>'+q.Bay+' → '+q.Shell+'</p><div class="muted">'+(set().find(r=>r.id===cavity)?'Card lead highlighted in the map.':'This wire has no direct landing on card B.')+'</div></div>'+ms.map(r=>'<button class="item '+(q===r?'on':'')+'" data-cav="'+r['Cavity ID']+'"><i style="background:'+(C[r.Wire]||'#d0dada')+'"></i><span class="num">'+r['Cavity ID']+'</span><em>'+r.Shell+'</em></button>').join('')
 all('[data-plug]').forEach(x=>x.onclick=()=>{plug=x.dataset.plug;cavity=plug+'.01';plugs();refresh()})
 all('[data-cav]').forEach(x=>x.onclick=()=>{cavity=x.dataset.cav;plugs();refresh()})
}
function results(){
 const q=query.toLowerCase().trim(),rs=set().filter(r=>(section<0||section===r.g)&&(!q||[r.id,r.note,r.net,r.kind,r.a,r.b,...r.ps].join(' ').toLowerCase().includes(q))).sort((a,b)=>Number(b.id.toLowerCase()===q)-Number(a.id.toLowerCase()===q))
 $('list').innerHTML=rs.map(r=>'<button class="item '+(r.id===focus?'on':'')+'" data-pick="'+r.id+'"><i style="background:'+C[r.co]+'"></i><span class="num">'+r.id+'</span><em>'+r.a+' → '+r.b+'</em><small>'+(checked[mode+r.id]?'✓':r.g===7&&bench()?'REF':r.kind)+'</small></button>').join('')||'<p>No matches. Try another ID or choose All groups.</p>'
 all('[data-pick]').forEach(x=>x.onclick=()=>choose(x.dataset.pick))
}
function panel(){
 if(mode===2)return plugs()
 const p=plan(),h=section<0?null:p[section],r=find()
 let desc=bench()?'Optional USB test on four BB170 boards. 1.A07 means board U1, column A, row 07. The final group is a probe reference.':'The shop delivers card B installed and tested. Select an item to inspect its holes. The shop handles every permanent joint.'
 c.innerHTML='<h1>'+(bench()?'Solderless bench':'Prewired driver card')+'</h1><p class="muted">'+desc+'</p><div class="row"><button id="prev" aria-label="Previous group">‹</button><select aria-label="Group" id="group"><option value="-1">All groups</option>'+p.map((a,i)=>'<option value="'+i+'">'+(i+1)+'　'+a[0]+'</option>').join('')+'</select><button id="next" aria-label="Next group">›</button></div>'+
 '<div class="note">'+(r?'<small>'+(r.g+1)+'　/　'+p[r.g][0]+'</small><h2>'+r.id+'　'+r.a+' → '+r.b+'</h2><p>'+r.note+'</p>'+
 (r.kind==='Strap'?'<div class="num">'+r.ps.join(' • ')+'</div>':'')+
 (r.kind==='Tail'&&!bench()?'<p>Wire '+r.awg+' AWG　/　Jacket '+r.jacket+'　/　Label '+r.co+'</p>':'')+
 (r.kind==='Back'||r.kind==='Top'?'<p>26 AWG　/　Jacket '+r.jacket+'　/　Label '+r.co+'</p>':'')+
 '<div class="nav"><button id="clear">Show group</button><button id="pad">Find pads</button><button id="mark">'+(checked[mode+focus]?'✓ Checked':'Mark checked')+'</button></div>'+
 (r.pinlist?table(r.pinlist.map((x,i)=>[i+1,r.ps[i],x.Function,x.To])):'')
 :h?'<small>Group '+(section+1)+' of '+p.length+'</small><p>'+h[1]+'</p>':'<small>Explore the stack</small><p>'+(bench()?'U3 and U4 above U1 and U2. The chip notches face row 01. Click a wire or select its ID.':'U3 and U4 above U1 and U2. Use Underside to check the mirrored copper links. Select a group to see its tails.')+'</p>')+'</div><input id="query" type="search" placeholder="Search a pad, lead or component" aria-label="Find connections"><div id="list"></div><p class="muted">Checkmarks are local reminders. Use the CSV for your test record. Paths illustrate endpoints only.</p>'
 $('group').value=section;$('query').value=query
 function pick(i){section=i;focus=query='';panel();vset(i<0?'exp':!bench()&&[3,5,7,8,9,10].includes(i)?'under':'top')}
 $('group').onchange=e=>pick(+e.target.value);$('prev').onclick=()=>pick(section===-1?p.length-1:section-1);$('next').onclick=()=>pick(section===p.length-1?-1:section+1)
 if(r){$('clear').onclick=()=>{focus='';panel();refresh(true)};$('pad').onclick=()=>vset(['Back','Strap'].includes(r.kind)?'under':'top')
 $('mark').onclick=()=>{checked[mode+r.id]=!checked[mode+r.id];try{localStorage.setItem('p04driverA',JSON.stringify(checked))}catch{}panel()}}
 $('query').oninput=e=>{query=e.target.value;results()};results()
 $('content').parentElement.scrollTop=0
}
all('[data-m]').forEach(x=>x.onclick=()=>change(+x.dataset.m));all('[data-v]').forEach(x=>x.onclick=()=>vset(x.dataset.v))
$('level').oninput=e=>{spread=e.target.value/100;view=spread?'exp':'fit';refresh()}
function zm(k){if(['top','under'].includes(view)){zoom=Math.min(5,Math.max(1,zoom*k));map()}else{cam.zoom=Math.min(6,Math.max(.55,cam.zoom*k));cam.updateProjectionMatrix();render()}}
$('less').onclick=()=>zm(.8);$('more').onclick=()=>zm(1.25)
$('tags').onclick=()=>{labels=!labels;display()}
init();change(0)
window.workshop={change,choose,angle,vset,photo:function(m,z,g=-1,id='',side='exp',mag=1){change(m);section=g;focus=id;view=z?'exp':'fit';spread=z;labels=true;refresh(true);angle(side);cam.zoom=mag;cam.updateProjectionMatrix();render()}}

