feedback(SELECTORS?'selector':'button',SELECTORS?'Reference/Selector viewer.html':'Reference/Button viewer.html',()=>{
 const named=single>=0?parts[single][1]:mode
 const details=[step>=0?'Step '+(step+1):'',named, SELECTORS?dials[j][idx]:['Off','Green','Yellow','Both lamps'][lights]].filter(Boolean).join(' · ')
 return {label:SELECTORS?(j?'JETT':'DELIVERY')+' selector':'Station key',details,
         state:{mode,step,single,phase,labels:+$('tags').checked,clicks,
                ...(SELECTORS?{j,idx}:{lights}),camera:pose(cam,orbit)}}
},args=>{
 if(SELECTORS)load(args.j==='1'?1:0)
 $('tags').checked=args.labels!=='0'
 stepTo(Math.trunc(bounded(args.step,-1,guide.length-1,-1)))
 mode=member(args.mode,Object.keys(views),'exploded')
 single=Math.trunc(bounded(args.single,-1,parts.length-1,-1))
 phase=bounded(args.phase,0,1,1)
 clicks=Math.trunc(bounded(args.clicks,0,99999,0))
 if(SELECTORS)idx=Math.trunc(bounded(args.idx,0,dials[j].length-1,0))
 else{$('count').textContent=clicks;illuminate(Math.trunc(bounded(args.lights,0,3,3)))}
 update()
 restorePose(args.camera,cam,orbit,draw)
})
