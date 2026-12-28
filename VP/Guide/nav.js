function jumpPanel(){
 const p=el('pages'),items=[...p.children].filter(e=>e.className==='dungeon'||e.className==='battle');
 if(!items.length)return;
 const group=make('div','');group.className='quick';
 for(const node of items){
  const button=make('button',node.dataset.title);button.onclick=()=>node.scrollIntoView({block:'start'});group.append(button)
 }
 if(state.tab==='里世界'){
 const field=make('input',''),result=make('button','定位下一战');field.type='number';field.min=0;field.placeholder='入口 K 值';field.value=state.done.stageK??'';result.onclick=()=>{
 if(!/^\d+$/.test(field.value)){field.focus();return}
 const k=+field.value;state.done.stageK=k;save();items[Math.min(6,k)].scrollIntoView({block:'start'});
 if(k>=6)document.getElementById('phase'+(k<30?0:k<78?1:k<98?2:3)).scrollIntoView({block:'center'})
 };group.prepend(field,result)
 }
 p.prepend(group)
}
