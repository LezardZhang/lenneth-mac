 let revision=0;
 const switchLayer=make('button','中文标注');
 let translated=true;
 function updateLayer(){
  switchLayer.hidden=panel===img;
  switchLayer.textContent=translated?'看原图':'中文标注';
  panel.classList.toggle('baseOnly',!translated);
 }
 switchLayer.onclick=()=>{translated=!translated;updateLayer()};tools.append(switchLayer);
 function show(i){
  const id=++revision;index=(i+items.length)%items.length;
  const [text,src]=items[index];
  caption.textContent=(index+1)+' / '+items.length+'　'+text;
  canvas.setAttribute('aria-busy','true');canvas.textContent='载入图片…';
  const fresh=make('img','');fresh.alt=text;fresh.decoding='sync';fresh.src=src;
  fresh.decode().then(()=>{
   if(id!==revision||!view.open)return;
   img=fresh;img.onclick=()=>resize(scale===1?2:1);
   panel=frame(img,src);updateLayer();canvas.replaceChildren(panel);
   canvas.setAttribute('aria-busy','false');resize(1);
  }).catch(()=>{if(id===revision){canvas.textContent='图片读取失败，试试切换到上一张后返回。';canvas.setAttribute('aria-busy','false')}})
 }
