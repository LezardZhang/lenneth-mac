const sourceRA='https://github.com/RetroAchievements/guides/wiki/Valkyrie-Profile-(Playstation)',sourceK='https://kiyukou.com/valkyrie-profile-lenneth';
const photos=PHOTO_DATA;
function zoomShot(src,caption){
 const view=make('dialog','');view.className='viewer';
 const tools=make('div',''),canvas=make('div',''),img=make('img','');
 let scale=1;img.src=src;img.alt=caption;canvas.className='scrollpic';canvas.append(img);
 function scaleTo(n){scale=Math.min(5,Math.max(1,n));img.style.width=(100*scale)+'%'}
 for(const [label,action] of [['－',()=>scaleTo(scale-.5)],['＋',()=>scaleTo(scale+.5)],['适应宽度',()=>scaleTo(1)],['关闭',()=>view.close()]]){
 const b=make('button',label);b.onclick=action;tools.append(b)}
 img.onclick=()=>scaleTo(scale===1?2:1);view.onclose=()=>view.remove();
 view.append(tools,canvas,make('p',caption));document.body.append(view);view.showModal()
}
function gallery(box,key){
 for(const [title,origin,items] of photos[key]||[]){
 const wrap=make('div','');wrap.className='gallery';
 wrap.append(make('h3',title));
 const source=make('a',origin==='ra'?'RetroAchievements · PS 原攻略 ↗':'キユコブ · 原攻略 ↗');
 source.href=origin==='ra'?sourceRA:sourceK;
 wrap.append(source);
 for(const [i,[caption,url]] of items.entries()){
 const row=make('figure',''),pic=make('img',''),button=make('button',''),info=make('figcaption','');
 button.className='photo';info.append(make('b',String(i+1).padStart(2,'0')+'　'),caption);
 pic.alt=caption;pic.loading='lazy';pic.decoding='async';
 let fallback=make('a','图片暂时无法显示，打开原攻略 ↗');fallback.href=source.href;fallback.hidden=true;
 pic.onerror=()=>{button.hidden=true;fallback.hidden=false};
 pic.src=url;button.title='点击放大';button.onclick=()=>zoomShot(url,caption);button.append(pic);row.append(info,button,fallback);wrap.append(row)}
 box.append(wrap)
 }}
