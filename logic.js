function risk(M,x){const f=[...x,x[3]*x[2]*0.10472,x[1]-x[0]].map(Math.fround);
return M.trees.reduce((s,t)=>{let n=t[0];while(n[2]!==-1)n=t[f[n[0]]<=n[1]?n[2]:n[3]];return s+n[4]},0)/M.trees.length}
function filterState(dp,flow){const S=(name,urgency,why)=>({name,urgency,why});
if(dp<0||dp>4||flow<=0)return S("Sensor fault",4,"Reading is outside the valid range.");
const R=dp/(flow/100)**2;const why=`Resistance is ${R.toFixed(2)}× the assumed clean value.`;
if(flow<70&&R<1.5)return S("Low airflow",3,"Airflow fell without a matching rise in resistance. Check fan and duct.");
if(R<0.6)return S("Possible leak",3,why);if(R>2)return S("Clogged",3,why);if(R>1.35)return S("Clogging",2,why);return S("Normal",0,why)}
const co2=(diesel,kwh)=>diesel*2.68+kwh*0.71;
function actions(s,r,th){const A=[],add=(u,d,why,cost,gain)=>A.push({u,do:d,why,cost,gain});
const F={"Sensor fault":["Check sensor wiring and tubing","low","trustworthy readings"],"Low airflow":["Inspect fan, belt and duct","medium","restored dust capture"],"Possible leak":["Inspect bags and seals","medium","less dust escaping"],"Clogged":["Check cleaning system, then assess replacement","medium to high","restored airflow"],"Clogging":["Inspect the filter cleaning system","low","delayed replacement"]}[s.name];
if(F)add(s.urgency,F[0],s.why,F[1],F[2]);
if(r>=th)add(r>0.6?3.5:2.5,"Inspect the machine",`Model failure risk is ${(r*100).toFixed(0)}%.`,"medium","avoided breakdown");
if(!A.length)add(0,"Keep monitoring","No rule or model threshold is triggered.","none","none");
return A.sort((a,b)=>b.u-a.u)}
if(typeof module!=="undefined")module.exports={risk,filterState,co2,actions};
