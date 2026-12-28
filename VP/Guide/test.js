const vm=require('vm'),assert=require('assert');
const script=require('fs').readFileSync('guide.html','utf8').split('<script>')[1].split('</script>')[0];
class Element{dataset={};insertBefore(n){this.children.push(n)}querySelector(){return null}prepend(n){this.children.unshift(n)}children=[];value='';append(...x){this.children.push(...x)}replaceChildren(){this.children=[]}scrollIntoView(){}}
const items={};const localStorage={setItem(k,v){items[k]=v},getItem(k){return items[k]||null}};
function openGuide(){
const e={};const get=k=>e[k]??=new Element;
vm.runInNewContext(script,{document:{querySelector:get,getElementById:get,createElement:()=>new Element},localStorage,scrollTo(){}});
return e}
let e=openGuide();assert.equal(e.tabs.children.length,17);
for(let t of e.tabs.children){t.onclick();assert(e.pages.children.length);for(let p of e.pages.children)for(let l of p.children)if(String(l.children[1]).startsWith('◆')){l.children[0].checked=true;l.children[0].onchange()}}
assert.equal(e.progress.value,8);e=openGuide();assert.equal(e.progress.value,8);
for(let word of ['路西欧','里世界之瞳','换盘','封印值']){e.input.value=word;e.input.oninput();assert(e.pages.children.length)}
console.log('17 tabs, 8 orbs, reload and search passed')
let ctx={document:{querySelector:()=>new Element,getElementById:()=>new Element,createElement:()=>new Element},localStorage,scrollTo(){}};
vm.runInNewContext(script,ctx);
const result=vm.runInNewContext(`[atlas.length,Object.keys(photos).length,Object.values(photos).flat().reduce((n,g)=>n+g[2].length,0),pathTo(11,25).join(','),Array.from({length:25},(_,i)=>pathTo(i+1,11).at(-1)).every(x=>x===11)]`,ctx);
console.log(result);assert.equal(result[0],30);assert.equal(result[3],'11,17,25');assert(result[4]);
for(const term of ['萨雷诺','雷札德','阿蒙蒂','水中神殿','旋转房','阿里安罗德']){e.input.value=term;e.input.oninput();assert(e.pages.children.length)}

assert(result[2]>150);
e.input.value='';e.tabs.children[0].onclick();assert.equal(e.pages.children.length,result[1]+1);
const urls=vm.runInNewContext("Object.values(photos).flat().flatMap(g=>g[2].map(i=>i[1]))",ctx);
assert.equal(new Set(urls).size,result[2]);assert(urls.every(u=>u.startsWith('originals/')&&require('fs').existsSync(u)));console.log('unique gallery images verified')
