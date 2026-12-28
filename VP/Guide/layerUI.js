function frame(pic,url){
 const data=layers[url];if(!data)return pic;
 const [w,h,spots]=data,wrap=make('span','');wrap.className='translated';
 wrap.innerHTML='<svg aria-label="中文地名" viewBox="0 0 '+w+' '+h+'">'+spots.map(([x,y,b,t,d=w===420?12:24,type])=>{
 const size=Math.min(d*.79,b/(t.length+.28));
 return '<rect x="'+(x-b/2)+'" y="'+(y-d/2)+'" width="'+b+'" height="'+d+'" rx="2" fill="'+(type?'#154667':w===420?'#782d2a':'#163a49')+'"/><text x="'+x+'" y="'+(y+.35*size)+'" text-anchor="middle" font-size="'+size+'" fill="white">'+t+'</text>'
 }).join('')+'</svg>';wrap.append(pic);return wrap
}
