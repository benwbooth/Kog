// Browser audio export is a platform service for the shared ExportDialog.benui.
// Decoding uses the browser's real codecs; PCM encoding runs in a worker.
const workerSource = `onmessage=({data})=>{try{
 const {channels,rate}=data,frames=channels[0].length;
 const output=new ArrayBuffer(44+frames*channels.length*2),view=new DataView(output);
 const text=(offset,value)=>{for(let i=0;i<value.length;i++)view.setUint8(offset+i,value.charCodeAt(i));};
 text(0,'RIFF');view.setUint32(4,output.byteLength-8,true);text(8,'WAVE');text(12,'fmt ');
 view.setUint32(16,16,true);view.setUint16(20,1,true);view.setUint16(22,channels.length,true);
 view.setUint32(24,rate,true);view.setUint32(28,rate*channels.length*2,true);
 view.setUint16(32,channels.length*2,true);view.setUint16(34,16,true);text(36,'data');view.setUint32(40,output.byteLength-44,true);
 let offset=44;for(let frame=0;frame<frames;frame++)for(const channel of channels){
  const value=Math.max(-1,Math.min(1,channel[frame]));view.setInt16(offset,Math.round(value*(value<0?32768:32767)),true);offset+=2;
 }
 postMessage({output},[output]);
}catch(error){postMessage({error:error.message});}};`;
const filename = value => String(value||'Track').replace(/[\\/:*?"<>|\x00-\x1f]/g,'_').slice(0,120);
export class BrowserExporter {
  constructor({track,url,onChange=()=>{}}){this.track=track;this.url=url;this.onChange=onChange;this.state={running:false,doneMs:0,totalMs:0,message:''};this.generation=0;}
  update(value){Object.assign(this.state,value);this.onChange(this.state);}
  download(blob,name){
    const url=URL.createObjectURL(blob),link=document.createElement('a');link.href=url;link.download=name;link.hidden=true;document.body.append(link);link.click();link.remove();
    const timer=setTimeout(()=>{URL.revokeObjectURL(url);this.downloads.delete(timer);},30000);this.downloads??=new Map();this.downloads.set(timer,url);
  }
  start(rows,raw){
    if(this.state.running)return 'An export is already running.';
    let options;try{options=JSON.parse(raw);}catch{return 'Invalid export options.';}
    if(options.format!=='wav')return 'This browser exports WAV audio. Choose WAV.';
    if(options.applyEffects)return 'Exporting native equalizer and effects is unavailable in this browser.';
    const indices=String(rows).split(',').filter(Boolean).map(Number);
    if(!indices.length||indices.some(row=>!Number.isInteger(row)||row<0||!this.track(row)?.path))return 'Select valid tracks to export.';
    if(indices.length>100)return 'Export at most 100 tracks at a time.';
    const Context=globalThis.AudioContext||globalThis.webkitAudioContext;
    if(!Context||!globalThis.Worker)return 'Audio export requires Web Audio and workers.';
    const generation=++this.generation;this.abort=new AbortController();
    this.update({running:true,doneMs:0,totalMs:indices.reduce((total,row)=>total+Math.max(0,Number(this.track(row).duration)||0)*1000,0),message:'Preparing browser audio export…'});
    void this.run(indices,options,Context,generation).catch(error=>{if(generation===this.generation)this.update({message:`Export failed: ${error.message}`});}).finally(()=>{if(generation===this.generation)this.update({running:false});});
    return '';
  }
  async run(rows,options,Context,generation){
    const context=new Context();this.context=context;const playlist=[];
    try{for(let index=0;index<rows.length;index++){
      if(generation!==this.generation)return;
      const track=this.track(rows[index]);this.update({message:`Decoding ${index+1} of ${rows.length}: ${track.title||'Track'}`});
      const response=await fetch(this.url(track.path),{credentials:'same-origin',signal:this.abort.signal});
      if(!response.ok)throw new Error(`Audio fetch returned HTTP ${response.status}`);
      if(Number(response.headers.get('Content-Length'))>33554432)throw new Error('A track exceeds the browser export limit of 32 MiB.');
      const bytes=await response.arrayBuffer();if(bytes.byteLength>33554432)throw new Error('A track exceeds the browser export limit of 32 MiB.');
      const audio=await context.decodeAudioData(bytes);
      if(generation!==this.generation)return;
      if(audio.length*audio.numberOfChannels>16777216)throw new Error('Decoded audio exceeds this browser export memory limit.');
      const channels=Array.from({length:audio.numberOfChannels},(_,channel)=>audio.getChannelData(channel).slice());
      const workerURL=URL.createObjectURL(new Blob([workerSource],{type:'text/javascript'}));
      const worker=new Worker(workerURL);URL.revokeObjectURL(workerURL);this.worker=worker;
      let encoded;try{encoded=await new Promise((resolve,reject)=>{
        this.rejectEncoding=reject;worker.onmessage=({data})=>data.error?reject(new Error(data.error)):resolve(data.output);worker.onerror=event=>reject(new Error(event.message));
        worker.postMessage({channels,rate:audio.sampleRate},channels.map(channel=>channel.buffer));
      });}finally{worker.terminate();this.worker=null;this.rejectEncoding=null;}
      if(generation!==this.generation)return;
      const name=`${String(index+1).padStart(2,'0')} ${filename(track.title)}.wav`;
      this.download(new Blob([encoded],{type:'audio/wav'}),name);playlist.push(name);
      this.update({doneMs:this.state.doneMs+Math.round(audio.duration*1000),message:`Downloaded ${index+1} of ${rows.length}`});
    }
    if(options.playlist&&playlist.length)this.download(new Blob(['#EXTM3U\n'+playlist.join('\n')+'\n'],{type:'audio/x-mpegurl'}),filename(options.playlist)+'.m3u');
    this.update({message:`Exported ${rows.length} track${rows.length===1?'':'s'} through browser downloads.`});
    }finally{await context.close();if(this.context===context)this.context=null;}
  }
  cancel(){++this.generation;this.abort?.abort();this.worker?.terminate();this.rejectEncoding?.(new Error('Cancelled'));this.update({running:false,message:'Export cancelled.'});}
  dispose(){this.cancel();for(const [timer,url]of this.downloads||[]){clearTimeout(timer);URL.revokeObjectURL(url);}this.downloads?.clear();}
}
