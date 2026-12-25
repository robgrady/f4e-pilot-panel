// Share only validated model selections and numeric camera state. Never include file paths,
// draft text, arbitrary query strings or the user's acceptance checklist in a view link.
const project = 'https://github.com/robgrady/f4e-pilot-panel/issues'
const publicSite = 'https://robgrady.github.io/f4e-pilot-panel/'
const field = id => document.getElementById(id)
export const member = (v, choices, fallback) => choices.includes(v) ? v : fallback
export function bounded(s, lo, hi, fallback) {
    const x = Number(s)
    return s != null && Number.isFinite(x) && x >= lo && x <= hi ? x : fallback
}
export function pose(camera, controls) {
    if (!camera || !controls) return ''
    return [...camera.position.toArray(), ...controls.target.toArray(), camera.zoom]
        .map(v=>Number(v.toFixed(4))).join(',')
}
export function restorePose(raw, camera, controls, render) {
    if (!raw || !camera || !controls) return
    const a = raw.split(',').map(Number)
    if (a.length !== 7 || a.some(x=>!Number.isFinite(x) || Math.abs(x)>10000)) return
    if (a[6]<0.1 || a[6]>20 || Math.hypot(...a.slice(0,3).map((x,i)=>x-a[i+3]))<1) return
    camera.position.fromArray(a)
    controls.target.fromArray(a,3)
    camera.zoom = a[6]
    camera.updateProjectionMatrix()
    controls.update()
    render()
}
export function feedback(type, page, snapshot, restore) {
    const head = document.querySelector('header')
    head.classList.add('review-'+type)
    const give = document.createElement('button')
    give.type='button'
    give.id='give'
    give.innerHTML='<svg width="17" height="17" viewBox="0 0 20 20" fill="none" aria-hidden="true"><path d="M2 3h16v11H9l-5 4v-4H2zM6 7h8M6 10h5" stroke="currentColor" stroke-width="1.7" stroke-linejoin="round"/></svg>Give feedback'
    if(type==='downloads') head.querySelector('nav').append(give)
    else if(type==='driver') head.append(give)
    else head.firstElementChild.after(give)
    document.body.insertAdjacentHTML('beforeend', `
    <dialog id="feedback" aria-labelledby="feedTitle" aria-describedby="attached reviewInfo">
      <div class="fb-bar">F-4E &nbsp; / &nbsp; P04 <button id="close" aria-label="Close feedback">×</button></div>
      <h2 id="feedTitle">What would you change?</h2>
      <p id="attached"></p>
      <div class="fb-bar"><label for="note">Your feedback</label><span id="count"></span></div>
      <textarea rows="5" id="note" maxlength="500" placeholder="Tell Rob what you noticed and what would work better." autofocus></textarea>
      <p id="reviewInfo">Your draft includes a link to this view. GitHub issues are public and require sign-in. Email goes directly to Rob. Review your draft before posting or sending.</p>
      <div class="fb-routes"><a id="issue" target="_blank" rel="noopener noreferrer">Continue on GitHub ↗</a><a id="email">Open email draft</a></div>
      <p id="hint" role="status" aria-live="polite"></p>
      <div class="fb-bar fb-more"><button id="copyNote">Copy feedback</button><button id="copyView">Copy view link</button><a id="existing" href="${project}" target="_blank" rel="noopener noreferrer">Existing issues ↗</a></div>
    </dialog>`)
    const dialog=field('feedback'), note=field('note'), hint=field('hint')
    let current, body, link
    function update() {
        field('count').textContent=note.value.length+' / 500'
        const title='F-4E P04 · '+current.label
        body=[note.value.trim() || 'What would you change?', title+'\n'+current.details, link].join('\n\n')
        const issue=new URL(project+'/new')
        issue.searchParams.set('title',title)
        issue.searchParams.set('body',body)
        field('issue').href=issue.href
        const enc=x=>encodeURIComponent(x.toWellFormed?.() ?? x).replaceAll('%0A','%0D%0A')
        const mail='mailto:rob@robgrady.com?subject='+enc(title)+'&body='+enc(body)
        field('email').href=mail
        hint.textContent=Math.max(mail.length,issue.href.length)>1950 ? 'Long draft. Copy feedback first in case your app shortens it.' : ''
    }
    async function copy(value, label) {
        try {
            await navigator.clipboard.writeText(value)
            hint.textContent=label+' copied.'
        } catch {
            window.prompt('Select and copy this text',value)
        }
    }
    give.onclick=()=>{
        current=snapshot()
        const url=new URL(page,publicSite)
        if(current.state) url.hash=new URLSearchParams({v:1,...current.state}).toString()
        link=url.href
        field('attached').textContent=current.label+' · '+current.details
        update()
        dialog.showModal()
    }
    note.oninput=update
    field('close').onclick=()=>dialog.close()
    field('copyNote').onclick=()=>copy(body,'Feedback and view link')
    field('copyView').onclick=()=>copy(link,'View link')
    function readLink() {
        if(!restore || location.hash.length>1200) return
        const args=new URLSearchParams(location.hash.slice(1))
        if(args.get('v')==='1')restore(Object.fromEntries(args))
    }
    // Let the initial resize observer fit the canvas before restoring the saved camera.
    requestAnimationFrame(()=>requestAnimationFrame(readLink))
    window.addEventListener('hashchange',readLink)
}
