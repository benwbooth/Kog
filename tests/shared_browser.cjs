// Playwright drives the exact BenUI packaged by browser/build-shared.py.
// controller_live.ben owns the server and the locally generated silent fixture.
const assert = require('node:assert/strict');
const fs = require('node:fs');
const path = require('node:path');
const {chromium} = require(process.env.PLAYWRIGHT_MODULE || 'playwright');

(async()=>{
  const browser=await chromium.launch({
    executablePath:process.env.CHROMIUM_EXECUTABLE,
    headless:true,
    args:['--mute-audio','--disable-dev-shm-usage'],
  });
  try {
    const page=await browser.newPage({viewport:{width:1120,height:700},acceptDownloads:true});
    page.setDefaultTimeout(18000);
    const issues=[];
    page.on('pageerror',error=>issues.push(error.message));
    page.on('console',message=>{if(message.type()==='error')issues.push(message.text());});
    const url=new URL(process.argv[2]);
    assert.equal(url.hostname,'127.0.0.1','Only use the isolated live test server');
    await page.route('**/*',route=>{
      const target=new URL(route.request().url());
      if(['data:','blob:'].includes(target.protocol)||target.origin===url.origin)return route.continue();
      issues.push('Unexpected external request '+target.origin);
      return route.abort();
    });
    const capture=async name=>{
      if(process.env.KOG_BROWSER_CAPTURES)await page.screenshot({path:path.join(process.env.KOG_BROWSER_CAPTURES,name+'.png')});
    };
    await page.goto(url.href,{waitUntil:'domcontentloaded'});
    const queue=page.locator('[data-object-name="queuePlaylistView"]:visible');
    const title=queue.getByText('Silent fixture',{exact:true});
    await page.waitForFunction(async()=>(await import('/entry.mjs')).renderer.root?.get('visible'));
    await capture('initial');
    await title.waitFor({state:'visible'});
    // The populated tree sorts Recording 0.wav ahead of first.wav. The
    // latter is outside the initial delegate window in a large library.
    const firstFile=process.env.KOG_LARGE_LIBRARY==='1'?'Recording 0.wav':'first.wav';
    await page.getByText(firstFile,{exact:true}).first().waitFor({state:'visible'});
    await capture('main');
    if(process.env.KOG_LARGE_LIBRARY==='1'){
      const sample=(locator,dx,dy,mode)=>locator.evaluate(async(el,args)=>{
        const {runtime}=await import('/entry.mjs');
        const node=[...runtime.nodes].find(n=>n.element===el);
        const thumb=node.get('ScrollBar.vertical')?.$node;
        const state=()=>({offset:node.get('contentY'),extent:node.get('contentHeight'),height:node.get('height'),count:node.get('count'),
          delegates:node.delegateNodes.length,first:node.delegateNodes[0]?.sourceIndex,last:node.delegateNodes.at(-1)?.sourceIndex,
          thumb:thumb&&[thumb.get('visible'),thumb.get('opacity'),thumb.get('position'),thumb.get('size'),thumb.get('contentItem')?.height],
          dom:el.scrollTop,nodes:runtime.nodes.size});
        const before=state();
        const frames=[];
        const begin=performance.now();
        el.dispatchEvent(new WheelEvent('wheel',{bubbles:true,cancelable:true,deltaX:args.dx,deltaY:args.dy,deltaMode:args.mode}));
        let previous=begin;
        while(performance.now()-begin<850){
          await new Promise(requestAnimationFrame);
          const now=performance.now();
          frames.push([Math.round(now-previous),node.get('contentY'),thumb?.get('opacity')]);
          previous=now;
        }
        return {before,after:state(),frames};
      },{dx,dy,mode});
      const treeId=await page.evaluate(async()=>{
        const {runtime}=await import('/entry.mjs');
        return [...runtime.nodes].find(n=>n.type==='TreeView'&&n.get('visible')&&n.get('rows')>500)?.id;
      });
      for(const [key,view] of [['queue',queue],['library',page.locator('[data-benui-id="'+treeId+'"]')]]){
        for(const [name,step,mode]of [['discrete',3,1],['pixel',93.375,0],['back',-650.25,0]]){
          const result=await sample(view,0,step,mode);
          console.log(key,name,JSON.stringify(result));
          await capture(key+'-'+name);
          assert.ok(result.before.count>=512);
          assert.ok(result.after.delegates<100);
          assert.ok(step>0?result.after.offset>result.before.offset:result.after.offset===0);
          assert.ok(result.frames.some(frame=>frame[2]>0));
        }
      }
      assert.deepEqual([...issues,...await page.evaluate(async()=>(await import('/entry.mjs')).runtime.diagnostics.map(d=>d.message))],[]);
      return;
    }
    const selection=()=>page.evaluate(async()=>(await import('/entry.mjs')).renderer.root.get('selectedRows'));
    const controller=async()=>page.evaluate(async()=>{
      const {runtime}=await import('/entry.mjs');
      const app=[...runtime.nodes].find(node=>node.type==='AppController');
      return {state:app.get('playback_state'),position:app.get('position_seconds'),duration:app.get('duration_seconds'),
        reported:app.get('status'),playing:app.get('now_title')};
    });
    const pointer=queue.locator('[data-component-id="PlaylistRow.rowPointer"]').first();
    await pointer.click({position:{x:220,y:10}});
    assert.deepEqual(await selection(),[0]);
    assert.equal(await page.evaluate(async()=>{
      const {renderer}=await import('/entry.mjs');
      return renderer.root.get('playlistWorkspace').actions.remove;
    }),true);
    await capture('selection');
    await pointer.dblclick({position:{x:220,y:10}});
    await page.waitForFunction(async()=>{
      const {runtime}=await import('/entry.mjs');
      return [...runtime.nodes].some(node=>node.type==='AppController'&&node.get('playback_state')==='playing');
    });
    await page.locator('[data-component-id="Main.transportPlayButton"]').click();
    await page.waitForFunction(async()=>{
      const {runtime}=await import('/entry.mjs');
      return [...runtime.nodes].some(n=>n.type==='AppController'&&n.get('playback_state')==='paused');
    });
    const paused=await controller();
    assert.equal(paused.state,'paused');
    assert.equal(paused.playing,'Silent fixture');
    assert.ok(Math.abs(paused.duration-1)<0.05);
    await capture('paused');
    const queueAction=async action=>page.evaluate(async id=>{
      const {runtime}=await import('/entry.mjs');
      const selected=[...runtime.nodes].find(node=>node.componentIds?.includes('Main.'+id));
      if(!selected?.get('enabled'))throw Error('Disabled action '+id);
      selected.proxy.triggered();
      runtime.flush();
    },action);
    const verifyMark=async (property,expected)=>page.waitForFunction(async([name,status])=>{
      const {renderer}=await import('/entry.mjs');
      return renderer.root.get(name)===status;
    },[property,expected]);
    for(const [action,property]of [['toggleQueueAction','selectedQueueState'],['stopAfterSelectionAction','selectedStopAfterState']]){
      await queueAction(action);await verifyMark(property,'all');
      await queueAction(action);await verifyMark(property,'none');
    }
    console.log('PASS populated split view, real tree, selection, double-click audio and pause');
    const exportStart=await page.evaluate(async()=>{
      const {runtime}=await import('/entry.mjs');
      const dialog=[...runtime.nodes].find(n=>n.componentIds?.includes('Main.exportDialog'));
      const {renderer}=await import('/entry.mjs');
      dialog.proxy.openFor(renderer.root.get('selectedRows'));
      runtime.flush();
      return [...runtime.nodes].find(n=>n.get('objectName')==='exportStart').id;
    });
    await capture('export');
    const [download]=await Promise.all([
      page.waitForEvent('download'),
      page.locator('[data-benui-id="'+exportStart+'"]').click(),
    ]);
    const stream=await download.createReadStream();
    const chunks=[];
    for await(const chunk of stream)chunks.push(chunk);
    const wave=Buffer.concat(chunks);
    assert.equal(wave.toString('ascii',0,4),'RIFF');
    assert.equal(wave.toString('ascii',8,12),'WAVE');
    assert.equal(wave.length-44,wave.readUInt32LE(40));
    assert.equal(wave.readUInt16LE(20),1);
    assert.equal(wave.readUInt16LE(34),16);
    assert.ok(Math.abs(wave.readUInt32LE(40)/wave.readUInt32LE(28)-1)<0.05);
    assert.ok(wave.subarray(44).every(byte=>byte===0),'Silent fixture acquired nonzero PCM');
    console.log('PASS shared ExportDialog click downloaded '+wave.length+' bytes of PCM16 silence');
    const diagnostics=await page.evaluate(async()=>(await import('/entry.mjs')).runtime.diagnostics.map(d=>d.message));
    assert.deepEqual([...issues,...diagnostics],[]);
  }catch(error){
    console.error(error.message,await browser.contexts()[0]?.pages()[0]?.evaluate(async()=>{
      const {runtime,renderer}=await import('/entry.mjs');
      const panes=[...runtime.nodes].filter(n=>n.type==='TreeView'||n.get('objectName')==='queuePlaylistView'||n.get('objectName')==='exportStart').map(n=>[n.type,n.get('rows'),n.get('count'),n.delegateNodes?.length,n.get('visible')]);
      return {panes,selection:renderer.root?.get('selectedRows'),errors:runtime.diagnostics.map(d=>d.message).slice(0,18)};
    }).catch(err=>err.message));
    process.exitCode=1;
  }finally{await browser.close();}
})().catch(error=>{console.error(error);process.exitCode=1;});
