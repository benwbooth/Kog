// Host ABI for Kog's unchanged BenLang pure policy compiled to WebAssembly.
// Allocation belongs to one synchronous call and is released on return. The
// module retains no pointers or controller state between invocations.
export async function loadPure(source) {
  const bytes=source instanceof Uint8Array?source:new Uint8Array(await (await fetch(source,{credentials:'same-origin'})).arrayBuffer());
  const module=await WebAssembly.compile(bytes),encoder=new TextEncoder(),decoder=new TextDecoder();
  let instance,heapBase,top,inputs=[],output=[],capturedStack;
  const allocations=new Map();
  const memory=()=>new Uint8Array(instance.exports.memory.buffer),view=()=>new DataView(instance.exports.memory.buffer);
  const integer=value=>{const n=Number(value);if(!Number.isSafeInteger(n)||n<0||n>33554432)throw new RangeError('BenLang browser allocation exceeds 32 MiB');return n;};
  const bounds=(pointer,length)=>{const p=Number(pointer),n=Number(length);if(!Number.isSafeInteger(p)||!Number.isSafeInteger(n)||p<0||n<0||p+n>memory().length)throw new RangeError('BenLang browser memory access is out of bounds');return [p,n];};
  const allocate=value=>{
    const length=Math.max(1,integer(value)),size=Math.ceil(length/16)*16,pointer=top;
    if(pointer+size-heapBase>33554432)throw new RangeError('BenLang browser call exceeds its 32 MiB allocation arena');
    const required=pointer+size;if(required>memory().length)instance.exports.memory.grow(Math.ceil((required-memory().length)/65536));
    top=required;allocations.set(pointer,size);return pointer;
  };
  const release=pointer=>{if(!pointer)return;if(!allocations.delete(pointer))throw new Error('BenLang browser runtime released an invalid pointer');};
  const ctext=pointer=>{const p=Number(pointer),data=memory();let end=p;while(end<data.length&&data[end])end++;if(end===data.length)throw new RangeError('Unterminated C string in BenLang browser runtime');return decoder.decode(data.subarray(p,end));};
  const writeText=(pointer,capacity,text)=>{const data=encoder.encode(text),size=Number(capacity);if(size>0){bounds(pointer,size);memory().set(data.subarray(0,Math.max(0,size-1)),pointer);memory()[Number(pointer)+Math.min(data.length,size-1)]=0;}return data.length;};
  const formatText=(format,args)=>{
    let cursor=Number(args);const align=size=>{cursor=Math.ceil(cursor/size)*size;const position=cursor;cursor+=size;return position;};
    return ctext(format).replace(/%(?:\.(\*|\d+))?(ll|l|z)?([diugfs%])/g,(whole,precision,width,kind)=>{
      if(kind==='%')return '%';
      if(kind==='s'){const limit=precision==='*'?view().getInt32(align(4),true):precision===undefined?undefined:Number(precision);const pointer=view().getUint32(align(4),true);return limit===undefined?ctext(pointer):decoder.decode(memory().subarray(pointer,pointer+Math.max(0,limit)));}
      if(kind==='g'||kind==='f')return String(view().getFloat64(align(8),true));
      if(width)return (kind==='u'?view().getBigUint64(align(8),true):view().getBigInt64(align(8),true)).toString();
      return (kind==='u'?view().getUint32(align(4),true):view().getInt32(align(4),true)).toString();
    });
  };
  const env={
    malloc:allocate,
    calloc:(count,size)=>{const length=integer(count)*integer(size),pointer=allocate(length);memory().fill(0,pointer,pointer+length);return pointer;},
    realloc:(pointer,size)=>{if(!pointer)return allocate(size);const old=allocations.get(pointer);if(old===undefined)throw new Error('Invalid BenLang browser realloc');if(Number(size)<=old)return pointer;const next=allocate(size);memory().copyWithin(next,pointer,pointer+old);release(pointer);return next;},
    free:release,
    memcpy:(destination,source,length)=>{const[d,n]=bounds(destination,length),[s]=bounds(source,length);memory().copyWithin(d,s,s+n);return d;},
    memmove:(destination,source,length)=>env.memcpy(destination,source,length),
    memset:(pointer,value,length)=>{const[p,n]=bounds(pointer,length);memory().fill(value&255,p,p+n);return p;},
    memcmp:(left,right,length)=>{const[a,n]=bounds(left,length),[b]=bounds(right,length),data=memory();for(let i=0;i<n;i++)if(data[a+i]!==data[b+i])return data[a+i]-data[b+i];return 0;},
    strlen:pointer=>BigInt(encoder.encode(ctext(pointer)).length),
    strtoll:(pointer,end,base)=>{
      if(base!==10)throw new Error(`Unsupported BenLang browser integer base ${base}`);
      const text=ctext(pointer),match=/^\s*[+-]?\d+/.exec(text);let result=match?BigInt(match[0].trim()):0n;
      if(end)view().setUint32(end,Number(pointer)+(match?.[0].length||0),true);
      result=result<-(1n<<63n)?-(1n<<63n):result>(1n<<63n)-1n?(1n<<63n)-1n:result;return result;
    },
    strtod:(pointer,end)=>{const match=/^\s*[+-]?(?:\d+(?:\.\d*)?|\.\d+)(?:[eE][+-]?\d+)?/.exec(ctext(pointer));if(end)view().setUint32(end,Number(pointer)+(match?.[0].length||0),true);return match?Number(match[0]):0;},
    snprintf:(pointer,capacity,format,args)=>writeText(pointer,capacity,formatText(format,args)),
    printf:(format,args)=>{const text=formatText(format,args);console.log(text.replace(/\n$/,''));return encoder.encode(text).length;},
    exit:code=>{throw new Error(`BenLang WebAssembly exited with code ${code}`);},
    browser_input_length:part=>BigInt(inputs[Number(part)].length),
    browser_input_byte:(part,index)=>BigInt(inputs[Number(part)][Number(index)]),
    browser_output_byte:value=>output.push(Number(value)),
    ben_rt_wasm_report_crash:(pointer,length)=>{const[p,n]=bounds(pointer,length);console.error(new Error(decoder.decode(memory().subarray(p,p+n))));},
    ben_rt_wasm_capture_stack:(pointer,capacity)=>{if(!pointer){capturedStack=encoder.encode(new Error('BenLang WebAssembly stack').stack);return BigInt(capturedStack.length);}const[p,n]=bounds(pointer,capacity);if(!capturedStack||n<capturedStack.length)throw new Error('BenLang browser stack buffer is too small');memory().set(capturedStack,p);return BigInt(capturedStack.length);},
  };
  for(const item of WebAssembly.Module.imports(module))if(item.module!=='env'||item.kind!=='function'||!Object.hasOwn(env,item.name))throw new Error(`Unsupported BenLang browser runtime import ${item.module}.${item.name}`);
  instance=await WebAssembly.instantiate(module,{env});heapBase=Number(instance.exports.__heap_base.value);top=heapBase;
  function invoke(method,parts,params){
    inputs=parts.map(value=>encoder.encode(String(value)));
    if(inputs.some(value=>value.length>524288))throw new RangeError('Selection input exceeds 512 KiB');
    output=[];top=heapBase;allocations.clear();
    try{instance.exports[method](...params);return decoder.decode(Uint8Array.from(output));}
    finally{inputs=[];output=[];top=heapBase;allocations.clear();}
  }
  return {
    membership:(rows,visible,marks)=>invoke('mark_state',[rows,JSON.stringify(visible),JSON.stringify(marks)],[]),
    selection(state,command,count,visible=''){
      if(!Number.isSafeInteger(Number(count))||Number(count)<0||Number(count)>50000)throw new RangeError('Invalid selection row count');
      return invoke('apply_selection',[state,command,visible],[BigInt(count)]);
    },
    memoryBytes:()=>instance.exports.memory.buffer.byteLength,
  };
}
