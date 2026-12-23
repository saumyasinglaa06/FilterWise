const a=require("assert"),L=require("./logic.js"),M=require("./model.json");
[[1,100,"Normal"],[1.3,90,"Clogging"],[2.6,65,"Clogged"],[.35,108,"Possible leak"],[.3,50,"Low airflow"],[-1,0,"Sensor fault"]].forEach(([d,f,n])=>a.equal(L.filterState(d,f).name,n));
a.ok(Math.abs(L.co2(10,100)-97.8)<1e-9);
console.log("Tests passed. Example risks:",L.risk(M,[300,310,1500,40,100]),L.risk(M,[302,310,1300,65,220]));
