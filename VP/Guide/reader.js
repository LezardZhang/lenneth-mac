const totalImages=new Set([...Object.values(photos).flat().flatMap(g=>g[2]),...Object.values(book).flatMap(b=>b[2])].map(x=>x[1])).size;
function leaf(parent,id,expanded=false,term=''){
 let [title,html,items]=book[id],d=make('details','');d.className='book';
 let sum=make('summary','全书 · '+title+(items.length?'　'+items.length+' 图':''));d.append(sum);
 let ready=false;
 function fill(){
 if(ready)return;ready=true;
 const content=make('article','');content.innerHTML=id==216?html.replace(/[┍┑┕┙━┏┓┗┛]/g,'').replace(/︱\s*︱/g,'<br>').replace(/︱/g,''):html;d.append(content);
 for(const button of content.querySelectorAll('.leaf')){
 let index=+button.dataset.idx,[title,url]=items[index],pic=make('img','');
 pic.alt=title;pic.loading='lazy';pic.src=url;button.append(frame(pic,url));button.onclick=()=>zoomShot(items,index)
 }
 for(const t of content.querySelectorAll('table')){
 let div=make('div','');div.className='tablePan';t.replaceWith(div);div.append(t)
 }
 if(term){const walker=document.createTreeWalker(content,NodeFilter.SHOW_TEXT);let nodes=[],n;
 while(n=walker.nextNode())if(n.data.toLowerCase().includes(term))nodes.push(n);
 for(const node of nodes){let ix=node.data.toLowerCase().indexOf(term);const a=node.splitText(ix);a.splitText(term.length);const mark=make('mark',a.data);a.replaceWith(mark)}
 const first=content.querySelector('mark');if(first)first.scrollIntoView({block:'center'})}
 }
 d.ontoggle=()=>{if(d.open)fill()};parent.append(d);if(expanded)d.open=true
}
function additions(term){
 const p=el('pages');
 if(!term&&state.tab==='攻略全书'){
 p.append(make('h2','北欧女神攻略全书 · V4.0'),make('p','一代精选原文与原图。图号随原书，点图放大。宽表可左右滚动。原文中的链接、旧程序与脚本未启用。'));
 }
 for(const id of contents)if(term?(book[id][0]+book[id][1].replace(/<[^>]*>/g,'')).toLowerCase().includes(term):state.tab==='攻略全书')leaf(p,id,false,term);
 if(!term&&/^第[1-8]章$/.test(state.tab))leaf(p,[0,167,172,179,184,189,193,197,202][+state.tab[1]]);
 if(!term&&state.tab==='终局')leaf(p,209);
 if(!term&&state.tab==='红莲迷宫')leaf(p,211);
 if(!term&&state.tab==='里世界'){for(const id of [216,215,214,156])leaf(p,id)}
 fights.forEach(([t,def,party,flow,body],i)=>{
 if(term?!('里世界昂翼天使'+fights[i].join('')).toLowerCase().includes(term):state.tab!=='里世界')return;
 const [hp,rdm,rst,prize]=prizes[i];let sec=make('section','');sec.className='battle';sec.dataset.title='K'+i+' '+t;sec.innerHTML='<small>里世界　K = '+i+'　／　'+def+'</small><h2>第'+(i+1)+'战 · '+t+'</h2><div class="metrics"><b>'+hp+' 万 HP</b><span>物防 '+rdm+'</span><span>魔防 '+rst+'</span></div><p>一口气奖励　'+prize+'</p><p>'+party+'</p><div class="flow">'+flow.split(' → ').map((x,n)=>'<span>'+(n+1)+'　'+x+'</span>').join('')+'</div><p>'+body+'</p>';
 const link=make('a','查看实战录像 ↗');link.href='https://www.bilibili.com/video/'+({2:'BV1aP4y157po',3:'BV1U44y1e769',4:'BV1qU4y1M7YT'}[i]||'BV1NeaceHEbH')+'/';if(i<5)sec.append(link);
 const check=make('label',''),box=make('input','');box.type='checkbox';box.checked=!!state.done['fight'+i];box.onchange=()=>{state.done['fight'+i]=box.checked;save()};check.append(box,'已达成一口气击破');sec.append(check);p.append(sec)
 });
 if(!term&&state.tab==='里世界'){let s=make('section','');s.className='battle';s.dataset.title='多天使阶段';s.append(make('h2','第七战以后 · 多天使'),make('p','每次先看入口 K，按全书阶段表查本轮人数和大魔法属性。出现多名天使后，优先减少敌方行动人数。进入真女王乱舞阶段前，检查勇气、自动使用物品和复活道具。'));later.forEach(([k,count,tip],i)=>{let head=make('h3',k+'　'+count);head.id='phase'+i;s.append(head,make('p',tip))});leaf(s,215);gallery(s,'angel');let a=make('a','天幻 · 六关打法原帖 ↗');a.href='https://www.ffsky.com/article/bc5739_a8237.aspx';s.append(a);p.append(s)}
}
