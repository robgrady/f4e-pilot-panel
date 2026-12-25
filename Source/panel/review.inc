feedback('panel','Panel viewer.html',()=>{
 const desc=tab==='wires' ? [zone,wire,side].filter(Boolean).join(' / ') :
            tab==='build' ? 'Step '+(step+1)+' · '+steps[step][1] : plans[mode].title
 return {label:'Pilot panel',details:desc+($('spread').disabled?'':' · '+Math.round(phase*100)+'% separated'),
         state:{tab,mode,phase,labels:+$('labels').checked,
              ...(tab==='build'?{step}:{}),...(tab==='wires'?{zone,wire,side}:{}),
              camera:pose(cam,orbit)}}
},args=>{
 $('labels').checked=args.labels!=='0'
 const m=member(args.mode,Object.keys(plans),'explode')
 if(args.tab==='wires'){
    const z=member(args.zone,['All','Bay','Card','Shell','W1','W2','W3','W4'],'All')
    wiring(z)
    wire=w.rows.find(r=>r.id===args.wire&&(z==='All'||r.zone===z))?.id||''
    side=member(args.side,['through','shell','bay'],'bay')
    if(wire){query=wire.toLowerCase();$('find').value=wire}
    results()
 }else if(args.tab==='build'){
    const n=Math.trunc(bounded(args.step,0,steps.length-1,0))
    walkthrough(n)
    if(m!==mode&&($('other')||$('lower')))($('other')||$('lower')).click()
 }else{
    assembly(member(m,[...Object.keys(info),...quick.map(r=>r[0]),'front','all','explode','rear','bay'],'explode'))
 }
 if(tab!=='wires') show(mode,bounded(args.phase,0,1,phase))
 restorePose(args.camera,cam,orbit,render)
})
