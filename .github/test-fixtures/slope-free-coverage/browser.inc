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
