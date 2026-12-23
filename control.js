(function(){
const names=["Crusher","Conveyor","Loading"],X=[90,300,510];
const box=document.createElement("section");box.className="panel";box.style.gridColumn="span 12";
box.innerHTML=`<h2>Dust hotspot map (simulated)</h2><svg viewBox="0 0 600 220" style="width:100%" role="img" aria-label="Factory floor dust map"><rect width="600" height="220" rx="10" fill="#dce8d5"/><defs>${X.map((x,i)=>`<radialGradient id="hg${i}"><stop offset="0" stop-opacity=".95"/><stop offset=".55" stop-opacity=".55"/><stop offset="1" stop-opacity="0"/></radialGradient>`).join("")}</defs>${X.map((x,i)=>`<circle cx="${x}" cy="105" r="125" fill="url(#hg${i})"/><text x="${x}" y="105" text-anchor="middle" font-size="18" font-weight="700" fill="#14201a">${names[i]}</text><text id="zv${i}" x="${x}" y="130" text-anchor="middle" font-size="16" fill="#14201a">—</text>`).join("")}</svg>
<div style="height:10px;background:linear-gradient(90deg,hsl(120,70%,45%),hsl(60,80%,48%),hsl(0,75%,50%))"></div><div style="display:flex;justify-content:space-between"><span>Low dust</span><span>High dust</span></div>
<p id="mistv">Waiting for dust readings</p><p id="dustmsg" role="status" style="font-weight:700"></p><h2>Boundary watch</h2><p id="edgev">—</p>`;
document.querySelector("main.grid").prepend(box);
const q=id=>box.querySelector("#"+id);let last=0,since=0;
const colour=v=>`hsl(${120-Math.max(0,Math.min(100,v))*1.2},75%,48%)`;
const say=(en,hi)=>q("dustmsg").innerHTML=en+'<br><span lang="hi">'+hi+'</span>';
X.forEach((x,i)=>q("hg"+i).querySelectorAll("stop").forEach(s=>s.setAttribute("stop-color","#9aa89e")));
window.onDust=d=>{if(!Array.isArray(d.dust))return;const now=Date.now(),worst=Math.max(...d.dust),w=names[d.dust.indexOf(worst)];last=now;
d.dust.forEach((v,i)=>{q("hg"+i).querySelectorAll("stop").forEach(s=>s.setAttribute("stop-color",colour(v)));q("zv"+i).textContent=v+" / 100"});
q("mistv").textContent=`Highest: ${w}. Water mist: ${d.manual?"OFF by hand":d.mist?"ON":"OFF"}. Fan: ${d.fan}%.`;
if(d.manual){since=0;say("Mist is switched off by hand.","पानी की फुहार हाथ से बंद की गई है।")}
else if(d.mist){since=since||now;
 if(now-since>15000&&worst>40)say(w+": dust has not come down. Tell the maintenance person.","धूल कम नहीं हुई। मेंटेनेंस वाले को बताएँ।");
 else say(w+": dust is high. Mist is on.","धूल ज़्यादा है। फुहार चालू है।")}
else if(since){since=0;say("Dust came down.","धूल कम हो गई।")}
else say(worst>=60?"Dust is high. Confirming.":"Dust is below the demo limit.",worst>=60?"धूल ज़्यादा है। पुष्टि हो रही है।":"धूल डेमो सीमा से नीचे है।");
const toHomes=d.wind>=45&&d.wind<=135;
q("edgev").textContent=`Boundary dust ${d.edge} / 100, wind blowing towards ${d.wind}°. `+(d.edge>=60&&toHomes?"Warning: dust may be drifting towards homes. घरों की ओर धूल जा सकती है।":"No drift warning.")};
setInterval(()=>{if(last&&Date.now()-last>10000){since=0;X.forEach((x,i)=>{q("hg"+i).querySelectorAll("stop").forEach(s=>s.setAttribute("stop-color","#9aa89e"));q("zv"+i).textContent="No data"});q("mistv").textContent="Mist and fan: unknown";q("edgev").textContent="Unknown";say("No new readings. Do not trust old values.","नई रीडिंग नहीं आ रही।")}},2000);
})();
