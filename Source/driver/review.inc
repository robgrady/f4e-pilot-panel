feedback('driver','Driver viewer.html',()=>{
 const part=find()
 const desc=mode===2?cavity:part?part.id+' · '+part.a+' to '+part.b:section>=0?plan()[section][0]:'All groups'
 return {label:['LED driver','Plug-in test','Panel connectors'][mode],
         details:desc+' · '+({exp:'Exploded',fit:'Assembled',under:'Underside',top:'Top map'})[view],
         state:{mode,view,labels:+labels,spread,zoom,...(mode===2?{cavity}:{section,focus}),
            ...(flat.style.display==='block'?{x:flat.scrollLeft/flat.scrollWidth,y:flat.scrollTop/flat.scrollHeight}:{camera:pose(cam,orbit)})}}
},args=>{
 change(Math.trunc(bounded(args.mode,0,2,0)))
 if(mode===2){
    cavity=d.mates.find(r=>r['Cavity ID']===args.cavity)?.['Cavity ID']||'J09.01'
    plug=cavity.split('.')[0]
 }else{
    section=Math.trunc(bounded(args.section,-1,plan().length-1,-1))
    focus=set().find(r=>r.id===args.focus&&(section===-1||r.g===section))?.id||''
 }
 labels=args.labels!=='0'
 zoom=bounded(args.zoom,1,5,1)
 spread=bounded(args.spread,0,1,.88)
 view=member(args.view,bench()?['top','exp','fit']:['top','under','exp','fit'],'exp')
 panel();refresh(true)
 if(flat.style.display==='block'){
    flat.scrollLeft=bounded(args.x,0,1,0)*flat.scrollWidth
    flat.scrollTop=bounded(args.y,0,1,0)*flat.scrollHeight
 }else restorePose(args.camera,cam,orbit,render)
})
