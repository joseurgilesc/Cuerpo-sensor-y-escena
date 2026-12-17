// Arduino Leonardo como teclado. Cada pulsación corresponde a un gesto.
const scenes = [
  ['Mapa de señales','Activa un sensor a la vez. Las barras muestran hasta 12 pulsos. El contador sigue sumando.'],
  ['Agua y ecos','Lanza ondas desde cuatro puntos. Combina dos gestos y observa sus cruces.'],
  ['Jardín de Fibonacci','LDR cambia el color · Ultrasonido invierte el giro · Touch abre la flor · Micrófono la hace latir.'],
  ['Constelaciones','LDR crea estrellas · Ultrasonido las atrae · Touch las pone en órbita · Micrófono las dispersa.'],
  ['Bucle de ocho pasos','Activa un sensor para grabar su nota en el paso iluminado. Repite en ese paso para borrarla.']
];
const inputs = [
  ['ArrowLeft','←','LDR','#6ee8d2',196],
  ['ArrowDown','↓','Ultrasonido','#80baff',293.66],
  ['ArrowUp','↑','Touch','#f4bb66',392],
  ['Space','Espacio','Micrófono','#ff88aa',493.88]
];
const scene = Number(new URLSearchParams(location.search).get('escena')) - 1;
const mode = scenes[scene] ? scene : 0;
const get = selector => document.querySelector(selector);
get('h1').textContent = (mode+1)+' · '+scenes[mode][0];
get('p').textContent = scenes[mode][1];
document.title = get('h1').textContent+' | Arduino';
scenes.forEach(([name],i)=>{
  const a=document.createElement('a');
  a.href='?escena='+(i+1);
  a.title=name;
  a.textContent=i+1;
  if(i===mode) a.setAttribute('aria-current','page');
  get('nav').insertBefore(a,get('#audio'));
});

const canvas=get('canvas'), ctx=canvas.getContext('2d');
let w,h,unit;
function resize(){
  const ratio=Math.min(devicePixelRatio,2);
  w=canvas.clientWidth; h=canvas.clientHeight; unit=Math.min(w,h);
  canvas.width=w*ratio; canvas.height=h*ratio;
  ctx.setTransform(ratio,0,0,ratio,0,0);
}
new ResizeObserver(resize).observe(canvas);
resize();

let sound,enabled=false;
get('#audio').onclick=async function(){
  sound ??= new AudioContext();
  await sound.resume();
  enabled=!enabled;
  this.textContent=enabled?'Silenciar':'Activar sonido';
  this.blur();
};
function note(i){
  if(!enabled) return;
  const osc=sound.createOscillator(), gain=sound.createGain(), now=sound.currentTime;
  osc.frequency.value=inputs[i][4];
  osc.type=i===0?'triangle':'sine';
  gain.gain.setValueAtTime(0,now);
  gain.gain.linearRampToValueAtTime(.10,now+.012);
  gain.gain.exponentialRampToValueAtTime(.0001,now+.65);
  osc.connect(gain).connect(sound.destination);
  osc.start(now); osc.stop(now+.66);
}

const counts=[0,0,0,0], last=counts.map(()=>-10000);
const pads=inputs.map(([,key,name,color],i)=>{
  const pad=document.createElement('button');
  pad.style.setProperty('--ink',color);
  pad.innerHTML='<b>'+key+'</b>'+name+' · <span>0</span>';
  pad.onclick=()=>{
    hit(i);
    if(i===3) micStatus.textContent='Prueba con botón · no se recibió una tecla';
  };
  get('footer').append(pad);
  return pad;
});
// Los pulsos del Leonardo son independientes. Un keyup perdido no debe
// bloquear el siguiente keydown. El navegador marca la repetición automática.
const held=new Set();
const micStatus=get('#mic-status');
function inputIndex(e){
  const key=e.code==='Space'||e.key===' '?'Space':e.key;
  return inputs.findIndex(row=>row[0]===key);
}
window.addEventListener('keydown',e=>{
  const i=inputIndex(e);
  if(i<0||e.altKey||e.ctrlKey||e.metaKey) return;
  e.preventDefault();
  if(e.repeat) return;
  held.add(i);
  hit(i);
  if(i===3) micStatus.textContent='Espacio recibido · esperando que se suelte';
});
window.addEventListener('keyup',e=>{
  const i=inputIndex(e);
  if(held.delete(i)&&i===3) micStatus.textContent='Espacio liberado · listo para otra palmada';
});
function clearKeys(){
  held.clear();
  micStatus.textContent='Prueba con tres palmadas separadas por un segundo.';
}
window.addEventListener('blur',clearKeys);
micStatus.hidden=mode!==0;
clearKeys();

let waves=[],stars=[],angle=0,prev=performance.now();
const pattern=inputs.map(()=>Array(8).fill(false));
let start=prev,beat=0;
function step(now){return Math.floor((now-start)/300)}
get('#reset').onclick=function(){
  clearKeys();
  waves=[]; stars=[]; angle=0; start=performance.now(); beat=0;
  pattern.forEach(row=>row.fill(false));
  pads.forEach((pad,i)=>{
    counts[i]=0; last[i]=-10000;
    pad.querySelector('span').textContent=0;
  });
  this.blur();
};
function tick(now){
  const n=step(now);
  if(n===beat)return;
  beat=n;
  pattern.forEach((row,i)=>{if(row[n%8])note(i)});
}
function hit(i){
  const now=performance.now();
  last[i]=now;
  pads[i].querySelector('span').textContent=++counts[i];
  if(mode===4){
    tick(now);
    const k=beat%8;
    pattern[i][k]=!pattern[i][k];
    if(pattern[i][k])note(i);
    return;
  }
  note(i);
  if(mode===1){
    waves.push({i,now});
    if(waves.length>40)waves.shift();
  }
  if(mode===3 && i===0) seed(36);
}
function seed(n){
  for(let j=0;j<n;j++)stars.push({x:Math.random()-.5,y:Math.random()-.5,a:Math.random()*6.28});
  stars=stars.slice(-260);
}
function circle(x,y,r,color,outline=false){
  ctx.beginPath();ctx.arc(x,y,r,0,Math.PI*2);
  if(outline){ctx.strokeStyle=color; ctx.stroke()}
  else{ctx.fillStyle=color; ctx.fill()}
}
function draw(now){
  const dt=Math.min(.05,(now-prev)/1000);prev=now;
  ctx.fillStyle='#080e1d';ctx.fillRect(0,0,w,h);
  const power=last.map(t=>Math.exp(-(now-t)/560));
  pads.forEach((p,i)=>p.classList.toggle('lit',power[i]>.55||held.has(i)));
  ctx.lineWidth=2;
  if(mode===0){
    inputs.forEach(([,key,,color],i)=>{
      const x=w*(i+.5)/4;
      for(let j=0;j<12;j++){
        ctx.fillStyle=j<Math.min(12,counts[i])?color:'#1b2b44';
        ctx.fillRect(x-w*.075,h*(.76-j*.055),w*.15,h*.04);
      }
      ctx.fillStyle=color;ctx.textAlign='center';
      ctx.font='bold '+Math.min(24,w/25,h/10)+'px system-ui';
      ctx.fillText(key+' × '+counts[i],x,h*.93);
    });
  }else if(mode===1){
    const x=[.2,.5,.5,.8],y=[.5,.75,.25,.5];
    inputs.forEach((row,i)=>circle(x[i]*w,y[i]*h,5+power[i]*14,row[3]));
    waves=waves.filter(v=>now-v.now<3500);
    for(const v of waves){
      const age=(now-v.now)/3500;
      for(let j=0;j<5;j++){
        const r=age*Math.hypot(w,h)*.72-j*unit*.04;
        ctx.globalAlpha=(1-age)*(1-j*.14);
        if(r>0)circle(x[v.i]*w,y[v.i]*h,r,inputs[v.i][3],true);
      }
    }
    ctx.globalAlpha=1;
  }else if(mode===2){
    angle+=dt*(counts[1]%2?-1:1)*.19;
    const radius=unit*(.31+.09*power[2]+.08*power[3]);
    for(let j=1;j<=610;j++){
      const f=Math.sqrt(j/610),r=radius*f,a=j*2.39996323+angle+f*power[2]*2;
      circle(w/2+r*Math.cos(a),h/2+r*Math.sin(a),unit*(.002+.006*f),
        'hsl('+((counts[0]*73+150+f*95)%360)+' 80% '+(50+power[3]*40)+'%)');
    }
  }else if(mode===3){
    if(!stars.length)seed(75);
    for(const s of stars){
      const a=s.a+now*.00023,spin=power[2]*4,push=.76*power[3];
      const dx=.018*Math.cos(a)-s.x*power[1]*2-s.y*spin+push*Math.cos(s.a);
      const dy=.018*Math.sin(a)-s.y*power[1]*2+s.x*spin+push*Math.sin(s.a);
      s.x=(s.x+dt*dx+1.5)%1-.5;s.y=(s.y+dt*dy+1.5)%1-.5;
      circle((s.x+.5)*w,(s.y+.5)*h,1.6+power[3]*3,inputs[Math.floor(s.a/1.571)][3]);
    }
  }else{
    tick(now);
    const dx=w/9,dy=h/5;
    ctx.fillStyle='#1d304b';ctx.fillRect((beat%8+.5)*dx,0,dx,h);
    pattern.forEach((row,i)=>row.forEach((on,k)=>{
      circle((k+1)*dx,(i+1)*dy,Math.min(dx,dy)*.29,inputs[i][3],!on);
    }));
  }
  requestAnimationFrame(draw);
}
requestAnimationFrame(draw);
