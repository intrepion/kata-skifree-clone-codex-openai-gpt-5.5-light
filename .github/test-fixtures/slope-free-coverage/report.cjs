const fs=require('node:fs'),path=require('node:path'),os=require('node:os'),{spawnSync}=require('node:child_process');
process.chdir(path.resolve(__dirname,'../../..'));
const tools='';
const {createInstrumenter}=require(tools+'istanbul-lib-instrument');
const {createCoverageMap}=require(tools+'istanbul-lib-coverage');
const ts=require(tools+'typescript');
const stage=fs.mkdtempSync(path.join(os.tmpdir(),'slope-free-'));
try{
 const i=createInstrumenter({parserPlugins:['typescript'],compact:false});
 const code=i.instrumentSync(fs.readFileSync('game.ts','utf8'),'game.ts');
 fs.writeFileSync(path.join(stage,'game.js'),ts.transpileModule(code,{compilerOptions:{target:ts.ScriptTarget.ES2022,module:ts.ModuleKind.None}}).outputText);
 for(const f of ['index.html','styles.css','tests','playwright.http.config.js'])fs.cpSync(f,path.join(stage,f),{recursive:true});
 fs.symlinkSync(path.resolve('node_modules'),path.join(stage,'node_modules'));
 const config=path.join(stage,'playwright.http.config.js');
 fs.writeFileSync(config,fs.readFileSync(config,'utf8').replaceAll('4173','41741').replace('reuseExistingServer: true','reuseExistingServer: false')+`\nmodule.exports.use.launchOptions={chromiumSandbox:process.env.COVERAGE_LOCAL_SANDBOX==='1'};`);
 const spec=path.join(stage,'tests/http-ci/game.spec.js');
 fs.writeFileSync(spec,fs.readFileSync(spec,'utf8').replaceAll('4173','41741')+`
test.beforeEach(async({page})=>{
 await page.exposeFunction('storeCoverage',data=>require('node:fs').appendFileSync('raw.jsonl',JSON.stringify(data)+'\\n'));
 await page.addInitScript(()=>window.addEventListener('pagehide',()=>{if(globalThis.__coverage__)void window.storeCoverage(globalThis.__coverage__);}));
});
test.afterEach(async({page})=>{
 const data=await page.evaluate(()=>globalThis.__coverage__);
 if(data)await require('node:fs').appendFileSync('raw.jsonl',JSON.stringify(data)+'\\n');
});
`);
 fs.appendFileSync(spec,fs.readFileSync(path.join(__dirname,'browser.inc'),'utf8'));
 const run=spawnSync(process.execPath,['node_modules/@playwright/test/cli.js','test','--config','playwright.http.config.js','--workers','1'],{cwd:stage,stdio:'inherit'});
 if(run.status!==0)throw run.error||new Error('Browser tests failed');
 const map=createCoverageMap({'game.ts':i.lastFileCoverage()});
 for(const row of fs.readFileSync(path.join(stage,'raw.jsonl'),'utf8').trim().split('\n'))map.merge(JSON.parse(row));
 if(process.env.COV_REPORT)fs.writeFileSync(path.resolve(process.env.COV_REPORT),JSON.stringify(map.toJSON()));
 console.log(JSON.stringify(map.getCoverageSummary().toJSON()));

}finally{fs.rmSync(stage,{recursive:true,force:true});}
