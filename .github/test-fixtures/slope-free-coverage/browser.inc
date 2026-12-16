test('arrow steering and keyboard shortcuts preserve the active run',async({page})=>{
 await page.goto(gameUrl);
 await page.evaluate(()=>window.skiFreeTest.start(1936));
 const initial=await page.evaluate(()=>window.skiFreeTest.snapshot());
 await page.keyboard.press('Space');
 await page.keyboard.press('z');
 await page.keyboard.down('ArrowLeft');
 await expect.poll(()=>page.evaluate(()=>window.skiFreeTest.snapshot().x)).toBeLessThan(initial.x);
 await page.keyboard.up('ArrowLeft');
 const left=await page.evaluate(()=>window.skiFreeTest.snapshot().x);
 await page.keyboard.down('ArrowRight');
 await expect.poll(()=>page.evaluate(()=>window.skiFreeTest.snapshot().x)).toBeGreaterThan(left);
 await page.keyboard.up('ArrowRight');
 const now=await page.evaluate(()=>window.skiFreeTest.snapshot());
 expect(now.seed).toBe(initial.seed);
 expect(now.trickBonus).toBe(0);
});
test('malformed local bests recover to fresh records',async({page})=>{
 await page.addInitScript(()=>{Storage.prototype.getItem=()=>'{broken';});
 await page.goto(gameUrl);
 expect(await page.evaluate(()=>window.skiFreeTest.snapshot().bests)).toEqual({score:0,distance:0});
 await page.locator('#start-button').click();
 await expect(page.locator('#status')).toHaveText('Running');
});

test('a silent slope still handles moving hazards, yeti capture and same-seed restarts', async({page})=>{
 await page.addInitScript(()=>{
   Object.defineProperty(window,'AudioContext',{value:undefined});
   Object.defineProperty(window,'webkitAudioContext',{value:undefined});
   Object.defineProperty(window,'devicePixelRatio',{value:0});
   let queued, tick=performance.now();
   window.requestAnimationFrame=callback=>{queued=callback;return 1;};
   window.stepSlope=()=>{tick+=16;queued(tick);};
 });
 await page.goto(gameUrl);
 const result=await page.evaluate(()=>{
   const game=window.skiFreeTest;
   game.forceCrash(); // An idle title screen cannot crash.
   const before=game.snapshot().mode;
   game.start(1936);
   const hazard=game.snapshot().testMovingHazard;
   game.forceDistance(hazard.y);
   game.forceX(hazard.x + Math.sin(hazard.y/120+hazard.phase)*hazard.span);
   window.stepSlope();
   const collision=game.snapshot();
   game.start();
   const restarted=game.snapshot();
   game.forceX(520);
   game.forceYetiPhase();
   window.stepSlope();
   const captured=game.snapshot();
   game.start();
   game.forceYetiPhase(1700);
   game.forceX(520);
   window.stepSlope();
   const evaded=game.snapshot();
   return {before,collision,restarted,captured,evaded,width:document.querySelector('canvas').width,viewport:innerWidth};
 });
 expect(result.before).not.toBe('crashed');
 expect(result.collision.mode).toBe('crashed');
 expect(result.collision.distance).toBeGreaterThanOrEqual(1120);
 expect(result.restarted).toMatchObject({seed:1936,distance:0,mode:'running'});
 expect(result.captured).toMatchObject({mode:'crashed',yetiState:'chase'});
 expect(result.evaded).toMatchObject({mode:'running',yetiState:'chase'});
 expect(result.width).toBe(result.viewport);
});

test('left touch steering releases on pointerup and cancellation', async({page})=>{
 await page.addInitScript(()=>{
   let queued, tick=performance.now();
   window.requestAnimationFrame=callback=>{queued=callback;return 1;};
   window.stepSlope=()=>{tick+=16;queued(tick);};
 });
 await page.setViewportSize({width:390,height:720});
 await page.goto(gameUrl);
 const x=()=>page.evaluate(()=>{window.stepSlope();return window.skiFreeTest.snapshot().x;});
 await page.locator('[data-touch="start"]').dispatchEvent('pointerdown');
 const initial=await x();
 const left=page.locator('[data-touch="left"]');
 await left.dispatchEvent('pointerdown');
 const moved=await x();
 expect(moved).toBeLessThan(initial);
 await left.dispatchEvent('pointerup');
 expect(await x()).toBe(moved);
 await left.dispatchEvent('pointerdown');
 const again=await x();
 expect(again).toBeLessThan(moved);
 await left.dispatchEvent('pointercancel');
 expect(await x()).toBe(again);
 await page.keyboard.press('q');
 expect(await x()).toBe(again);
});

test('missing canvas context gives a clear startup failure instead of a broken running game',async({page})=>{
 await page.addInitScript(()=>{HTMLCanvasElement.prototype.getContext=()=>null;});
 const error=page.waitForEvent('pageerror');
 await page.goto(gameUrl);
 expect((await error).message).toMatch(/Canvas 2D is unavailable/);
});

test('an unexpected canvas element gives a useful startup error',async({page})=>{
 await page.addInitScript(()=>{
   const byId=document.getElementById.bind(document);
   document.getElementById=id=>byId(id) instanceof HTMLCanvasElement ? document.createElement('div') : byId(id);
 });
 const error=page.waitForEvent('pageerror');
 await page.goto(gameUrl);
 expect((await error).message).toMatch(/Unexpected element/);
});
