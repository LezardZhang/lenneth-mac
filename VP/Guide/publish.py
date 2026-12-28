from pathlib import Path
s=Path('guide.base').read_text()
def fix(a,b):
 global s
 assert a in s,a
 s=s.replace(a,b)
def get(p):return Path(p+'.js').read_text()+'\n'
fix('function zoomShot',get('store')+get('layerUI')+'''for(const [k,v] of Object.entries(extra))photos[k]=[...v,...(photos[k]||[])];
function zoomShot''')
fix('canvas.append(img);','let panel;')
fix('img.style.width=Math.floor','panel.style.width=Math.floor')
fix("img.alt=text;img.onload","img.alt=text;img.style.width='';panel=frame(img,src);canvas.replaceChildren(panel);img.onload")
fix('button.append(pic)','button.append(frame(pic,url))')
fix('wrap.append(source);',"""if(origin.startsWith('https:')){const vid=origin.includes('youtube');source.href=origin;source.textContent=vid?'视频来源 ↗':'たんぶらぁ · 移植版原文 ↗';wrap.children[1].textContent=vid?'　视频封面':'　PS4 / PS5 移植版截图'}wrap.append(source);""")
fix('const el=id=>',get('chapters')+'const el=id=>')
fix("['原图集',...chapters","['原图集','攻略全书',...chapters")
fix('function draw(){',get('reader')+'function draw(){')
fix("if(!el('pages').children.length)","additions(term);if(!el('pages').children.length)")
fix('gallery(box,key);','''if(bookKey[key])leaf(box,bookKey[key]);
 const reminder={'2h1':'进首领房后举壶接住多次落火，首领才会出现。','202':'回到现在，击碎存档点上方的玻璃，穿过隐藏房间找首领。','203':'再入雾区走 下 → 左 → 下 → 左。','1h1':'全书与青珠采用不同编号。青珠⑤箱是宝珠。','1h3':'楼梯状缺口向下跳，支室㉒箱收宝珠。','2h3':'②和⑭各一颗红莲宝珠。首领 13 万 HP，弱圣。','109':'和魔法师的灵魂交谈两次，再检查首领是否出现。','111':'A 线在这次进塔击败雷扎德，切勿先出塔。','s03':'本层守关加百列 80 万 HP，先带齐生存技能。'};
 if(reminder[key])box.append(make('p','易漏　'+reminder[key]));
 ''')
fix('box.append(detail);','box.append(detail);gallery(box,key);')
fix('link.href=href','link.href=key==="cave"?"https://www.seiju.info/vp/world.html":href')
fix('攻略44 张原图已内置','《攻略全书》一代图文已内置')
fix('20 张 PS 游戏截图 · 24 张攻略配图。',"""全手册共 '+totalImages+' 个本地图像文件，含全书插图、移植版截图和视频封面。全书插图见「攻略全书」。""")
fix(":'第8章　巨人宫殿'",":key==='angel'?'里世界 · 录像':'第8章　巨人宫殿'")
fix('原图由 RetroAchievements 和 キユコブ 提供','图文来源包括自备《北欧女神攻略全书 V4.0》、RetroAchievements、キユコブ、たんぶらぁ与各视频作者')
fix('天幻追加战另见下方','天幻追加战另见里世界页')
fix('</style>',""" nav{z-index:8}.book article p,.book article li{color:#263344}.book article td:first-child{min-width:6em}.metrics{display:flex;gap:12px;flex-wrap:wrap;color:#c2e2ea}.metrics span,.metrics b{background:#223747;border-radius:5px;padding:3px 8px} .translated{display:block;position:relative;width:100%;margin:auto;flex:none}.translated svg{position:absolute;inset:0;max-height:none;width:100%;height:100%;pointer-events:none;z-index:1}.translated img,.photo .translated img,.scrollpic .translated img{display:block;width:100%;max-height:none;height:auto}.book article{background:#f7f4eb;color:#263344;padding:12px;border-radius:6px;margin-top:12px;overflow-wrap:anywhere}.book article b,.book article h2{color:#724517}.book td,.book th{border:1px solid #bbc7c7;padding:5px;min-width:3.5em}.book table{border-collapse:collapse;width:100%;white-space:normal}.book td p{margin:1px}.book h1,.book h2{font-size:18px}.tablePan{overflow:auto;max-width:100%}.leaf{display:block;min-width:min(65vw,340px);max-width:100%;margin:5px auto;background:white;border:none;padding:0;cursor:zoom-in}.leaf img{display:block;width:100%;height:auto}.scrollpic img[src*="v4-"]{background:white}.flow{display:grid;gap:5px}.flow span{padding:5px 10px;background:#1b3c49;border-left:3px solid #78c3c3}.book summary{cursor:pointer}.book summary:hover{color:white}details{scroll-margin-top:180px}#tabs{overflow:auto;max-height:125px}section{scroll-margin-top:198px}
</style>""")
fix("11:' 宝珠'","1:' 天空之瞳',8:' 妖剑',11:' 宝珠',13:' 魔枪',14:' 闪弓',21:' 魔杖'")
fix('第一场几乎打不出伤害','第一场几乎打不出伤害')
fix('上方计算器','上方计算器')
fix('宝箱随机出现','宝箱随机出现')
fix('查看原攻略　·　','青珠日文原文　·　')
fix('if(term?!(item','if(term?!(item') if False else None
fix("box.className='dungeon';","box.className='dungeon';box.dataset.title=name;")
fix('function draw(){',get('nav')+'function draw(){')
fix("additions(term);","additions(term);if(!term)jumpPanel();")
fix('nav{z-index:8}', 'nav{z-index:8}.quick{display:flex;gap:6px;flex-wrap:wrap;padding-top:14px}.quick button,.quick input{font-size:14px;padding:4px 8px}.quick input{width:108px}.quick button{color:#98d9dd}.quick button:hover{color:#10202d}.book article td p{line-height:1.55}.book article td:has(.leaf){min-width:240px}.book article td:has(.leaf) .leaf{min-width:0;width:100%}.book article td:has(.leaf:only-child){min-width:300px}.book article td:has(.leaf) img{max-height:none}.book article td:has(.leaf) .leaf:has(img[src*="v4-219"]){width:30px}.book article td:has(img[src*="v4-219"]){min-width:50px}.flow span:first-child{color:#b2ece6}')
fix('出现率约一成','全书记为 1/4，青珠估计约一成，按随机掉落准备')
fix('出现率约 3%','全书记为 1/16，青珠估计约 3%')
fix("if(term?('巨人宫殿", "if(term?('巨人宫殿")
fix("const [title", "const [title") if False else None
s=s[:s.index(' function show(i)')]+get('viewer')+s[s.index(' const actions='):]
fix("const tools=make('div',''),canvas=make('div',''),img=make('img',''),caption=make('p','');","const tools=make('div',''),canvas=make('div',''),caption=make('p','');let img=make('img','');")
fix('tools.append(switchLayer);','')
fix('const onsize=()=>resize(scale);','tools.append(switchLayer);const onsize=()=>resize(scale);')
fix('</style>',""".baseOnly svg{display:none}.scrollpic[aria-busy=true]{justify-content:center;align-items:center} .translated{isolation:isolate} @media(max-height:540px){#tabs{max-height:63px}.scrollpic{height:44vh}.viewer p{font-size:12px}nav{padding-top:4px}section,details{scroll-margin-top:128px}}@media(max-width:420px){main,header{padding-left:12px;padding-right:12px}.viewer button{font-size:12px;padding:3px 6px}details{padding:8px}.book article{padding:6px}.leaf{min-width:0;width:100%}}
</style>""")
Path('guide.html').write_text(s)
