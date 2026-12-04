
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

const char* ssid = "Digital-Reef";
const char* password = "reef12345";

ESP8266WebServer server(80);

const char AQUARIUM[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width,initial-scale=1,maximum-scale=1,user-scalable=no">
<title>Digital Reef Aquarium</title>
<style>
*{box-sizing:border-box}
html,body{margin:0;width:100%;height:100%;overflow:hidden;background:#001b32;font-family:Arial;color:white}
canvas{display:block;width:100%;height:100%;position:absolute;inset:0}
#top{position:absolute;top:12px;left:12px;right:12px;display:flex;justify-content:space-between;align-items:center;pointer-events:none}
h2{font-size:18px;margin:0;text-shadow:0 2px 5px #001}
#count{font-size:13px;background:#001b32aa;padding:8px 12px;border-radius:20px}
#controls{position:absolute;bottom:18px;left:0;right:0;display:flex;justify-content:center;gap:8px;flex-wrap:wrap;padding:0 8px}
button{border:1px solid #ffffff55;background:#063c58dd;color:white;padding:11px 14px;border-radius:22px;font-size:13px}
button:active{background:#1683a5}
#hint{position:absolute;bottom:76px;text-align:center;width:100%;font-size:11px;color:#d0efff99;pointer-events:none}
</style>
</head>
<body>
<canvas id="reef"></canvas>
<div id="top"><h2>🐠 Digital Reef</h2><div id="count">Fish: 6</div></div>
<div id="hint">Tap the water to feed your fish</div>
<div id="controls">
<button onclick="feed()">🍤 Feed</button>
<button onclick="addFish()">＋ Add fish</button>
<button onclick="toggleNight()">☾ Day / Night</button>
<button onclick="resetTank()">↻ Reset</button>
</div>
<script>
const canvas=document.getElementById("reef");
const ctx=canvas.getContext("2d");
let W,H,scale;
function resize(){
  W=canvas.width=innerWidth*devicePixelRatio;
  H=canvas.height=innerHeight*devicePixelRatio;
  scale=devicePixelRatio;
  ctx.setTransform(scale,0,0,scale,0,0);
  W=innerWidth;H=innerHeight;
}
addEventListener("resize",resize);resize();

const species=[
 {name:"Clownfish",color:"#ff8135",stripe:true},
 {name:"Blue tang",color:"#168de0",stripe:true},
 {name:"Yellow tang",color:"#f4d72e"},
 {name:"Royal gramma",color:"#a45bd8"},
 {name:"Anthias",color:"#fa8baf"},
 {name:"Damselfish",color:"#36b8ca"}
];
const defaults=[0,1,2,3,4,5];
let fish=[];
let food=[];
let bubbles=[];
let night=localStorage.getItem("reefNight")==="true";

function makeFish(type){
 return {type,x:Math.random()*W,y:H*.3+Math.random()*H*.48,
 speed:.35+Math.random()*.65,size:14+Math.random()*12,
 direction:Math.random()<.5?1:-1,phase:Math.random()*6.28};
}
function save(){
 localStorage.setItem("reefFish",JSON.stringify(fish.map(f=>f.type)));
 localStorage.setItem("reefNight",night);
}
function load(){
 try{
  let saved=JSON.parse(localStorage.getItem("reefFish"));
  fish=(Array.isArray(saved)&&saved.length?saved:defaults).map(makeFish);
 }catch(e){fish=defaults.map(makeFish)}
}
load();
function updateCount(){document.getElementById("count").textContent="Fish: "+fish.length}
updateCount();

function feed(){
 for(let i=0;i<18;i++)food.push({x:W*.25+Math.random()*W*.5,y:30+Math.random()*45,life:500});
}
function addFish(){
 if(fish.length>=20){alert("Your reef is full!");return}
 fish.push(makeFish(Math.floor(Math.random()*species.length)));
 save();updateCount();
}
function resetTank(){
 if(!confirm("Reset your aquarium?"))return;
 fish=defaults.map(makeFish);food=[];night=false;save();updateCount();
}
function toggleNight(){night=!night;save()}
canvas.addEventListener("pointerdown",e=>{
 for(let i=0;i<8;i++)food.push({x:e.clientX+(Math.random()-.5)*35,y:e.clientY+(Math.random()-.5)*25,life:500});
});

function drawBackground(t){
 let g=ctx.createLinearGradient(0,0,0,H);
 if(night){g.addColorStop(0,"#020b26");g.addColorStop(1,"#092e48")}
 else{g.addColorStop(0,"#087eaa");g.addColorStop(.55,"#075273");g.addColorStop(1,"#001b35")}
 ctx.fillStyle=g;ctx.fillRect(0,0,W,H);
 if(!night){
  ctx.save();ctx.globalAlpha=.12;ctx.fillStyle="#b9f6ff";
  for(let i=0;i<7;i++){
   let x=(i*W/5+t*.012)% (W+200)-100;
   ctx.beginPath();ctx.moveTo(x,0);ctx.lineTo(x+35,0);ctx.lineTo(x+180,H*.72);ctx.lineTo(x+90,H*.72);ctx.fill();
  }ctx.restore();
 }
 // distant reef silhouette
 ctx.fillStyle="#063b45";
 ctx.beginPath();ctx.moveTo(0,H);
 ctx.lineTo(0,H*.83);
 for(let x=0;x<=W+20;x+=20)ctx.lineTo(x,H*.84+Math.sin(x*.018)*15+Math.sin(x*.043)*8);
 ctx.lineTo(W,H);ctx.fill();
}

function drawCoral(x,y,s,color,t){
 ctx.save();ctx.translate(x,y);ctx.scale(s,s);
 ctx.strokeStyle=color;ctx.lineWidth=7;ctx.lineCap="round";
 ctx.beginPath();ctx.moveTo(0,0);ctx.lineTo(0,-45);
 ctx.moveTo(0,-20);ctx.lineTo(-17,-39);ctx.lineTo(-19,-52);
 ctx.moveTo(0,-29);ctx.lineTo(18,-45);ctx.lineTo(21,-58);
 ctx.moveTo(-17,-39);ctx.lineTo(-29,-42);
 ctx.moveTo(18,-45);ctx.lineTo(31,-48);
 ctx.stroke();
 ctx.restore();
}
function drawReef(t){
 drawCoral(W*.08,H*.91,1.3,"#e87565",t);
 drawCoral(W*.19,H*.94,1.0,"#b65e9a",t);
 drawCoral(W*.82,H*.93,1.4,"#e5a04b",t);
 drawCoral(W*.94,H*.91,1.1,"#d66c83",t);
 // sea plants
 for(let i=0;i<12;i++){
  let x=(i*W/11)+Math.sin(t*.001+i)*8;
  ctx.strokeStyle=i%2?"#299b75":"#50b58a";ctx.lineWidth=4;
  ctx.beginPath();ctx.moveTo(x,H);ctx.quadraticCurveTo(x-15,H-35,x+Math.sin(t*.001+i)*15,H-85-(i%3)*15);ctx.stroke();
 }
}

function drawFish(f,t){
 let sp=species[f.type];
 let bob=Math.sin(t*.002+f.phase)*5;
 ctx.save();ctx.translate(f.x,f.y+bob);
 ctx.scale(f.direction*f.size/22,f.size/22);
 // tail
 ctx.fillStyle=sp.color;ctx.beginPath();ctx.moveTo(-18,0);ctx.lineTo(-31,-12);ctx.lineTo(-29,12);ctx.closePath();ctx.fill();
 // body
 ctx.beginPath();ctx.ellipse(0,0,21,12,0,0,Math.PI*2);ctx.fillStyle=sp.color;ctx.fill();
 // top fin
 ctx.beginPath();ctx.moveTo(-7,-9);ctx.lineTo(2,-19);ctx.lineTo(10,-9);ctx.fill();
 if(sp.stripe){
  ctx.fillStyle="#fff4dc";
  ctx.beginPath();ctx.ellipse(-5,0,3,10,0,0,Math.PI*2);ctx.fill();
 }
 ctx.fillStyle="#102b38";ctx.beginPath();ctx.arc(12,-3,2.1,0,Math.PI*2);ctx.fill();
 ctx.strokeStyle="#ffffff55";ctx.lineWidth=1;
 ctx.beginPath();ctx.arc(2,0,8,-.8,.8);ctx.stroke();
 ctx.restore();
}

function drawBubble(b){
 ctx.strokeStyle="#bceeff99";ctx.lineWidth=1.3;
 ctx.beginPath();ctx.arc(b.x,b.y,b.r,0,Math.PI*2);ctx.stroke();
 ctx.fillStyle="#ffffff55";ctx.beginPath();ctx.arc(b.x-b.r*.3,b.y-b.r*.3,1.5,0,Math.PI*2);ctx.fill();
}
function frame(t){
 drawBackground(t);drawReef(t);
 if(Math.random()<.13)bubbles.push({x:Math.random()*W,y:H+5,r:2+Math.random()*5,v:.5+Math.random()*1.2});
 bubbles.forEach(b=>{b.y-=b.v;b.x+=Math.sin(t*.001+b.y)*.25});
 bubbles=bubbles.filter(b=>b.y>-10);
 bubbles.forEach(drawBubble);

 food.forEach(p=>{
  p.y+=.55;p.life--;
  ctx.fillStyle="#f6d99a";ctx.beginPath();ctx.arc(p.x,p.y,2.5,0,7);ctx.fill();
 });
 food=food.filter(p=>p.life>0&&p.y<H);

 fish.forEach(f=>{
  let target=food.find(p=>Math.hypot(p.x-f.x,p.y-f.y)<150);
  if(target){
   f.x+=(target.x-f.x)*.006;
   f.y+=(target.y-f.y)*.006;
  }else{
   f.x+=f.direction*f.speed;
   f.y+=Math.sin(t*.001*f.speed+f.phase)*.22;
  }
  if(f.x>W+50)f.x=-50;
  if(f.x<-50)f.x=W+50;
  if(f.y<H*.2)f.y=H*.2;
  if(f.y>H*.79)f.y=H*.79;
  drawFish(f,t);
 });
 if(food.length)food=food.filter(p=>p.life>0);
 requestAnimationFrame(frame);
}
requestAnimationFrame(frame);
</script>
</body>
</html>
)rawliteral";

void setup() {
  Serial.begin(115200);
  delay(500);

  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid, password);

  server.on("/", HTTP_GET, []() {
    server.send_P(200, "text/html", AQUARIUM);
  });

  server.onNotFound([]() {
    server.send(404, "text/plain", "Not found");
  });

  server.begin();

  Serial.println();
  Serial.println("Digital Reef Aquarium started!");
  Serial.print("Wi-Fi name: ");
  Serial.println(ssid);
  Serial.print("Aquarium address: http://");
  Serial.println(WiFi.softAPIP());
}

void loop() {
  server.handleClient();
}
